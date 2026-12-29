"""Try the most frequent dynamic arrivals before each selected zone's PC switch."""
import argparse
from functools import partial
from collections import Counter, defaultdict
import json
import mmap
import subprocess
from pathlib import Path
import re

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine, route_engine
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_calls import PROFILE, DIGEST
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import DEF, ROUTER, definitions, spans
from tools.perf.play_dispatch import selection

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


def late_helpers(driver,regions):
    """Put additional Wasm function indices after the existing game shards."""
    start=driver.index(DEF+'priority_zone_')
    primary,extra=driver[:start],driver[start:]
    require(extra.count(DEF)==59 and HEADER not in extra,'unexpected priority block set')
    # Hot virtual calls may inline a callee body. Resolve that body's own
    # instruction helpers before emitting it in the final translation unit.
    inline=definitions(primary,ROUTER+'inline_zone_')
    selected={int(v,16) for v in re.findall(r'\binline_zone_([0-9a-f]{8})\(c,',extra)}
    require(selected=={0x4d8200} and selected<=inline.keys(),'changed inline callee')
    local=''.join(inline[pc] for pc in sorted(selected))
    require(not re.search(r'\binline_zone_[0-9a-f]{8}\(c,',local),'nested inline zone')
    refs=sorted(set(re.findall(r'\b((?:stack_)?zone_[0-9a-f]{8})\(c,',extra+local)))
    decl=''.join('bool '+name+'('+ARGS+');\n' for name in refs)
    helpers=definitions(primary,HEADER)
    pcs=sorted({int(v,16) for v in re.findall(r'\bhot_([0-9a-f]{8})\(c\)',extra+local)})
    require(pcs and set(pcs)<=helpers.keys(),'missing instruction helper')
    head=regions.split(HEADER,1)[0]
    # The 0x6d8000 lookup loops need the exact original template and
    # arena. Give that array external linkage without allocating a copy.
    array='static uint8_t arena[GUEST_SIZE];'
    signature='template<bool Five>\nstatic __attribute__((always_inline)) bool lookup_batch('
    require(primary.count(array)==primary.count(signature)==1 and extra.count('lookup_batch<')==2,
            'changed lookup dependencies')
    begin=primary.index(signature)
    lookup=primary[begin:primary.index('\n}\n',begin)+3]
    primary=primary.replace(array,'uint8_t arena[GUEST_SIZE];')
    head+='alignas(16) extern uint8_t arena[GUEST_SIZE];\n'+lookup
    return primary,head+decl+''.join(helpers[pc] for pc in pcs)+local+extra


def rewrite(source,paired,*,late=False):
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
    regions=(source/'regions.cpp').read_text()
    driver=transform(path.read_text(),regions,chosen)
    driver,extra=late_helpers(driver,regions) if late else (driver,'')
    path.write_text(driver)
    m['files'][path.name]=sha(path)
    path=source/'prefix.cpp'
    path.write_text(path.read_text()+route_engine.CONTROL+extra)
    m['files'][path.name]=sha(path)
    m['exports'].extend(['route_select','route_count'])
    for tool in (Path(__file__),Path(route_engine.__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    return stats


def check_entry(lines,targets):
    """Allow block headers and hoisted constants but require the first branches in order."""
    ops=[]
    for line in lines.splitlines():
        match=re.match(r'^\s*[a-f0-9]+:\s+([^#]+)',line)
        if match:
            parts=match[1].split()
            if parts[0]!='block':
                ops.append(parts)
    i=0
    for pc in targets:
        if i+1<len(ops) and ops[i][0]=='i32.const' and ops[i+1][0]=='local.set':
            i+=2
        require(i+4<=len(ops) and ops[i:i+3]==[['local.get','1'],['i32.const',str(pc)],['i32.eq']]
                and ops[i+3][0]=='br_if',f'missing priority branch at {pc:#x}')
        i+=4


def check(path):
    source=ROOT/'generated/post'
    m=snapshot(source)
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in m['sceneRegions']),m['files']['source-map.json'],reports)
    require(sha(PROFILE)==DIGEST,'unexpected dynamic profile')
    chosen,stats=choose(set(pcs),json.loads(PROFILE.read_bytes())['edges'])
    with path.open('rb') as file,mmap.mmap(file.fileno(),0,access=mmap.ACCESS_READ) as data:
        ranges=list(spans(data,b'priority_zone_'))
    require(len(ranges)==len(chosen),'wrong number of priority functions')
    ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
    tool=Path(ld).with_name('llvm-objdump')
    text=subprocess.check_output([tool,'-d','--no-show-raw-insn',f'--start-address={ranges[0][0]}',
                                  f'--stop-address={ranges[-1][1]}',path],text=True)
    parts=re.split(r'^\w+ <priority_zone_([0-9a-f]+)\(.*?>:',text,flags=re.M)
    bodies={int(z,16):s for z,s in zip(parts[1::2],parts[2::2],strict=True)}
    require(bodies.keys()==chosen.keys(),'changed priority function set')
    for zone,targets in chosen.items():
        check_entry(bodies[zone],targets)
    return dict(**stats,priorityBytes=sum(b-a for a,b in ranges),wasmBytes=path.stat().st_size,sha256=sha(path))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    mode=cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--output',type=Path)
    mode.add_argument('--check',type=Path,help='verify linked branches in a built candidate directory')
    cli.add_argument('--late-zones',action='store_true',help='link the 59 new zone functions after cached shards')
    args=cli.parse_args()
    if args.output:
        build_trial(args.output,True,partial(rewrite,late=args.late_zones),late_prefix=True)
    print(json.dumps(check((args.check or args.output)/'oblivion.wasm')))
