"""Paired stack-single trial: one observer guard per straight-line MOV group."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_arena import ARENA, START, collect
from tools.perf.zone_dot import HEADER, ZONE

REG=r'c->r\[[0-7]\]'
IMM=r'0x[0-9a-f]{1,8}u'
COMMENT=r'  /\* [0-9a-f]{8} MOV [^*\n]+ \*/\n'
STORE=re.compile(rf'    wr32\(({IMM}|{REG}|\({REG} \+ {IMM}\)), \(uint32_t\)\(({REG}|{IMM})\)\);'+COMMENT)
LOAD=re.compile(rf'    ({REG}) = rd32\(({IMM})\);'+COMMENT)
LIMIT=1<<30


def emit(matches):
    original=''.join(m[0] for m in matches)
    if sum(m.re==STORE for m in matches)<3:
        return original
    bases=set()
    offsets=[]
    lines=[]
    # Keep the original order, including reads from locations just written.
    # Only absolute reads can intervene, and none can change a base register.
    written=set()
    for m in matches:
        if m.re==LOAD:
            reg,addr=m.groups()
            written.add(reg)
            lines.append(f'        memcpy(&{reg},arena+{addr},4);\n')
        else:
            addr,value=m.groups()
            if not addr.startswith('0x'):
                reg,*off=addr.strip('()').split(' + ')
                bases.add(reg)
                offsets.append(int(off[0][:-1],16) if off else 0)
            lines.append(f'        {{ const uint32_t v={value}; memcpy(arena+{addr},&v,4); }}\n')
        if addr.startswith('0x') and not 0x10000<=int(addr[:-1],16)<=LIMIT-4:
            return original
    if len(bases)>1 or bases&written or (offsets and max(offsets)>LIMIT-4):
        return original
    guard='g_mem==arena && !(g_watch_len|g_dirty_count|recomp_frame_watch)'
    if bases:
        base,=bases
        guard+=f' && {base}>=GUEST_NULL_LIMIT && {base}<=GUEST_SIZE-{max(offsets)+4}u'
    return '    if ('+guard+') {\n'+''.join(lines)+'    } else {\n'+original+'    }\n'


def optimize(body,stats):
    parts=[]
    cursor=0
    while first:=STORE.search(body,cursor):
        parts.append(body[cursor:first.start()])
        matches=[first]
        end=first.end()
        while m:=STORE.match(body,end) or LOAD.match(body,end):
            matches.append(m)
            end=m.end()
        while matches[-1].re==LOAD:
            matches.pop()
        cursor=matches[-1].end()
        result=emit(matches)
        if result!=body[first.start():cursor]:
            stats['groups']+=1
            stats['stores']+=sum(m.re==STORE for m in matches)
        parts.append(result)
    return ''.join(parts)+body[cursor:]


def specialize(active,router,head):
    # Only copy the currently routed body. Never substitute plain PUSH/POP
    # for the actual stack specialization. Exclude the prior trap regression.
    allowed={int(k,16) for k in re.findall(r'return (?:stack_)?zone_([0-9a-f]{8})\(',router)}-{0x723e00}
    stats=Counter()
    chosen=set()
    helpers=[]
    for item in active.split(HEADER)[1:]:
        base=int(item[:8],16)&~511
        if base not in allowed:
            continue
        original=item[:item.index('\n}')+2]+'\n'
        body=optimize(original,stats)
        if body!=original:
            chosen.add(base)
            stats['entries']+=1
        helpers.append((base,HEADER+body))
    require(chosen,'no write groups')
    extra=[head,'static_assert(GUEST_SIZE==1073741824u && GUEST_NULL_LIMIT==65536u);\n',
           'alignas(16) extern uint8_t arena[GUEST_SIZE];\n']
    extra.extend(body for base,body in helpers if base in chosen)
    marker=ZONE.replace('zone_','arena_zone_')
    for zone in active.split(marker)[1:]:
        if int(zone[:8],16) in chosen:
            extra.append(marker+zone[:zone.index('\n}')+2]+'\n')
    trial=router.replace('bool stack_region(','bool writes_region(')
    decl=[]
    for base in sorted(chosen):
        name=f'arena_zone_{base:08x}'
        decl.append(f'bool {name}(X86*,uint32_t,uint32_t&,uint32_t&);\n')
        trial,n=re.subn(rf'return (?:stack_)?zone_{base:08x}\(',f'return {name}(',trial)
        require(n==1,'bad write route')
    require(len(extra)==3+sum(base in chosen for base,_ in helpers)+len(chosen),'missing zone')
    return ''.join(decl)+trial,''.join(extra),dict(stats,zones=len(chosen))


def generate(driver,regions,pcs):
    require(driver.count(ARENA)==driver.count('uint8_t *g_mem = arena;')==driver.count(START)==1
            and 'run_prefix' not in driver,'unexpected driver')
    driver=driver.replace(ARENA,ARENA.replace('static ',''))
    start=driver.index(START)
    extern=driver.index('extern "C" {',start)
    begin=driver.index('uint32_t run(uint32_t budget) {',extern)
    end=driver.index('\n}\n}',begin)+3
    router=driver[start:extern]
    active=collect(regions,driver[end+1:].lstrip(),router,pcs)
    lookup,prefix,stats=specialize(active,router,regions.split(HEADER,1)[0])
    kernel=driver[begin:end]
    require(kernel.count('stack_region(')==1,'unexpected kernel')
    trial=kernel.replace('uint32_t run(','uint32_t run_prefix(').replace('stack_region(','writes_region(')
    # A trap can expose different partially committed registers even on
    # the textual fallback branch if LLVM sinks a store. Keep the original
    # compiled kernel for every turn that starts with observers enabled.
    entry='uint32_t run_prefix(uint32_t budget) {'
    require(trial.count(entry)==1,'unexpected paired entry')
    trial=trial.replace(entry,entry+'\n    if (g_watch_len || g_dirty_count || recomp_frame_watch || g_mem!=arena) return run(budget);')
    return driver[:extern]+lookup+driver[extern:end]+trial+driver[end:],prefix,stats


def single(driver,prefix,head):
    # Keep observer and dirty tracking turns on an out-of-line copy of the
    # original kernel. Only the fast path is the public run export.
    entry='uint32_t run(uint32_t budget) {'
    trial='uint32_t run_prefix(uint32_t budget) {'
    require(driver.count(entry)==driver.count(trial)==driver.count('return run(budget);')==1
            and 'run_observed' not in driver and head and prefix.startswith(head)
            and driver.count(head)==1 and 'writes_hot_' not in driver,'unexpected paired writes')
    driver=driver.replace(entry,'static __attribute__((noinline)) '+entry.replace('run(','run_observed('))
    driver=driver.replace('return run(budget);','return run_observed(budget);').replace(trial,entry)
    # A stack-specialized helper can have both the original and rewritten body.
    extra=re.sub(r'\bhot_(?=[0-9a-f]{8}\()', 'writes_hot_',prefix[len(head):])
    require('writes_hot_' in extra and 'run_prefix' not in driver,'missing private helpers')
    return driver+'\n'+extra


def anchored(driver):
    # Keep the existing driver function count. Place the new zone functions
    # in the last translation unit so later shards need fewer relocations.
    entry='uint32_t run(uint32_t budget) {'
    trial='uint32_t run_prefix(uint32_t budget) {'
    watch='g_watch_len || g_dirty_count || recomp_frame_watch || g_mem!=arena'
    require(driver.count(entry)==driver.count(trial)==1,'unexpected write kernels')
    start=driver.index(entry)
    end=driver.index('\n}\n',start)+3
    body=driver[start+len(entry):end-2]
    replacement=body.replace('stack_region(','writes_region(')
    alternate=trial+f'\n    if ({watch}) return run(budget);'+replacement+'}\n'
    require(body.count('stack_region(')==1 and body.rstrip().splitlines()[-1].strip().startswith('return ')
            and driver.startswith(alternate,end),'unexpected fallback or return')
    return (driver[:start]+entry+f'\n    if (!({watch})) {{'+replacement+'    }'+body+'}\n'
            +driver[end+len(alternate):])


def rewrite(source,paired,*,append_zones=False):
    m=snapshot(source)
    require(m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d'
            and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'unexpected stack snapshot')
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    regions=(source/'regions.cpp').read_text()
    driver,prefix,stats=generate((source/'driver.cpp').read_text(),regions,pcs)
    files={}
    if paired:
        m['sources'].append('prefix.cpp')
        if append_zones:
            driver=anchored(driver)
        else:
            m['exports'].append('run_prefix')
        files['prefix.cpp']=prefix
    else:
        driver=single(driver,prefix,regions.split(HEADER,1)[0])
    files['driver.cpp']=driver
    for name,code in files.items():
        (source/name).write_text(code)
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_writes.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(stats))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    mode=cli.add_mutually_exclusive_group()
    mode.add_argument('--single',action='store_true')
    mode.add_argument('--append-zones',action='store_true',
                      help='single entry with a final zone object for chunk reuse measurements')
    mode.add_argument('--late-zones',action='store_true',help='append new zones after libc')
    args=cli.parse_args()
    def transform(source,paired):
        rewrite(source,paired,append_zones=args.append_zones or args.late_zones)
    print(json.dumps(build_trial(args.output,not args.single,transform,late_prefix=args.late_zones)))
