"""Split stack-single's direct router by ordinary-frame entry frequency. Omit --output for stats."""
import argparse
from collections import Counter
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import region_router, sha, snapshot
from tools.perf.play_dispatch import selection
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph
from tools.perf.zone_table import ROUTER, SITE

SAMPLE=REPORT/'ordinary-blocks-d8300c31d256-512.json'
DIGEST='080b378601002cee0d5862837557e1f7d07649b8ecaee2bd5e390ae6245016a5'


def rank(rows,counts,hot):
    # A local direct predecessor can bypass the router. A CALL continuation
    # is a saved address, not the next direct edge. This proxy misses dynamic
    # entries at local targets and cannot account for holes in a bucket.
    eligible=set(rows)
    for pc,row in rows.items():
        targets=row['targets']
        if row['exit'].endswith('call'):
            targets=targets[:-1]
        for target in targets:
            dest=int(target,16)+0x400000
            if dest>>9==pc>>9:
                eligible.discard(dest)
    train,held=Counter(),Counter()
    for pc,a,b in counts:
        if pc in eligible:
            train[pc>>9]+=a
            held[pc>>9]+=b
    order=sorted({pc>>9 for pc in rows},key=lambda b:(-train[b],b))
    require(0<hot<len(order),'need both hot and remaining zones')
    info={'hot':hot,'eligiblePCs':len(eligible),'zones':len(order)}
    for name,tally in [('train',train),('held',held)]:
        info[name]={'eligibleSamples':sum(tally.values()),'hotSamples':sum(tally[i] for i in order[:hot])}
    return order,info


def split(router,pcs,order,hot,paired):
    plain=region_router(pcs,indexed=True,front=True,wide=True)
    expected=plain[plain.index(ROUTER):].replace('bool region(','bool stack_region(')
    require(re.sub(r'return (?:pair_|stack_|prefix_)zone_', 'return zone_',router)==expected,
            'unexpected stack router')
    buckets=sorted({pc>>9 for pc in pcs})
    names=re.findall(r'return ((?:(?:pair|stack|prefix)_)?zone_[0-9a-f]{8})\(',router)
    require(sorted(order)==buckets and 0<hot<len(order) and
            [int(n[-8:],16) for n in names]==[b<<9 for b in buckets],'invalid split order')
    targets=dict(zip(buckets,names))
    first,last=buckets[0],buckets[-1]
    ids={b:i for i,b in enumerate(order,1)}
    decl=f'unsigned short split_ids[{last-first+1}]'
    prefix=''
    if paired:
        # Avoid shifting the guest arena with another initialized data segment.
        prefix=decl+';\n__attribute__((noinline)) void fill_split() {\n    volatile unsigned short* out=split_ids;\n'
        prefix+=''.join(f'    out[{b-first}]={ids[b]};\n' for b in buckets)+'}\n'
        code='extern '+decl+';\nvoid fill_split();\n'
    else:
        values=','.join(str(ids.get(i,0)) for i in range(first,last+1))
        code='static constexpr '+decl+'={'+values+'};\n'
    cases=[f'    case {ids[b]}u: return {targets[b]}(c,va,left,prev);\n' for b in order]
    params='X86* c,uint32_t va,uint32_t& left,uint32_t& prev'
    code+=f"""static __attribute__((noinline)) bool split_rest({params},unsigned id) {{
    switch (id) {{
{''.join(cases[hot:])}    default: return false;
    }}
}}
{ROUTER}split_region({params}) {{
    const unsigned i=(va>>9)-{first}u;
    if (i>={last-first+1}u) return false;
    const unsigned id=split_ids[i];
    switch (id) {{
    case 0u: return false;
{''.join(cases[:hot])}    default: return split_rest(c,va,left,prev,id);
    }}
}}
"""
    return code,prefix


def generate(driver,pcs,order,hot,paired):
    start=driver.index(ROUTER+'stack_region(')
    end=driver.index('\n}\n',start)+3
    begin=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',begin)+3
    kernel=driver[begin:stop]
    require(driver.count(SITE)==kernel.count(SITE)==1 and 'run_prefix' not in driver,
            'unexpected stack driver')
    lookup,prefix=split(driver[start:end],pcs,order,hot,paired)
    trial=kernel.replace(SITE,SITE.replace('stack_region','split_region'))
    if paired:
        loop='    while (budget--) {'
        require(trial.count(loop)==1,'missing run loop')
        trial=trial.replace(loop,'    if (budget && !split_ids[0]) fill_split();\n'+loop)
        trial=kernel+trial.replace('uint32_t run(','uint32_t run_prefix(')
        start=end
    return driver[:start]+lookup+driver[end:begin]+trial+driver[stop:],prefix


def rewrite(source,paired,*,pcs,order,hot):
    m=snapshot(source)
    require(tuple(int(k,16) for k in m['sceneRegions'])==pcs,'different stack selection')
    code,prefix=generate((source/'driver.cpp').read_text(),pcs,order,hot,paired)
    files={'driver.cpp':code}
    if paired:
        files['prefix.cpp']=prefix
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
    for name,body in files.items():
        (source/name).write_text(body)
        m['files'][name]=sha(source/name)
    for path in (Path(__file__),SAMPLE):
        m['generator'][path.resolve().relative_to(ROOT).as_posix()]=sha(path)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--hot',type=int,default=128)
    cli.add_argument('--output',type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    report=json.loads(SAMPLE.read_bytes())
    digest=m['files']['source-map.json']
    require(sha(SAMPLE)==DIGEST and report['sourceMap']==digest==sha(source/'source-map.json'),
            'different ordinary profile or source map')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in m['sceneRegions']),digest,reports)
    rows=graph(source,set(pcs))
    require(len(pcs)==9042 and len({pc>>9 for pc in pcs})==1439 and set(pcs)==rows.keys(),
            'unexpected visits selection')
    order,info=rank(rows,report['ordinary']['counts'],args.hot)
    if args.output:
        change=partial(rewrite,pcs=pcs,order=order,hot=args.hot)
        info['wasm']=build_trial(args.output,args.paired,change)
    print(json.dumps(info))


if __name__=='__main__':
    main()
