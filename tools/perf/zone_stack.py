"""Experiment with guarded groups of stack words on the single store dispatcher."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine

PUSH=re.compile(r'''    \{   /\* [0-9a-f]{8} PUSH [^*\n]+ \*/
        uint32_t v_ = (c->r\[[0-7]\]|0x[0-9a-f]+u);
        c->r\[4\] -= 4; wr32\(c->r\[4\], v_\);
    \}
''')
CALL=re.compile(r'''    \{   /\* [0-9a-f]{8} CALL 0x[0-9a-f]+ \*/
        c->r\[4\] -= 4; wr32\(c->r\[4\], (0x[0-9a-f]+u)\);
        (recomp_call\(c, 0x[0-9a-f]+u\);)
    \}
''')
POP=re.compile(r'''    \{   /\* [0-9a-f]{8} POP [A-Z]+ \*/
        uint32_t v_ = rd32\(c->r\[4\]\); c->r\[4\] \+= 4;
        (c->r\[[0123567]\]) = v_;
    \}
''')
RET=re.compile(r'    c->eip = rd32\(c->r\[4\]\); c->r\[4\] \+= (\d+)u; recomp_return\(c\); return;  /\* [0-9a-f]{8} RET[^*\n]*\*/\n')


def emit(words,push,step,exit_code,original):
    # One continuous in-arena span. No wrap, stores into CPU state, observers
    # or faulting accesses can intervene. Unaligned little-endian memcpy is
    # intentional. POP ESP and PUSH [mem] are never recognized.
    size=4*len(words)
    first=f'c->r[4]-{size}u' if push else 'c->r[4]'
    lines=['    {',f'        const uint32_t addr={first};',
           f'        if (addr>=GUEST_NULL_LIMIT && addr<=GUEST_SIZE-{size}u &&',
           '            !(g_watch_len|g_dirty_count|recomp_frame_watch)) {']
    for i in range(0,len(words),2):
        lo=words[i]
        two=i+1<len(words)
        bits=64 if two else 32
        name=f'word{i}'
        addr=f'addr+{4*i}u'
        if push:
            value=f'uint64_t({lo}) | (uint64_t({words[i+1]})<<32)' if two else lo
            lines.extend([f'            const uint{bits}_t {name}={value};',
                          f'            memcpy(RECOMP_GUEST_BASE+({addr}),&{name},{bits//8});'])
        else:
            lines.extend([f'            const uint{bits}_t {name}=rd{bits}({addr});',
                          f'            {lo}=uint32_t({name});'])
            if two:
                lines.append(f'            {words[i+1]}=uint32_t({name}>>32);')
    lines.append('            c->r[4]=addr;' if push else f'            c->r[4]+={step}u;')
    if exit_code:
        lines.append('            '+exit_code)
    return '\n'.join(lines)+'\n        } else {\n'+original+'        }\n    }\n'


def groups(body,push,counts):
    pattern,tail=(PUSH,CALL) if push else (POP,RET)
    cursor=0
    parts=[]
    while match:=pattern.search(body,cursor):
        start=match.start()
        parts.append(body[cursor:start])
        words=[]
        while match:
            val=match[1]
            if push and val=='c->r[4]':
                val=f'(c->r[4]-{4*len(words)}u)'
            words.append(val)
            cursor=match.end()
            match=pattern.match(body,cursor)
        step=len(words)*4
        exit_code=''
        if last:=tail.match(body,cursor):
            cursor=last.end()
            if push:
                words.append(last[1])
                exit_code=last[2]
            else:
                words.append('c->eip')
                step+=int(last[1])
                exit_code='recomp_return(c); return;'
        original=body[start:cursor]
        if len(words)>1:
            counts['push' if push else 'pop']+=1
            counts['words']+=len(words)
            parts.append(emit(words[::-1] if push else words,push,step,exit_code,original))
        else:
            parts.append(original)
    return ''.join(parts)+body[cursor:]


def specialize(regions,router,mode):
    header,tail=regions.split(HEADER,1)
    bodies,*zones=tail.split(ZONE)
    chosen=set()
    counts=Counter()
    entries=[]
    for item in bodies.split(HEADER):
        base=int(item[:8],16)&~511
        if base in (0x41cc00,0x723e00) or f'return zone_{base:08x}(' not in router:
            continue
        body=item
        for push,kind in ((True,'push'),(False,'pop')):
            if mode in (kind,'both'):
                body=groups(body,push,counts)
        if body!=item:
            counts['entries']+=1
            chosen.add(base)
        entries.append((base,HEADER+body))
    require(chosen,'no groups selected')
    extra=[header]+[s for b,s in entries if b in chosen]
    extra.extend(ZONE.replace('zone_','stack_zone_')+z for z in zones if int(z[:8],16)&~511 in chosen)
    return ''.join(extra),chosen,dict(counts,zones=len(chosen))


def paired(driver,regions,mode):
    start=driver.index('static __attribute__((always_inline)) bool trial_region(')
    end=driver.index('extern "C" {',start)
    router=driver[start:end]
    extra,chosen,counts=specialize(regions,router,mode)
    trial=router.replace('trial_region(','stack_region(')
    declarations=[]
    for base in sorted(chosen):
        name=f'zone_{base:08x}'
        require(router.count(f'return {name}(')==extra.count(f'bool stack_{name}(')==1,'missing zone')
        declarations.append(f'bool stack_{name}(X86*,uint32_t,uint32_t&,uint32_t&);\n')
        trial=trial.replace('return '+name+'(','return stack_'+name+'(')
    idx=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',idx)+3
    run=driver[idx:stop]
    require(run.count('trial_region(')==1 and 'run_prefix' not in driver,'unexpected store kernel')
    alt=run.replace('uint32_t run(','uint32_t run_prefix(').replace('trial_region(','stack_region(')
    return driver[:end]+''.join(declarations)+trial+driver[end:stop]+alt+driver[stop:],extra,counts


def rewrite(source,mode):
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'unexpected visits region code')
    driver=source/'driver.cpp'
    code,extra,counts=paired(driver.read_text(),(source/'regions.cpp').read_text(),mode)
    driver.write_text(code)
    (source/'prefix.cpp').write_text(extra)
    m['exports'].append('run_prefix')
    m['sources'].append('prefix.cpp')
    for name in ('driver.cpp','prefix.cpp'):
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_stack.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    return counts


def generate(output,mode):
    base=ROOT/'build/fps-pair-store-single/candidate'
    cache=ROOT/'build/obj-cache'
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(base,pins['pair-store-single'])
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.stack-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        counts=rewrite(src,mode)
        result=build(src,target,1,cache)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+1==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return dict(counts,wasm=result['wasm']['sha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--mode',choices=('both','push','pop'),default='both')
    args=cli.parse_args()
    print(json.dumps(generate(args.output,args.mode)))
