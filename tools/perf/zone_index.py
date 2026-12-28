"""Compare private zone experiments with the original walk in one module."""
import argparse
from collections import defaultdict
import json
import os
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.paired_walk import kernel, rename


def indices(pcs):
    groups=defaultdict(list)
    for pc in pcs:
        groups[pc&~511].append(pc)
    tables={}
    for base,group in groups.items():
        require(len(set(group))==len(group),'duplicate PC')
        if len(group)<5:
            continue
        require(len(group)<=255,'entry index overflow')
        table=bytearray(512)
        for i,pc in enumerate(group,1):
            table[pc-base]=i
        tables[base]=table
    return tables


def specialize(regions,pcs):
    tables=indices(pcs)
    marker='__attribute__((noinline)) bool zone_'
    header,*zones=regions.split(marker)
    output=[header]
    seen=set()
    for body in zones:
        base=int(body[:8],16)
        if base not in tables:
            continue
        table=tables[base]
        require(base not in seen and body.count('    switch (va) {')==1 and
                body.count('    default: return false;')==1,'unexpected zone')
        seen.add(base)
        cases=re.findall(r'^    case (0x[0-9a-f]+)u:',body,re.M)
        require(sorted(int(k,16) for k in cases)==[base+i for i,n in enumerate(table) if n],
                'zone targets differ from manifest')
        # The exact, verified outer router has already selected va >> 9.
        # Zero is a hole, so default still reaches the ordinary cold lookup.
        lookup='    static constexpr unsigned char ordinal[]={'+','.join(map(str,table))+'};\n'
        body=body.replace('    switch (va) {',lookup+'    switch (ordinal[va&511u]) {')
        for k in cases:
            body=body.replace(f'    case {k}u:',f'    case {table[int(k,16)-base]}u:')
        output.append(marker+body)
    require(seen and seen==tables.keys(),'missing indexed zone')
    return rename(''.join(output)),seen


def prepare(source,dest,arena=False,matrix=False,counts=False,dot=False):
    require(not counts or matrix,'counters require --matrix')
    m=snapshot(source)
    require(m.get('regionIndex')=='u16-driver' and not m.get('regionOwners') and
            'run_prefix' not in m['exports'] and 'prefix.cpp' not in m['files'],'expected unpaired driver')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    router=region_router(pcs,indexed=True,front=True,wide=True)
    raw=(source/'driver.cpp').read_text()
    require(raw.count(router)==raw.count('extern "C" {')==1,'unexpected router')
    code=kernel(raw)
    require(code.count('region(&cpu,target,budget,previous)')==1,'unexpected router call')
    if matrix:
        require(not arena and m['files']['regions.cpp']=='1c3103e40681bef1b45035019e666c5ddbe135692898b5f3217134e39a10d774'
                and m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
                'unexpected transform code')
        trial=router.replace('bool region(','bool prefix_region(').replace('zone_00717000','prefix_zone_00717000')
        path=Path(__file__).with_name('zone_matrix.inc')
        zones=path.read_text()
        if counts:
            m['exports'].append('caller_count')
            zones='#define REOB_MATRIX_COUNTS\n'+zones
        m['generator']['tools/perf/zone_matrix.inc']=sha(path)
    elif arena:
        require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
                'unexpected guest accessors')
        decl='alignas(16) static uint8_t arena[GUEST_SIZE];'
        require(raw.count(decl)==1 and 'uint8_t *g_mem = arena;' in raw,'unknown guest arena')
        raw=raw.replace(decl,'alignas(16) uint8_t recomp_guest_arena[GUEST_SIZE];\n#define arena recomp_guest_arena')
        trial=rename(router)
        zones='#define RECOMP_STATIC_GUEST_ARENA 1\n'+rename((source/'regions.cpp').read_text())
        require(zones.count('#include "x86.h"')==1,'unexpected zone header')
        zones=zones.replace('#include "x86.h"','#include "arena.inc"')
        header=(source/'include/x86.h').read_text()
        # Folding the arena base into a Wasm memarg changes wraparound at
        # high addresses. Do the wasm32 addition before converting to a
        # pointer. Leave the watch, dirty and null checks in place.
        address='reinterpret_cast<uint8_t*>(uintptr_t(RECOMP_GUEST_BASE)+a)'
        header=header.replace('RECOMP_GUEST_BASE + a',address).replace('RECOMP_GUEST_BASE[a]','*'+address)
    else:
        if dot:
            from tools.perf import zone_dot
            require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
                    'unexpected x87 helpers')
            zones,indexed=zone_dot.specialize((source/'regions.cpp').read_text())
            for tool in ('zone_dot.py','x87_shapes.py'):
                m['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
        else:
            zones,indexed=specialize((source/'regions.cpp').read_text(),pcs)
        trial=router.replace('bool region(','bool prefix_region(')
        for base in indexed:
            name=f'zone_{base:08x}'
            trial=trial.replace(name,'prefix_'+name)
    kernel_body=code+rename(code).replace('uint32_t run(','uint32_t run_prefix(')
    driver=raw.replace('extern "C" {',trial+'extern "C" {').replace(code,kernel_body)
    shutil.copytree(source,dest,copy_function=os.link,
                    ignore=lambda root,names: ['driver.cpp','manifest.json'] if Path(root)==source else [])
    files=[('driver.cpp',driver),('prefix.cpp',zones)]
    if arena:
        files.append(('arena.inc',header))
    m['sources'].append('prefix.cpp')
    m['exports'].append('run_prefix')
    for name,data in files:
        with (dest/name).open('x') as f:
            f.write(data)
        m['files'][name]=sha(dest/name)
    m['generator']['tools/perf/zone_index.py']=sha(Path(__file__))
    with (dest/'manifest.json').open('x') as f:
        f.write(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--cache',type=Path,required=True)
    group=cli.add_mutually_exclusive_group()
    group.add_argument('--dot',action='store_true',help='fuse balanced three-term x87 products')
    group.add_argument('--matrix',action='store_true',help='test local temporary results in two x87 transforms')
    cli.add_argument('--counts',action='store_true',help='separate matrix hit and fallback count build')
    group.add_argument('--arena',action='store_true',help='test fixed guest addressing instead of entry indices')
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide fresh output')
    args.output.parent.mkdir(exist_ok=True,parents=True)
    with TemporaryDirectory(dir=args.output.parent) as work:
        dest=Path(work)/'source'
        prepare(args.source,dest,args.arena,args.matrix,args.counts,args.dot)
        # Verified cache hits go straight to the read-only linker inputs.
        copy=shutil.copyfile
        def link(src,dst,*a,**kw):
            if Path(src).parent==args.cache and Path(src).suffix=='.o':
                return os.link(src,dst)
            return copy(src,dst,*a,**kw)
        with patch.object(shutil,'copyfile',link):
            print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
