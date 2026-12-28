"""Measure fixed guest addresses across the active stack, x87 and ordinary zones."""
import argparse
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine
from tools.perf.zone_stack_single import rewrite as stack

ARENA='alignas(16) static uint8_t arena[GUEST_SIZE];'
DECL='alignas(16) uint8_t recomp_guest_arena[GUEST_SIZE];\n#define arena recomp_guest_arena'
START='static __attribute__((always_inline)) bool stack_region('
FIXED='#define RECOMP_STATIC_GUEST_ARENA 1\n#include "arena.inc"'


def accessors(header):
    # Form a wrapping i32 addition first, including for invalid guest addresses.
    # A non-wrapping Wasm memarg offset changes the previous trap semantics.
    addr='reinterpret_cast<uint8_t*>(uintptr_t(RECOMP_GUEST_BASE)+a)'
    require(header.count('RECOMP_GUEST_BASE[a]')==2 and
            header.count('RECOMP_GUEST_BASE + a')==21,'unexpected memory accessors')
    return header.replace('RECOMP_GUEST_BASE + a',addr).replace('RECOMP_GUEST_BASE[a]','*'+addr)


def collect(regions,body,router,pcs):
    # The driver already holds the checked dot, paired-store and stack bodies.
    # Add only the ordinary zones that still receive a direct dispatch.
    head,tail=regions.split(HEADER,1)
    require(body.startswith(head) and head.count('#include "x86.h"')==1,'unexpected hot header')
    entries,*zones=tail.split(ZONE)
    ordinary={int(k,16) for k in re.findall(r'return zone_([0-9a-f]{8})\(',router)}
    parts=[body]
    for entry in entries.split(HEADER):
        if int(entry[:8],16)&~511 in ordinary:
            parts.append(HEADER+entry)
    for zone in zones:
        if int(zone[:8],16) in ordinary:
            parts.append(ZONE+zone)
    code=re.sub(r'\b(?:stack_|pair_|prefix_)?zone_([0-9a-f]{8})\(',r'arena_zone_\1(',''.join(parts))
    seen=[int(e[:8],16) for e in code.split(HEADER)[1:]]
    routed=[int(h,16) for h in re.findall(r'return (?:stack_|pair_|prefix_)?zone_([0-9a-f]{8})\(',router)]
    defined=[int(h,16) for h in re.findall(r'bool arena_zone_([0-9a-f]{8})\(',code)]
    require(sorted(seen)==sorted(pcs) and sorted(routed)==sorted(defined)==sorted({pc&~511 for pc in pcs}),
            'missing or duplicate active zone')
    return code


def transform(driver,regions,pcs,paired):
    require(driver.count(ARENA)==driver.count('uint8_t *g_mem = arena;')==driver.count(START)==1
            and 'run_prefix' not in driver,'unexpected arena driver')
    driver=driver.replace(ARENA,DECL)
    pos=driver.index(START)
    extern=driver.index('extern "C" {',pos)
    start=driver.index('uint32_t run(uint32_t budget) {',extern)
    end=driver.index('\n}\n}',start)+4
    original=driver[start:end-1]
    require(original.count('stack_region(&cpu,target,budget,previous)')==1,'unexpected stack kernel')
    code=collect(regions,driver[end:].lstrip(),driver[pos:extern],pcs)
    active=region_router(pcs,indexed=True,front=True,wide=True)
    active=active.replace('zone_','arena_zone_').replace('bool region(','bool arena_region(')
    trial=original.replace('stack_region(','arena_region(')
    if paired:
        trial=trial.replace('uint32_t run(','uint32_t run_prefix(')
        prefix=code.replace('#include "x86.h"',FIXED)
        return driver[:extern]+active+driver[extern:end-1]+trial+driver[end-1:],prefix
    # Keep the original region router for the snapshot verifier. Only the
    # replacement is called. No alternate entry or extra object is needed.
    base=driver[:pos]+active+driver[extern:start]+trial+'}\n'
    require(base.count('#include "x86.h"')==1,'missing driver header')
    return base.replace('#include "x86.h"',FIXED)+code,None


def rewrite(source,paired):
    m=snapshot(source)
    require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d'
            and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'wrong stack snapshot')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    driver=(source/'driver.cpp').read_text()
    code,prefix=transform(driver,(source/'regions.cpp').read_text(),pcs,paired)
    files={'driver.cpp':code,'arena.inc':accessors((source/'include/x86.h').read_text())}
    if paired:
        files['prefix.cpp']=prefix
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
    for name,text in files.items():
        (source/name).write_text(text)
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_arena.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(output,paired):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    cache=ROOT/'build/obj-cache'
    base=ROOT/'build/fps-stack-single/candidate'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    original=measured(base,pins['stack-single'])
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.fixed-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        counts=stack(src,'both')
        require(counts['entries']==1642 and counts['zones']==778,'changed stack selection')
        rewrite(src,paired)
        result=build(src,target,1,cache)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+int(paired)==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return result['wasm']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    print(json.dumps(generate(args.output,args.paired)))
