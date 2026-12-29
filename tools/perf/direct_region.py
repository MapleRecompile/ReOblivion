"""Graft bounded successor paths onto individual seven-path guest regions."""
import argparse
from collections import Counter, defaultdict
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import compose_cold, entry_hash, route_engine
from tools.perf.dynamic_tail import CASE, END, EXCLUDED, GUARD
from tools.perf.source_fixed import CONTROL
from tools.perf.stack_trial import build_trial
from tools.perf.zone_priority import ARGS, CALL, DEF, HEADER, ROUTE, ROUTER, definitions

DRIVER='3a652de14a4d09425632a26017bd524f8e44c4705d8f3eddc97ca4d2132476b9'
# Avoid dedicated guarded routes and all known trap-sensitive regions.
SKIP=EXCLUDED | {0x41cc00,0x41d000,0x41d400,0x532400,0x6d7200}
GOTO=re.compile(r'goto L_([0-9a-f]{8});')


def candidates():
    _,groups,bypass,direct=entry_hash.workloads(64)
    selected={}
    existing={p for p,t,_,_ in groups['indirect-call'] if (p,t) in bypass}
    totals=Counter()
    for rows in groups.values():
        for p,t,a,b in rows:
            totals[p]+=a
    for kind,rows in [('static',direct),*groups.items()]:
        for p,t,a,b in rows:
            if (not t or a<32 or p>>9==t>>9 or (p,t) in bypass or p in existing or
                    {p&~511,t&~511}&SKIP or (kind!='static' and 5*a<4*totals[p])):
                continue
            require(p not in selected,'ambiguous successor')
            selected[p]=(t,a,b,kind)
    return selected


def closure(pc,cases):
    # Retain every original local branch in a copied continuation. Never
    # truncate an intra-region edge, even on the less frequent path.
    pending=[pc]
    seen=set()
    while pending:
        p=pending.pop()
        if p in seen:
            continue
        require(p in cases and p>>9==pc>>9,'non-local label')
        seen.add(p)
        pending.extend(int(x,16) for x in GOTO.findall(cases[p]))
    return seen


def plan(home,cases,edges,limit=16):
    # Prefer high-frequency origin exits, then extend them in the same
    # function. Held-out counts never affect a choice.
    available=set(home)
    done=set()
    links={}
    while True:
        candidates=[p for p in available if p in edges and p not in done]
        if not candidates:
            break
        p=min(candidates,key=lambda x:(-edges[x][1],x))
        done.add(p)
        t=edges[p][0]
        needed=closure(t,cases)-available
        if len(available)+len(needed)>len(home)+limit:
            continue
        available.update(needed)
        links[p]=t
    return sorted(available-set(home)),links


def attach(case,p,t):
    marker=f'        hot_{p:08x}(c);\n        prev={p:#x}u;\n'
    require(p>>9!=t>>9 and 0x401000<=t<0x975000 and case.count(marker)==1
            and case.endswith(END),'unexpected region exit')
    body=case[:-len(END)]
    if GUARD not in body[body.index(marker):]:
        body+=GUARD
    return body+f'''        if (c->eip=={t:#x}u) {{
            --left;
            static_cast<volatile uint32_t&>(prev)={t:#x}u;
            goto L_{t:08x};
        }}
'''+END


def transform(driver,regions,edges):
    start=driver.index(ROUTER+'calls_region(')
    end=driver.index('extern "C" {',start)
    router=driver[start:end]
    names={int(base,16):name for name,base in ROUTE.findall(router)}
    require(len(names)==len(ROUTE.findall(router))==1439 and 'route_enabled' not in driver and
            driver.count('uint32_t dynamic_base() { return 0xce0000u; }')==1,'unexpected driver')
    known,ordinary=definitions(driver,HEADER),definitions(regions,HEADER)
    bodies,cases,owners={},{},defaultdict(list)
    for b in {p&~511 for pc,(t,*_) in edges.items() for p in (pc,t)}:
        name=names[b]
        text=regions if name.startswith('zone_') else driver
        pos=text.index(DEF+name+'(')
        body=text[pos:text.index('\n}\n',pos)+3]
        bodies[b]=body
        for m in CASE.finditer(body):
            pc=int(m[1],16)
            require(pc==int(m[2],16) and pc&~511==b and pc not in cases,'ambiguous case')
            cases[pc]=m[0]
            owners[b].append(pc)
    # A nested guest call may already have executed more than one block.
    # Don't inspect its EIP as if it were the immediate successor.
    edges={p:e for p,e in edges.items() if not re.search(r'\b\w*zone_[0-9a-f]{8}\(c,',cases[p])
           and cases[p].startswith(f'    case {p:#x}u:\n    L_{p:08x}:\n        hot_{p:08x}(c);\n')}
    helpers,decl,copies=[],[],[]
    links={}
    for b in sorted({p&~511 for p in edges}):
        copied,paths=plan(owners[b],cases,edges)
        if not paths:
            continue
        name=names[b]
        new=f'direct_region_{b:08x}'
        call=f'return {name}(c,va,left,prev);'
        require(router.count(call)==1,'missing route')
        router=router.replace(call,f'if (selected) return {new}(c,va,left,prev); '+call)
        decl.append(f'bool {new}({ARGS});\n')
        body=bodies[b].replace(DEF+name+'(',DEF+new+'(',1)
        def emit(pc):
            return attach(cases[pc],pc,paths[pc]) if pc in paths else cases[pc]
        body=CASE.sub(lambda m:emit(int(m[1],16)),body)
        extra=''.join(emit(p).split('\n',1)[1] for p in copied)
        marker='    default: return false;'
        require(body.count(marker)==1,'missing default')
        body=body.replace(marker,extra+marker)
        for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);',body):
            pc=int(key,16)
            if names[pc&~511].startswith('zone_'):
                require(pc in ordinary and known.get(pc,ordinary[pc])==ordinary[pc],'changed ordinary block')
                if pc not in known:
                    known[pc]=ordinary[pc]
                    helpers.append(known[pc])
            require(pc in known,'missing hot block')
        copies.append(body)
        links[b]=(copied,paths)
    sig='calls_region('+ARGS+')'
    require(router.count(sig)==driver.count(CALL)==driver.count(route_engine.KERNEL)==1 and links,
            'unknown route signature')
    router=router.replace(sig,sig[:-1]+',bool selected)')
    kernel=driver[end:].replace(route_engine.KERNEL,route_engine.KERNEL+'''
    const bool enabled=route_enabled!=0;
    route_runs+=enabled;
    const bool selected=enabled && !(g_watch_len|g_dirty_count|recomp_frame_watch);''')
    kernel=kernel.replace(CALL,CALL[:-1]+',selected)')
    patched=driver[:start]+CONTROL+''.join(decl)+router+kernel+'\n'+''.join(helpers+copies)
    selected={p for b,(_,paths) in links.items() for p in paths if p&~511==b}
    stats=Counter()
    for p in selected:
        _,_,held,kind=edges[p]
        stats[kind]+=held
    return patched,dict(zones=len(links),sources=len(selected),copied=sum(len(c) for c,_ in links.values()),
                       links=sum(len(x) for _,x in links.values()),held=dict(stats),
                       edges=[[p,edges[p][0],edges[p][3]] for p in sorted(selected)])


def patch(source):
    m=snapshot(source)
    require(m['files']['driver.cpp']==DRIVER,'unexpected seven-path reference')
    path=source/'driver.cpp'
    code,stats=transform(path.read_text(),(source/'regions.cpp').read_text(),candidates())
    path.write_text(code)
    m['files'][path.name]=sha(path)
    m['exports'].extend(['route_select','route_count'])
    m['generator']['tools/perf/direct_region.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    return stats


def rewrite(source,paired,*,records=None):
    require(paired,'expected late scan prefix')
    compose_cold.rewrite(source,True,combined_transform=True)
    report=patch(source)
    if records is not None:
        records.update(report)
    print(json.dumps({k:v for k,v in report.items() if k!='edges'}),flush=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    records={}
    result=build_trial(args.output,True,partial(rewrite,records=records),late_prefix=True)
    with (args.output/'direct-region.json').open('x') as report:
        json.dump(records,report)
    print(json.dumps(result))
