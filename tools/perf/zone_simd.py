"""Compare automatic SIMD selection in hot zones with the ordinary stack build."""
import argparse
from collections import Counter
import json
import mmap
from pathlib import Path
import re
import subprocess

from tools.analyze.pe import require
from tools.build_client import region_router, sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_arena import START, collect
from tools.perf.zone_tail import spans

# Share these pure thunk switches to avoid duplicating the compiler's
# constant address tables before guest memory, as in the flags trial.
THUNKS=(0x7ff000,0x974c00)


def transform(driver,regions,pcs,paired=True):
    start=driver.index(START)
    extern=driver.index('extern "C" {',start)
    run=driver.index('uint32_t run(uint32_t budget) {',extern)
    end=driver.index('\n}\n}',run)+4
    original=driver[run:end-1]
    require(original.count('stack_region(&cpu,target,budget,previous)')==1 and
            'run_prefix' not in driver,'unexpected stack kernel')
    prefix=collect(regions,driver[end:].lstrip(),driver[start:extern],pcs)
    prefix=prefix.replace('arena_zone_', 'simd_zone_')
    prefix='#ifndef __wasm_simd128__\n#error SIMD dispatch feature required\n#endif\n'+prefix
    router=region_router(pcs,indexed=True,front=True,wide=True)
    router=router.replace('zone_', 'simd_zone_').replace('bool region(','bool simd_region(')
    for pc in THUNKS:
        thunk=f'zone_{pc:08x}('
        require(driver[start:extern].count('return '+thunk)==1 and
                router.count('return simd_'+thunk)==1,'unexpected thunk router')
        router=router.replace('simd_'+thunk,thunk)
    trial=original.replace('stack_region(','simd_region(').replace('uint32_t run(','uint32_t run_prefix(')
    if paired:
        return driver[:extern]+router+driver[extern:end-1]+trial+driver[end-1:],prefix
    # Retain the generated base router for snapshot validation. Replace the
    # stack dispatcher and its helpers, without leaving two runnable paths.
    kernel=trial.replace('uint32_t run_prefix(','uint32_t run(')
    return driver[:start]+router+driver[extern:run]+kernel+'}\n'+prefix,None


def rewrite(source,paired):
    m=snapshot(source)
    require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d'
            and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'unexpected hot sources')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    driver,prefix=transform((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),pcs,paired)
    files={'driver.cpp':driver}
    if paired:
        m['exports'].append('run_prefix')
        m['sources'].append('prefix.cpp')
        files['prefix.cpp']=prefix
    for name,text in files.items():
        (source/name).write_text(text)
        m['files'][name]=sha(source/name)
    for name in ('zone_arena.py','zone_simd.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


SIMD=re.compile(rb'^\s*([0-9a-f]+):\s+((?:v128|i8x16|i16x8|i32x4|i64x2|f32x4|f64x2)\.[\w.]+)',re.M)


def counts(code,ranges):
    ops=Counter()
    seen=set()
    i=0
    for match in SIMD.finditer(code):
        pc=int(match[1],16)
        while i<len(ranges) and pc>=ranges[i][1]:
            i+=1
        if i<len(ranges) and pc>=ranges[i][0]:
            ops[match[2].decode()]+=1
            seen.add(i)
    return dict(zones=len(ranges),vectorized=len(seen),instructions=ops.total(),ops=dict(ops))


def inspect(path):
    ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
    tool=Path(ld).with_name('llvm-objdump')
    with path.open('rb') as file,mmap.mmap(file.fileno(),0,access=mmap.ACCESS_READ) as data:
        ranges=list(spans(data,b'simd_zone_'))
    code=subprocess.check_output([tool,'-d','--no-show-raw-insn',f'--start-address={ranges[0][0]}',
                                  f'--stop-address={ranges[-1][1]}',path])
    return counts(code,ranges)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--single',action='store_true',help='compile only the SIMD entry in driver.cpp')
    args=cli.parse_args()
    result=build_trial(args.output,not args.single,rewrite,simd_source='driver.cpp' if args.single else 'prefix.cpp')
    print(json.dumps(dict(**result,**inspect(args.output/'oblivion.wasm'))))
