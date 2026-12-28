"""Group stack-single zones and branch locally across trained dynamic and direct edges."""
import argparse
from collections import Counter,defaultdict
import json
from pathlib import Path
import re

from tools.analyze.pe import REPORT,require
from tools.build_client import sha,snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.trace_groups import plan,static_edges
from tools.perf.walk_cpu import graph
from tools.perf.zone_arena import START,collect
from tools.perf.zone_dot import HEADER
from tools.perf.zone_split import SAMPLE,DIGEST
from tools.perf.zone_tail import DEF,ROUTE,definitions

DYNAMIC=REPORT/'dynamic-edges-1920x1080-d8300c31d256-local.json'
# At 6d63d0 an out-of-bounds indexed read exposed a different EAX after
# regrouping. Use the original compiled zone, including all incoming edges.
KEEP={0x7ff000,0x974c00,0x6d6200}
ZONE=DEF+'arena_zone_'
CHECK='''static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
static_assert(stub_base>=0x975000u && return_sentinel<0x401000u);
'''


def select(source,pcs):
    require(sha(DYNAMIC)=='7548bc7172c64965d9e39a693c8af18ade9051ac234c55d4aff69826e828eb70'
            and sha(SAMPLE)==DIGEST,'wrong training profile')
    dyn=json.loads(DYNAMIC.read_bytes())
    ordinary=json.loads(SAMPLE.read_bytes())
    require(dyn['wasm']==ordinary['wasm'] and
            dyn['sourceMap']==ordinary['sourceMap']==sha(source/'source-map.json'),'incompatible profile')
    rows=graph(source,set(pcs))
    edges=[]
    for kind,observed in dyn['edges'].items():
        for p,t,a,b in observed:
            require(rows[p]['exit']==kind and (not t or t in rows),'unknown dynamic edge')
            edges.append((p,t,a,b))
    direct,_=static_edges(rows,ordinary['ordinary']['counts'])
    scale=dyn['windows'][0]['samples']/ordinary['ordinary']['windows'][0]['samples']
    owner,links=plan(set(pcs),edges,direct,scale,192,4)
    require(len(set(owner.values()))==837 and len(links)==1008 and
            max(Counter(owner.values()).values())<=192,'changed grouping')
    # Do not copy the switches with constant address tables. Keep the rest
    # of their group intact, even if the lowest numbered member was a thunk.
    owner={p:b for p,b in owner.items() if p&~511 not in KEEP}
    jumps=defaultdict(list)
    for p,t,_,_ in sorted(edges,key=lambda r:(-r[2],r[1])):
        if (p,t) in links and p in owner and t in owner:
            jumps[p].append(t)
    for p in owner:
        r=rows[p]
        if r['exit'] in ('call','jump','fallthrough'):
            t=int(r['targets'][0],16)+0x400000
            if t in owner and owner[p]==owner[t] and p>>9!=t>>9:
                jumps[p].append(t)
    return owner,jumps


def stitch(pc,case,targets,owner):
    marker=f'        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
    require(case.startswith(f'    case {pc:#x}u:\n    L_{pc:08x}:\n') and
            case.count(marker)==1 and case.endswith('        return true;\n'),'bad case')
    require(len(targets)==len(set(targets))<=4 and all(0x401000<=t<0x975000 and
            t in owner and owner[t]==owner[pc] for t in targets),'bad target')
    # Keep all original direct edges first, with their exact prev semantics.
    # On newly local edges run() would have written previous before dispatch.
    # Keep this store observable even when the next block traps before its
    # own identical prev update. The old path crossed a noinline call here.
    pending=[t for t in targets if f'goto L_{t:08x};' not in case]
    if not pending:
        return case
    before=case.removesuffix('        return true;\n')
    guard='        if (!left || reob_fault) return true;\n'
    if guard not in before:
        before+=guard
    for t in pending:
        before+=f'        if (c->eip == {t:#x}u) {{ --left; static_cast<volatile uint32_t&>(prev)={t:#x}u; goto L_{t:08x}; }}\n'
    return before+'        return true;\n'


def group(active,router,owner,jumps):
    zones=definitions(active,ZONE)
    by_group=defaultdict(set)
    for p,b in owner.items():
        by_group[b].add(p&~511)
    selected={b for b,z in by_group.items() if len(z)>1}|{owner[p] for p in jumps}
    routes={z:b for b in selected for z in by_group[b]}
    require(len(routes)==sum(len(by_group[b]) for b in selected),'split original zone')
    def keep(m):
        return m[0] if int(m[1],16)&~511 in routes else ''
    helpers=re.sub(re.escape(ZONE)+r'[0-9a-f]{8}\(.*?\n}\n','',active,flags=re.S)
    helpers=re.sub(re.escape(HEADER)+r'([0-9a-f]{8})\(.*?\n}\n',keep,helpers,flags=re.S)
    require(ZONE not in helpers,'unresolved original group')
    output=[helpers,CHECK]
    seen=set()
    decl=[]
    for root in sorted(selected):
        name=f'trace_zone_{root:08x}'
        decl.append(f'bool {name}(X86*,uint32_t,uint32_t&,uint32_t&);\n')
        output.append(DEF+name+'(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {\n    switch (va) {\n')
        for base in sorted(by_group[root]):
            body=zones[base].split('    switch (va) {\n',1)[1].split('    default: return false;\n')[0]
            for part in body.split('    case ')[1:]:
                pc=int(part.split('u:',1)[0],16)
                require(pc not in seen and pc&~511==base and owner[pc]==root,'unexpected group member')
                seen.add(pc)
                output.append(stitch(pc,'    case '+part,jumps.get(pc,()),owner))
        output.append('    default: return false;\n    }\n}\n')
    require(seen=={p for p,b in owner.items() if b in selected} and jumps.keys()<=seen,'missing entry')
    def route(m):
        base=int(m[2],16)
        return f'return trace_zone_{routes[base]:08x}(' if base in routes else m[0]
    alt=ROUTE.sub(route,router).replace('stack_region(','trace_region(')
    require(alt.count('return trace_zone_')==len(routes),'incomplete routes')
    return ''.join(decl)+alt,''.join(output),dict(groups=len(selected),zones=len(routes),
            pcs=len(seen),sources=len(jumps),edges=sum(map(len,jumps.values())))


def transform(driver,regions,pcs,owner,jumps):
    start=driver.index(START)
    ext=driver.index('extern "C" {',start)
    begin=driver.index('uint32_t run(uint32_t budget) {',ext)
    end=driver.index('\n}\n}',begin)+3
    kernel=driver[begin:end]
    router=driver[start:ext]
    require(kernel.count('stack_region(&cpu,target,budget,previous)')==1 and
            'run_prefix' not in driver and 'uint32_t dynamic_base() { return 0xce0000u; }' in driver,
            'unexpected kernel')
    active=collect(regions,driver[end+1:].lstrip(),router,pcs)
    lookup,prefix,stats=group(active,router,owner,jumps)
    alt=kernel.replace('stack_region(','trace_region(').replace('uint32_t run(uint32_t budget) {',
        'uint32_t run_prefix(uint32_t budget) {\n    if (g_watch_len|g_dirty_count|recomp_frame_watch) return run(budget);')
    return driver[:ext]+lookup+driver[ext:end]+alt+driver[end:],prefix,stats


def rewrite(source,paired):
    m=snapshot(source)
    require(paired and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'expected paired stack-single')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    driver,extra,stats=transform((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),
                                 pcs,*select(source,pcs))
    m['sources'].append('prefix.cpp')
    m['exports'].append('run_prefix')
    for name,body in [('driver.cpp',driver),('prefix.cpp',extra)]:
        (source/name).write_text(body)
        m['files'][name]=sha(source/name)
    for name in ('trace_groups.py','trace_pair.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(stats),flush=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    print(json.dumps(build_trial(cli.parse_args().output,True,rewrite)))
