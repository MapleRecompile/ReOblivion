"""Pair hot range guards and by-value budgets against the original private Wasm driver."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.paired_walk import kernel, rename


def specialize(regions,count):
    head='__attribute__((noinline)) bool zone_'
    signature='(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {'
    prefix,sep,rest=regions.partition(head)
    body=sep+rest
    require(count>0 and body.count(head)==body.count(signature)==count,'unexpected zone signatures')
    require(body.count('default: return false;')==count and
            'return' not in body.replace('return true;','').replace('default: return false;',''),
            'unexpected zone exits')
    # Preserve per-block previous-site writes, including fault and budget exits.
    return prefix+body.replace('bool zone_','uint32_t zone_').replace(
        signature,'(X86* RECOMP_CTX c, uint32_t va, uint32_t left, uint32_t& RECOMP_CTX prev) {'
    ).replace('return true;','return left;').replace('return false;','return ~0u;')


def specialize_driver(router,code):
    needle='if (!(((target >= 0x401000u && target < 0x975000u) && region(&cpu,target,budget,previous)) || dispatch(&cpu, target)))'
    require(code.count(needle)==1 and code.count('while (budget--)')==1,'unexpected run loop')
    # The outer loop already debited one block. left <= UINT32_MAX-1, so
    # even on the maximal run budget a UINT32_MAX result can only mean a miss.
    replacement='''const uint32_t next = (target >= 0x401000u && target < 0x975000u)
            ? region(&cpu,target,budget,previous) : ~0u;
        if (next!=~0u) budget=next;
        else if (!dispatch(&cpu, target))'''
    require(router.count('bool region(')==1 and router.count('uint32_t& left')==1 and
            router.count('bool zone_')==router.count('X86*,uint32_t,uint32_t&,uint32_t&'),
            'unexpected driver signatures')
    router=router.replace('bool zone_','uint32_t zone_').replace('bool region(','uint32_t region(').replace(
        'uint32_t& left','uint32_t left').replace('X86*,uint32_t,uint32_t&,uint32_t&','X86*,uint32_t,uint32_t,uint32_t&')
    router=router.replace('return false;','return ~0u;')
    return rename(router),rename(code.replace(needle,replacement)).replace('uint32_t run(','uint32_t run_prefix(')


STOP_CHECKS='''        if (target == return_sentinel) return reason = Returned;
        if (((target >= stub_base && target < stub_end) || (target >= dynamic_base() && target < dynamic_base()+65536u)) && !(target & 15))
            return reason = NeedsHost;
        if (target < image_base || target - image_base >= image_size)
            return reason = InvalidPC;
'''


def fastpath(raw,code):
    # The hot PC interval is wholly mapped inside the guest image and
    # disjoint from all import ranges and the return sentinel.
    require('uint32_t dynamic_base() { return 0xce0000u; }' in raw,'unexpected dynamic range')
    start=code.index('        if (target == return_sentinel)')
    end=code.index('        previous = target;')
    check=code[start:end]
    require(check==STOP_CHECKS,'unexpected stop checks')
    enclosed='''        static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
        static_assert(return_sentinel<0x401000u && stub_base>=0x975000u);
        if (target<0x401000u || target>=0x975000u) {
'''+''.join('    '+line for line in check.splitlines(True))+'''        }
'''
    return code[:start]+enclosed+code[end:]


def pair(source,dest,mode):
    m=snapshot(source)
    require(m.get('regionIndex')=='u16-driver' and 'regionOwners' not in m and
            'run_prefix' not in m['exports'] and 'prefix.cpp' not in m['files'],'expected unpaired wide driver')
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    base=region_router(pcs,indexed=True,front=True,wide=True)
    raw=(source/'driver.cpp').read_text()
    require(raw.count(base)==raw.count('extern "C" {')==1,'unexpected driver')
    code=kernel(raw)
    fast=code if mode=='budget' else fastpath(raw,code)
    zones=(source/'regions.cpp').read_text()
    if mode=='guards':
        router=rename(base)
        extra=rename(fast).replace('uint32_t run(','uint32_t run_prefix(')
    else:
        router,extra=specialize_driver(base,fast)
        zones=specialize(zones,base.count('bool zone_'))
    shutil.copytree(source,dest)
    driver=raw.replace('extern "C" {',router+'extern "C" {')
    (dest/'driver.cpp').write_text(driver.replace(code,code+extra))
    (dest/'prefix.cpp').write_text(rename(zones))
    m['exports'].append('run_prefix')
    m['sources'].append('prefix.cpp')
    for name in ('driver.cpp','prefix.cpp'):
        m['files'][name]=sha(dest/name)
    m['generator']['tools/perf/value_budget.py']=sha(Path(__file__))
    (dest/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--cache',type=Path)
    cli.add_argument('--mode',choices=['guards','budget','combined'],required=True)
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide a fresh output directory')
    with TemporaryDirectory() as work:
        dest=Path(work)/'source'
        pair(args.source,dest,args.mode)
        print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
