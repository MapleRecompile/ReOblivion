"""Use one checked function pointer per 512-byte bucket instead of a large switch."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import region_router, sha, snapshot
from tools.perf.stack_trial import build_trial

ROUTER='static __attribute__((always_inline)) bool '
TYPE='using Route=bool (*)(X86*,uint32_t,uint32_t&,uint32_t&);\n'
SITE='stack_region(&cpu,target,budget,previous)'


def table(router,pcs,paired):
    plain=region_router(pcs,indexed=True,front=True,wide=True)
    expected=plain[plain.index(ROUTER):].replace('bool region(','bool stack_region(')
    require(re.sub(r'return (?:pair_|stack_|prefix_)zone_', 'return zone_',router)==expected,
            'unexpected hot router')
    buckets=sorted({pc>>9 for pc in pcs})
    names=re.findall(r'return ((?:(?:pair|stack|prefix)_)?zone_[0-9a-f]{8})\(',router)
    require([int(name[-8:],16) for name in names]==[b<<9 for b in buckets],
            'wrong zone order')
    selected=dict(zip(buckets,names))
    first,last=buckets[0],buckets[-1]
    # An initialized data array here would move the guest arena and alter
    # behavior for synthetic negative offsets. Populate zero-initialized
    # storage after the arena once, outside the block loop.
    decl=f'Route routes[{last-first+1}]'
    init=decl+';\n__attribute__((noinline)) void fill_routes() {\n    Route volatile* out=routes;\n'
    init+=''.join(f'    out[{i-first}]={name};\n' for i,name in selected.items())+'}\n'
    prefix=''
    if paired:
        prefix='#include "layout.h"\n#include "x86.h"\n'+TYPE
        prefix+=''.join(f'bool {name}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for name in names)
        prefix+=init
    lookup=TYPE+('extern '+decl+';\nvoid fill_routes();\n' if paired else init)
    lookup+=ROUTER+f"""table_region(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{
    const unsigned i=(va>>9)-{first}u;
    if (i>={last-first+1}u) return false;
    const Route fn=routes[i];
    return fn && fn(c,va,left,prev);
}}
"""
    return lookup,prefix


def generate(driver,pcs,paired):
    start=driver.index(ROUTER+'stack_region(')
    end=driver.index('\n}\n',start)+3
    begin=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',begin)+3
    kernel=driver[begin:stop]
    require(driver.count(SITE)==kernel.count(SITE)==1 and 'run_prefix' not in driver,
            'unexpected stack driver')
    lookup,prefix=table(driver[start:end],pcs,paired)
    trial=kernel.replace(SITE,'table_region(&cpu,target,budget,previous)')
    trial=trial.replace('    while (budget--) {',
                        '    if (budget && !routes[0]) fill_routes();\n    while (budget--) {')
    require(trial.count('fill_routes();')==1,'missing route initialization')
    if paired:
        trial=kernel+trial.replace('uint32_t run(','uint32_t run_prefix(')
        start=end
    return driver[:start]+lookup+driver[end:begin]+trial+driver[stop:],prefix


def rewrite(source,paired):
    m=snapshot(source)
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    require(len(pcs)==9042 and len({pc>>9 for pc in pcs})==1439,'unexpected stack selection')
    driver=(source/'driver.cpp').read_text()
    code,prefix=generate(driver,pcs,paired)
    files={'driver.cpp':code}
    if paired:
        files['prefix.cpp']=prefix
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
    for name,body in files.items():
        (source/name).write_text(body)
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_table.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,args.paired,rewrite)))
