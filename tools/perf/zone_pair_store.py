"""Specialize consecutive single-result x87 operations on the measured dot driver."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot_single import specialize_visits
from tools.perf.zone_dot import HEADER, ZONE, MUL, STORE, REG

PAIR=re.compile('^'+MUL.replace('<true>','<(true|false)>')+
                STORE.replace('fto_float','(fto_float|reob_x87_store)'),re.M)


def emit(rows):
    spans=defaultdict(int)
    for a,b,_,dst,_ in rows:
        for expr in (a,b,dst):
            m=REG.fullmatch(expr.strip('()'))
            if not m:
                return None
            reg,offset=m.groups()
            size=int(offset or '0',16)+4
            if size>4096:
                return None
            spans[reg]=max(spans[reg],size)
    # Bound every address before entering the group, but compute loads
    # and stores in pairs. A later input may alias an earlier output.
    tests=['!g_watch_len','!g_dirty_count','!recomp_frame_watch']
    for reg,size in spans.items():
        tests.append(f'c->r[{reg}]>=GUEST_NULL_LIMIT && c->r[{reg}]<=GUEST_SIZE-{size}u')
    lines=['    if ('+' && '.join(tests)+') {','        double result;']
    for a,b,mul,dst,store in rows:
        lines.extend([f'        result=pair_binary<{mul}>(c,rd32({a}),rd32({b}));',
                      f'        wrf32({dst},{store}(c,result));'])
    # All products and sums use the same single temporary physical slot.
    # Even when empty its final unrounded value is part of the CPU image.
    lines.append('''        c->fpu_top&=7u;
        fset(c,7,result);
        ftag_put(c,c->fpu_top+7,FTAG_EMPTY);
    } else {
''')
    return '\n'.join(lines)


def rewrite(body):
    matches=list(PAIR.finditer(body))
    result=[]
    i=end=hits=0
    while i<len(matches):
        start=matches[i].start()
        result.append(body[end:start])
        rows=[]
        while i<len(matches) and (not rows or matches[i].start()==end):
            rows.append(matches[i].groups())
            end=matches[i].end()
            i+=1
        trial=emit(rows) if len(rows)>=2 else None
        if trial:
            hits+=len(rows)
            result.extend([trial,body[start:end],'    }\n'])
        else:
            result.append(body[start:end])
    return ''.join(result)+body[end:],hits


def specialize(code):
    header,tail=code.split(HEADER,1)
    binary=header[header.index('template<bool Multiply>'):header.index('static inline float reob_x87_store')]
    require(binary.count('ST(c, 0)')==1,'unexpected x87 helper')
    binary=binary.replace('reob_x87_binary','pair_binary').replace('ST(c, 0)','std::bit_cast<float>(left)')
    bodies,*zones=tail.split(ZONE)
    entries={}
    hits={}
    for entry in bodies.split(HEADER):
        pc=int(entry[:8],16)
        if pc&~511 in (0x716e00,0x749c00):
            continue
        entries[pc],n=rewrite(entry)
        if n:
            hits[pc]=n
    selected={pc&~511 for pc in hits}
    output=[header,binary]
    output.extend(HEADER+entry for pc,entry in entries.items() if pc&~511 in selected)
    output.extend(ZONE.replace('zone_','pair_zone_')+z for z in zones if int(z[:8],16) in selected)
    return ''.join(output),selected,hits


def pair(source):
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'expected measured 1439-zone code')
    code=(source/'driver.cpp').read_text()
    require('run_prefix' not in code and 'prefix.cpp' not in m['files'],'already paired')
    router=region_router(tuple(int(x,16) for x in m['sceneRegions']),indexed=True,front=True,wide=True)
    router=router.replace('bool region(','bool dot_region(')
    for pc in (0x716e00,0x749c00):
        router=router.replace(f'zone_{pc:08x}',f'prefix_zone_{pc:08x}')
    require(code.count(router)==1,'unexpected dot driver')
    prefix,zones,hits=specialize((source/'regions.cpp').read_text())
    require(hits=={0x4b5f50:2,0x5323ce:2,0x6c6580:7,0x717040:7,0x7595c0:2,
                   0x773950:2,0x7a9120:2,0x87194d:7,0x8af1cd:5,0x8b84fd:7},'unexpected pair sites')
    trial=router.replace('bool dot_region(','bool trial_region(')
    for pc in zones:
        trial=trial.replace(f'zone_{pc:08x}',f'pair_zone_{pc:08x}')
    start=code.index('uint32_t run(uint32_t budget) {')
    end=code.index('\n}\n}',start)+3
    body=code[start:end]
    require(body.count('dot_region(')==1,'unexpected kernel')
    extra=body.replace('uint32_t run(','uint32_t run_prefix(').replace('dot_region(','trial_region(')
    code=code[:end]+extra+code[end:]
    (source/'driver.cpp').write_text(code.replace(router,router+trial))
    (source/'prefix.cpp').write_text(prefix)
    m['exports'].append('run_prefix')
    m['sources'].append('prefix.cpp')
    for name in ('driver.cpp','prefix.cpp'):
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_pair_store.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(ROOT/'generated'),'provide fresh output')
    args.output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=args.output.parent) as work:
        src=Path(work)/'source'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        pair(src)
        print(build(src,args.output,1,ROOT/'build/obj-cache')['wasm']['sha256'])
