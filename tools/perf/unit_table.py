"""A/B the original driver and an exact entry filter on one set of translated units."""
import argparse
from bisect import bisect_right
import json
import os
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, page_dispatch, region_router, sha, snapshot
from tools.perf.paired_walk import kernel


def units(keys,last):
    require(keys and sorted(set(keys))==keys and 0<=keys[0]<=keys[-1]<=last<2**32
            and last-keys[0]<2**24,'invalid unit range')
    # Every byte in a bucket must map to this same unit. Defer any split
    # to the original dispatcher, including splits in the very first bucket.
    out=[]
    for i in range(keys[0]>>9,(last>>9)+1):
        first=bisect_right(keys,max(keys[0],i<<9))-1
        final=bisect_right(keys,(i<<9)+511)-1
        out.append(keys[first] if first==final else None)
    return out


def entries(hot,keys,last):
    require(hot and min(hot)>=keys[0] and max(hot)<=last,'invalid hot range')
    zones=sorted({pc&~511 for pc in hot})
    require(max(len(zones),len(keys))<65536,'table index overflow')
    loc={address:i+1 for i,address in enumerate(zones)}
    mask=[0]*(16*len(zones))
    for pc in hot:
        mask[(loc[pc&~511]-1)*16+((pc>>5)&15)]|=1<<(pc&31)
    ids={address:i+1 for i,address in enumerate(keys)}
    slots=[loc.get(i<<9,0) | ids.get(unit,0)<<16
           for i,unit in enumerate(units(keys,last),keys[0]>>9)]
    return zones,slots,mask


def packed(hot,low,slots):
    # [cold unit:12 | 8 x 64-byte occupancy bits | hot zone:12].
    # The original exact switch still checks PCs inside occupied slices.
    require(all((tag&65535)<4096 and (tag>>16)<4096 for tag in slots),'slot overflow')
    out=[(tag&65535) | ((tag>>16)<<20) for tag in slots]
    for pc in hot:
        out[(pc>>9)-(low>>9)]|=1<<(12+((pc>>6)&7))
    return out


def routers(hot,keys,last,mode):
    zones,slots,mask=entries(hot,keys,last)
    require(mode in ('packed','exact'),'bad trial')
    if mode=='packed':
        slots=packed(hot,keys[0],slots)
    tags=','.join(str(i)+'u' for i in slots)
    cases=''.join(f'    case {i}u: return unit_{addr:08x}(c,pc);\n'
                  for i,addr in enumerate(keys,1))
    links=''.join(f'    case {i}u: if (zone_{addr:08x}(c,pc,left,prev)) return true; break;\n'
                  for i,addr in enumerate(zones,1))
    test='id'
    declaration=''
    if mode=='exact':
        declaration='static constexpr uint32_t mask[]={'+','.join(str(i)+'u' for i in mask)+'};'
        test+=' && ((mask[(id-1)*16+((pc>>5)&15)]>>(pc&31))&1u)'
        shift,limit=16,65535
    else:
        shift,limit=20,4095
        test='tag & (1u<<(12+((pc>>6)&7)))'
    return f'''static __attribute__((always_inline)) bool route(X86* c,uint32_t pc,uint32_t& left,uint32_t& prev) {{
    static constexpr uint32_t tags[]={{{tags}}};
    {declaration}
    if (pc<{keys[0]:#x}u || pc>{last:#x}u) return false;
    const auto tag=tags[(pc>>9)-{keys[0]>>9}u], id=tag&{limit}u;
    if ({test}) switch(id) {{
{links}    }}
    switch(tag>>{shift}) {{
{cases}    default: return dispatch(c,pc);
    }}
}}
'''


def audit(hot,keys,last):
    """Check both encodings for every possible in-range PC, including holes."""
    hot=set(hot)
    zones,slots,mask=entries(hot,keys,last)
    tags=packed(hot,keys[0],slots)
    for pc in range(keys[0],last+1):
        i=(pc>>9)-(keys[0]>>9)
        tag,compact=slots[i],tags[i]
        z,unit=tag&65535,tag>>16
        require((compact&4095)==z and compact>>20==unit,'route encoding mismatch')
        require(not unit or unit==bisect_right(keys,pc),'cold route mismatch')
        require(not z or zones[z-1]==pc&~511,'zone mismatch')
        hit=z and mask[(z-1)*16+((pc>>5)&15)]&(1<<(pc&31))
        require(bool(hit)==(pc in hot),'exact membership mismatch')
        require(not hit or compact & (1<<(12+((pc>>6)&7))),'missing hot slice')


def pair(source,dest,mode,verify=False,single=False):
    m=snapshot(source)
    require(m.get('regionIndex')=='u16-driver' and 'regionOwners' not in m and
            'run_prefix' not in m['exports'] and m.get('dispatch')=='pages-4k','expected a wide unpaired source')
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    raw=(source/'driver.cpp').read_text()
    dispatch=(source/'dispatch.inc').read_text()
    keys=[int(s,16) for s in re.findall(r'^bool unit_([a-f0-9]{8})\(',dispatch,re.M)]
    last=int(re.search(r'va > (0x[0-9a-f]+)u',dispatch)[1],16)
    require(page_dispatch(keys,last)==dispatch and raw.count('extern "C" {')==1 and
            raw.count(region_router(pcs,indexed=True,front=True,wide=True))==1,'unexpected original routers')
    if verify:
        audit(pcs,keys,last)
    code=kernel(raw)
    old='((target >= 0x401000u && target < 0x975000u) && region(&cpu,target,budget,previous)) || dispatch(&cpu, target)'
    require(code.count(old)==1 and min(pcs)>=0x401000 and max(pcs)<0x975000,'unexpected driver kernel')
    trial=code.replace(old,'route(&cpu,target,budget,previous)')
    if not single:
        trial=code+trial.replace('uint32_t run(', 'uint32_t run_prefix(')
        m['exports'].append('run_prefix')
    driver=raw.replace('extern "C" {',routers(pcs,keys,last,mode)+'extern "C" {').replace(code,trial)
    # Immutable units are shared read-only. Never link either file rewritten here.
    shutil.copytree(source,dest,copy_function=os.link,
                    ignore=lambda root,names: ['driver.cpp','manifest.json'] if Path(root)==source else [])
    with (dest/'driver.cpp').open('x') as f:
        f.write(driver)
    m['files']['driver.cpp']=sha(dest/'driver.cpp')
    m['generator']['tools/perf/unit_table.py']=sha(Path(__file__))
    with (dest/'manifest.json').open('x') as f:
        f.write(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--mode',choices=['packed','exact'],required=True)
    cli.add_argument('--cache',type=Path)
    cli.add_argument('--audit',action='store_true')
    cli.add_argument('--single',action='store_true',help='build a normal run entry without the A/B wrapper')
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide fresh output')
    args.output.parent.mkdir(exist_ok=True,parents=True)
    with TemporaryDirectory(dir=args.output.parent) as work:
        dest=Path(work)/'source'
        pair(args.source,dest,args.mode,args.audit,args.single)
        print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
