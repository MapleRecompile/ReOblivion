"""Private integer flag trial over the active stack-single hot translations."""
import argparse
import json
import mmap
import subprocess
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import region_router, sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_arena import START, collect
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import spans

PARITY='c->eflags_pf = parity8(r_);'
POPCOUNT='c->eflags_pf = 1u ^ (__builtin_popcount(uint32_t(r_) & 255u) & 1u);'
BORROW=re.compile(r'(^        uint32_t a_ = [^;\n]+, b_ = [^;\n]+;\n'
                  r'        uint64_t rf_ = \(uint64_t\)a_ - b_;\n'
                  r'        uint32_t r_ = \(uint32_t\)rf_ & 0xffffffffu;\n'
                  r'(?:        c->r\[[0-7]\] = r_;\n)?)'
                  r'        c->eflags_cf = \(uint32_t\)\(\(rf_ >> 32\) & 1u\);$',re.M)


def lower(code):
    # No memory expression is duplicated. Both operands are the existing
    # uint32_t temporaries, even for a register overwritten with the result.
    code,sub=BORROW.subn(r'\1        c->eflags_cf = (a_ < b_);',code)
    count=code.count(PARITY)
    return code.replace(PARITY,POPCOUNT),dict(parity=count,borrow=sub)


def transform(driver,regions,pcs,paired):
    start=driver.index(START)
    extern=driver.index('extern "C" {',start)
    run=driver.index('uint32_t run(uint32_t budget) {',extern)
    end=driver.index('\n}\n}',run)+4
    original=driver[run:end-1]
    require(original.count('stack_region(&cpu,target,budget,previous)')==1 and
            'run_prefix' not in driver,'unexpected stack kernel')
    code=collect(regions,driver[end:].lstrip(),driver[start:extern],pcs)
    code=code.replace('arena_zone_', 'flag_zone_')
    # Limit rewriting to generated instructions. Leave helpers, the old
    # dispatcher, the cold shards and the shared x86 ABI untouched.
    parts=code.split(HEADER)
    changed=set()
    totals=dict(parity=0,borrow=0,blocks=0)
    for i in range(1,len(parts)):
        body,sep,rest=parts[i].partition('\n}')
        require(sep,'incomplete translated function')
        body,counts=lower(body)
        if any(counts.values()):
            changed.add(int(body[:8],16)&~511)
            totals['blocks']+=1
            for k,n in counts.items():
                totals[k]+=n
            parts[i]=body+sep+rest
    require(all(totals.values()),'no matching hot flag updates')
    code=HEADER.join(parts)
    router=region_router(pcs,indexed=True,front=True,wide=True)
    router=router.replace('zone_','flag_zone_').replace('bool region(','bool flag_region(')
    # Re-enter unchanged zones through their original functions. Duplicating
    # the two import thunk switches also duplicates their lookup tables and
    # shifts the guest arena, changing the behavior of wrapping addresses.
    names=re.findall(r'return ((?:stack_|prefix_|pair_)?zone_([0-9a-f]{8}))\(',driver[start:extern])
    shared={key:name for name,key in names if int(key,16) not in changed and
            (paired or name.startswith('zone_'))}
    router=re.sub(r'flag_zone_([0-9a-f]{8})\(',lambda m:shared.get(m[1],m[0][:-1])+'(',router)
    totals['changedZones']=len(changed)
    kernel=original.replace('stack_region(','flag_region(')
    if paired:
        kernel=kernel.replace('uint32_t run(','uint32_t run_prefix(')
        return driver[:extern]+router+driver[extern:end-1]+kernel+driver[end-1:],code,totals
    return driver[:start]+router+driver[extern:run]+kernel+'}\n'+code,None,totals


def rewrite(source,paired):
    m=snapshot(source)
    require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d'
            and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'unexpected hot sources')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    driver,prefix,totals=transform((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),pcs,paired)
    print(json.dumps(totals),flush=True)
    files={'driver.cpp':driver}
    if paired:
        files['prefix.cpp']=prefix
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
    for name,text in files.items():
        (source/name).write_text(text)
        m['files'][name]=sha(source/name)
    for name in ('zone_arena.py','zone_flags.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def verify(path):
    """Count surviving popcounts only in the trial zones, ignoring helpers."""
    ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
    tool=Path(ld).with_name('llvm-objdump')
    with path.open('rb') as file,mmap.mmap(file.fileno(),0,access=mmap.ACCESS_READ) as data:
        ranges=list(spans(data,b'flag_zone_'))
    code=subprocess.check_output([tool,'-d','--no-show-raw-insn',f'--start-address={ranges[0][0]}',
                                  f'--stop-address={ranges[-1][1]}',path])
    counts=[0]*len(ranges)
    index=0
    for m in re.finditer(rb'^\s*([0-9a-f]+):\s+i32\.popcnt\b',code,re.M):
        pc=int(m[1],16)
        while ranges[index][1]<=pc:
            index+=1
        if ranges[index][0]<=pc:
            counts[index]+=1
    require(any(counts),'no linked hot popcounts')
    return dict(linkedZones=len(counts),withPopcount=sum(n>0 for n in counts),popcount=sum(counts))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--paired',action='store_true')
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    result=build_trial(args.output,args.paired,rewrite)
    print(json.dumps(dict(**result,**verify(args.output/'oblivion.wasm'))))
