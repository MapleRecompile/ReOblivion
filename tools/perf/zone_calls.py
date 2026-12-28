"""Pair cross-zone CALLs with small copies of the actual stack-single callee zones."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph
from tools.perf.zone_arena import START, collect
from tools.perf.zone_dot import HEADER
from tools.perf.zone_split import SAMPLE, DIGEST
from tools.perf.zone_tail import DEF, ROUTE, definitions

ZONE=DEF+'arena_zone_'


def returns(rows,target):
    pending=[target]
    seen=set()
    exits=[]
    while pending:
        pc=pending.pop()
        if pc in seen:
            continue
        seen.add(pc)
        r=rows[pc]
        if len(seen)>8 or r['exit'].endswith('call'):
            return ()
        if r['exit']=='return':
            exits.append(pc)
        elif r['exit'] in ('branch','jump','fallthrough'):
            for t in r['targets']:
                addr=int(t,16)+0x400000
                if addr in rows and addr>>9==target>>9:
                    pending.append(addr)
    return tuple(sorted(exits))


def select(rows,counts,n=32):
    candidates=[]
    for pc,a,b in counts:
        row=rows.get(pc)
        if not a or not row or row['exit']!='call':
            continue
        t,k=(int(x,16)+0x400000 for x in row['targets'])
        if t not in rows or k not in rows or t>>9==pc>>9 or k>>9!=pc>>9:
            continue
        if 0x723e00 in (pc&~511,t&~511):
            continue
        exits=returns(rows,t)
        if exits:
            candidates.append((pc,t,k,exits,a,b))
    return sorted(candidates,key=lambda x:(-x[4],x[0]))[:n]


def inject(body,pc,t,k,exits,bridge=()):
    marker=f'''        hot_{pc:08x}(c);
        prev={pc:#x}u;
        if (!left || reob_fault) return true;
'''
    resume=f'        if (c->eip == {k:#x}u) {{ --left; goto L_{k:08x}; }}'
    require(body.count(marker+resume)==1 and exits,'unexpected continuation')
    miss=' && '.join(f'prev!={p:#x}u' for p in exits)
    hop=''
    if bridge:
        zone=bridge[0]&~511
        require(zone!=t&~511 and all(x&~511==zone for x in bridge),'invalid second zone')
        match=' || '.join(f'c->eip=={x:#x}u' for x in bridge)
        hop=f'''
            if (!left || reob_fault || prev!={t:#x}u || !({match})) return true;
            --left;
            static_cast<volatile uint32_t&>(prev)=c->eip;
            leaf_{zone:08x}(c,c->eip,left,prev);'''
    # Caller already executed the original PUSH and transferred control. The
    # outer run loop charges the entry and records previous before dispatch.
    # Keep the existing local continuation check after the copied callee.
    return body.replace(marker,marker+f'''        if (c->eip=={t:#x}u && !(g_watch_len|g_dirty_count|recomp_frame_watch)) {{
            --left;
            static_cast<volatile uint32_t&>(prev)={t:#x}u;
            leaf_{t&~511:08x}(c,{t:#x}u,left,prev);{hop}
            if (!left || reob_fault || ({miss}) || c->eip!={k:#x}u) return true;
            // Outer dispatch publishes its entry before a possible Wasm trap.
            // Preserve that store even if the block normally overwrites prev.
            static_cast<volatile uint32_t&>(prev)={k:#x}u;
        }}
''')


def specialize(active,router,edges,bridges=None):
    bridges=bridges or {}
    zones=definitions(active,ZONE)
    sources={p&~511 for p,*_ in edges}
    targets={t&~511 for _,t,*_ in edges}
    require(bridges.keys()<={t for _,t,*_ in edges} and all(bridges.values()),'unused bridge')
    targets.update(pc&~511 for group in bridges.values() for pc in group)
    # Keep shared x87 helpers in their original order. Copy unmodified callee
    # functions before injecting callers, even when the same zone serves both.
    def keep(m):
        return m[0] if int(m[1],16)&~511 in sources|targets else ''
    helpers=re.sub(re.escape(ZONE)+r'[0-9a-f]{8}\(.*?\n}\n','',active,flags=re.S)
    helpers=re.sub(re.escape(HEADER)+r'([0-9a-f]{8})\(.*?\n}\n',keep,helpers,flags=re.S)
    require(ZONE not in helpers and sources|targets<=zones.keys(),'missing active zone')
    extra=[helpers,'''static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
static_assert(stub_base>=0x975000u && return_sentinel<0x401000u);
''']
    for b in sorted(targets):
        extra.append(zones[b].replace(ZONE,'static __attribute__((always_inline)) bool leaf_',1))
    for p,t,k,exits,_,_ in edges:
        bridge=bridges.get(t,())
        last=bridge[0] if bridge else t
        require(t>>9!=p>>9 and k>>9==p>>9 and all(r>>9==last>>9 for r in exits),'invalid edge')
        for pc in (p,t,k,*bridge,*exits):
            require(0x401000<=pc<0x975000 and
                    zones[pc&~511].count(f'    case {pc:#x}u:\n    L_{pc:08x}:\n')==1,
                    'invalid call path case')
        b=p&~511
        zones[b]=inject(zones[b],p,t,k,exits,bridge)
    extra.extend(zones[b] for b in sorted(sources))
    decl=''.join(f'bool arena_zone_{b:08x}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for b in sorted(sources))
    trial=ROUTE.sub(lambda m:'return arena_zone_'+m[2]+'(' if int(m[2],16) in sources else m[0],router)
    require(trial.count('return arena_zone_')==len(sources),'missing caller')
    return decl+trial.replace('stack_region(','calls_region('),''.join(extra)


def direct_zones(zones,callee_router,*,inline_shared=False):
    # The live router already has the exact original callee. Retain that
    # symbol and avoid creating copies of its out-of-line x87 helpers.
    routes=ROUTE.findall(callee_router)
    names={base:name for name,base in routes}
    require(len(names)==len(routes),'ambiguous callee route')
    sources=set(re.findall(r'bool arena_zone_([a-f0-9]{8})',zones))
    targets=set(re.findall(r'bool leaf_([a-f0-9]{8})',zones))
    # A source may also be a target. Its callee must use the original
    # body, never the new arena_zone_ entry recursively.
    require(targets and targets<=names.keys() and all(not names[t].startswith('arena_') for t in targets),
            'missing original callee')
    if inline_shared:
        # Keep only these original, pre-injection bodies as always_inline.
        # Referencing the old out-of-line symbols would retain duplicate
        # functions and shift the indices of most of the cold module.
        shared=sources&targets
        require(shared and 'inline_zone_' not in zones,'missing shared call zones')
        for base in sorted(shared):
            zones=zones.replace('leaf_'+base+'(', 'inline_zone_'+base+'(')
        targets-=shared
    zones=re.sub(r'static __attribute__\(\(always_inline\)\) bool leaf_.*?\n}\n','',zones,flags=re.S)
    zones=re.sub(r'leaf_([a-f0-9]{8})\(',lambda m:names[m[1]]+'(',zones)
    require('leaf_' not in zones and zones.count(ZONE)==len(sources),'missing direct call zone')
    declarations=''.join(f'bool {names[t]}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for t in sorted(targets))
    return declarations,zones


def single_helpers(driver,prefix,callee_router=None,*,inline_shared=False):
    # The driver already contains every specialized helper. Use it verbatim
    # and add only ordinary helpers for newly referenced callees/callers.
    old=definitions(driver,HEADER)
    selected=definitions(prefix,HEADER)
    require(selected and all(old[p]==selected[p] for p in old.keys()&selected.keys()),
            'conflicting call helpers')
    marker='static_assert(image_base<=0x401000u'
    require(prefix.count(marker)==1 and 'bool leaf_' not in driver and 'bool arena_zone_' not in driver,
            'unexpected call helper layout')
    zones=prefix[prefix.index(marker):]
    if callee_router is not None:
        _,zones=direct_zones(zones,callee_router,inline_shared=inline_shared)
    return ''.join(body for p,body in selected.items() if p not in old)+zones


def generate(driver,regions,pcs,edges,paired=True,*,direct=False,inline_shared=False,bridges=None):
    start=driver.index(START)
    extern=driver.index('extern "C" {',start)
    begin=driver.index('uint32_t run(uint32_t budget) {',extern)
    end=driver.index('\n}\n}',begin)+3
    router=driver[start:extern]
    kernel=driver[begin:end]
    require(kernel.count('stack_region(&cpu,target,budget,previous)')==1 and 'run_prefix' not in driver
            and 'uint32_t dynamic_base() { return 0xce0000u; }' in driver,'unexpected kernel')
    active=collect(regions,driver[end+1:].lstrip(),router,pcs)
    lookup,prefix=specialize(active,router,edges,bridges)
    trial=kernel.replace('stack_region(','calls_region(')
    if not paired:
        extra=single_helpers(driver,prefix,router if direct else None,inline_shared=inline_shared)
        return driver[:start]+lookup+driver[extern:begin]+trial+driver[end:]+'\n'+extra,None
    if direct:
        decl,prefix=direct_zones(prefix,router,inline_shared=inline_shared)
        at=prefix.index('static_assert(image_base<=')
        prefix=prefix[:at]+decl+prefix[at:]
    trial=trial.replace('uint32_t run(','uint32_t run_prefix(')
    return driver[:extern]+lookup+driver[extern:end]+trial+driver[end:],prefix


def rewrite(source,paired,*,direct=False,compact=False,inline_shared=False,virtual=False,anchor_indices=False):
    m=snapshot(source)
    report=json.loads(SAMPLE.read_bytes())
    require(sha(SAMPLE)==DIGEST and report['sourceMap']==m['files']['source-map.json'],
            'unexpected profile')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    rows=graph(source,set(pcs))
    bridges={}
    if virtual:
        from tools.perf.virtual_calls import select_virtual
        require(direct,'virtual requires direct calls')
        edges,bridges=select_virtual(rows,report)
        m['generator']['tools/perf/virtual_calls.py']=sha(Path(__file__).with_name('virtual_calls.py'))
    else:
        edges=[]
    if compact:
        from tools.perf.call_coverage import compact_edges
        require(direct,'compact requires direct calls')
        edges+=compact_edges(rows,report)
        require(len({e[0] for e in edges})==len(edges),'duplicate caller')
        m['generator']['tools/perf/call_coverage.py']=sha(Path(__file__).with_name('call_coverage.py'))
    elif not virtual:
        edges=select(rows,report['ordinary']['counts'])
        require(len(edges)==32,'unexpected call count')
    driver,prefix=generate((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),pcs,edges,paired,
                           direct=direct,inline_shared=inline_shared,bridges=bridges)
    if anchor_indices:
        from tools.perf.virtual_calls import anchor_shifts
        require(virtual and compact and inline_shared and not paired,'unexpected shift specialization')
        driver=anchor_shifts(driver)
    files={'driver.cpp':driver}
    if paired:
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
        files['prefix.cpp']=prefix
    for name,code in files.items():
        (source/name).write_text(code)
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_calls.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(dict(calls=len(edges),train=sum(e[4] for e in edges),held=sum(e[5] for e in edges))))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    mode=cli.add_mutually_exclusive_group()
    mode.add_argument('--single',action='store_true')
    mode.add_argument('--direct',action='store_true',help='standalone build using existing callee functions')
    mode.add_argument('--direct-pair',action='store_true',help='compare original and direct calls in one instance')
    mode.add_argument('--compact-pair',action='store_true',help='pair density-ranked direct calls')
    mode.add_argument('--compact',action='store_true',help='standalone density-ranked direct calls')
    cli.add_argument('--inline-shared',action='store_true',help='inline only overlapping targets in compact builds')
    args=cli.parse_args()
    if args.inline_shared and not (args.compact or args.compact_pair):
        cli.error('--inline-shared requires --compact or --compact-pair')
    def transform(source,paired):
        compact=args.compact or args.compact_pair
        rewrite(source,paired,direct=args.direct or args.direct_pair or compact,compact=compact,
                inline_shared=args.inline_shared)
    print(json.dumps(build_trial(args.output,not (args.single or args.direct or args.compact),transform)))
