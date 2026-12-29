"""Try the most frequent dynamic arrivals before each selected zone's PC switch."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine, route_engine
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_calls import PROFILE, DIGEST
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import DEF, ROUTER, definitions

ROUTE=re.compile(r'return ((?:(?:stack|pair|prefix|arena)_)?zone_([0-9a-f]{8}))\(c,va,left,prev\);')
ARGS='X86* c,uint32_t va,uint32_t& left,uint32_t& prev'
CALL='calls_region(&cpu,target,budget,previous)'
SWITCH='    switch (va) {\n'
# Thunks with their own address tables and a previous trap-state regression.
EXCLUDE={0x7ff000,0x974c00,0x723e00}


def choose(pcs,edges):
    sizes=Counter(p&~511 for p in pcs)
    train=defaultdict(Counter)
    held=Counter()
    for group in edges.values():
        for _,pc,a,b in group:
            if not pc:  # The sampler has no zone for an unknown destination.
                continue
            require(pc in pcs and min(a,b)>=0,'unexpected dynamic target')
            if a:
                train[pc&~511][pc]+=a
            held[pc]+=b
    chosen={}
    for zone,counts in sorted(train.items()):
        if zone in EXCLUDE or sizes[zone]<8 or counts.total()<100:
            continue
        top=sorted(counts,key=lambda pc:(-counts[pc],pc))[:2]
        if 5*sum(counts[p] for p in top)>=4*counts.total():
            chosen[zone]=top
    return chosen,dict(zones=len(chosen),entries=sum(map(len,chosen.values())),
                       heldHits=sum(held[p] for group in chosen.values() for p in group),
                       heldSelected=sum(n for p,n in held.items() if p&~511 in chosen),
                       heldTotal=held.total())


def prioritize(body,name,zone,targets):
    marker=DEF+name+'('
    require(body.startswith(marker) and body.count(SWITCH)==1 and zone not in EXCLUDE and
            1<=len(set(targets))==len(targets)<=2,'unexpected priority zone')
    checks=[]
    for pc in targets:
        label=f'L_{pc:08x}'
        require(pc&~511==zone and body.count(f'    case {pc:#x}u:\n    {label}:\n')==1,
                'missing priority label')
        # Only the miss traverses the empty side effect. Keep LLVM from
        # folding these tests together or back into the sparse switch.
        checks.append(f'    if (__builtin_expect(va=={pc:#x}u,1)) goto {label};\n'
                      '    __asm__ volatile("");\n')
    return body.replace(marker,DEF+f'priority_zone_{zone:08x}(',1).replace(SWITCH,''.join(checks)+SWITCH)


def transform(driver,regions,chosen):
    start=driver.index(ROUTER+'calls_region(')
    end=driver.index('extern "C" {',start)
    run=driver.index(route_engine.KERNEL,end)
    last=driver.index('\n}\n}',run)
    router=driver[start:end]
    original=driver[run+len(route_engine.KERNEL):last]
    signature='calls_region('+ARGS+')'
    require(router.count(signature)==1 and original.count(CALL)==1 and chosen and
            'priority_zone_' not in driver and 'route_enabled' not in driver,'unexpected reference route')
    # Keep one constexpr index, with a compile-time choice of callee in
    # each always-inlined loop. No additional initialized data segment.
    routes=ROUTE.findall(router)
    names={int(base,16):name for name,base in routes}
    require(len(names)==len(routes) and chosen.keys()<=names.keys(),'missing or duplicate zone route')
    router=router.replace(signature,'calls_region('+ARGS+',bool priority)')
    decl=[]
    copies=[]
    # Reuse the active stack/x87/virtual-call helpers in driver.cpp. Only
    # ordinary functions from regions.cpp may need additional hot bodies.
    known=definitions(driver,HEADER)
    ordinary=definitions(regions,HEADER)
    helpers=[]
    for zone,targets in sorted(chosen.items()):
        name=names[zone]
        code=regions if name.startswith('zone_') else driver
        marker=DEF+name+'('
        pos=code.index(marker)
        body=code[pos:code.index('\n}\n',pos)+3]
        for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);',body):
            pc=int(key,16)
            if name.startswith('zone_'):
                require(pc in ordinary and (pc not in known or known[pc]==ordinary[pc]),
                        'conflicting ordinary priority helper')
                if pc not in known:
                    known[pc]=ordinary[pc]
                    helpers.append(known[pc])
            require(pc in known,'missing priority helper')
        copies.append(prioritize(body,name,zone,targets))
        dst=f'priority_zone_{zone:08x}'
        decl.append(f'bool {dst}({ARGS});\n')
        call=name+'(c,va,left,prev);'
        router=router.replace('return '+call,f'return priority ? {dst}(c,va,left,prev) : '+call)
    require(router.count('return priority ?')==len(chosen),'missing priority call')
    loops=('extern unsigned route_enabled,route_runs[2];\n'+route_engine.KERNEL+
           '\n    const bool selected = route_enabled!=0;\n    ++route_runs[selected];\n'
           '    if (!selected) {'+original.replace(CALL,CALL[:-1]+',false)')+'\n    }'+
           original.replace(CALL,CALL[:-1]+',true)'))
    return (driver[:start]+''.join(decl)+router+driver[end:run]+loops+driver[last:]+'\n'+
            ''.join(helpers)+''.join(copies))


def rewrite(source,paired):
    require(paired,'expected late reference prefix')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==route_engine.DRIVER and m['sources'][-1]=='prefix.cpp'
            and sha(PROFILE)==DIGEST,'unexpected reference engine or dynamic profile')
    profile=json.loads(PROFILE.read_bytes())
    require(profile['sourceMap']==m['files']['source-map.json'],'changed source map')
    chosen,stats=choose({int(key,16) for key in m['sceneRegions']},profile['edges'])
    require(stats['zones']==59 and stats['entries']==108,'unexpected priority selection')
    path=source/'driver.cpp'
    path.write_text(transform(path.read_text(),(source/'regions.cpp').read_text(),chosen))
    m['files'][path.name]=sha(path)
    path=source/'prefix.cpp'
    path.write_text(path.read_text()+route_engine.CONTROL)
    m['files'][path.name]=sha(path)
    m['exports'].extend(['route_select','route_count'])
    for tool in (Path(__file__),Path(route_engine.__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    return stats


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,rewrite,late_prefix=True)))
