"""Private driver trial: bypass the shard lookup for profiled non-zone blocks."""
import argparse
import json
import os
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, sha, snapshot
from tools.perf.paired_walk import kernel
from tools.perf.walk_cpu import graph, slot


def table(pcs):
    require(pcs and len(pcs)==len(set(map(slot,pcs))) and all(0<pc<2**32 for pc in pcs),
            'invalid cold PC selection')
    tags=[0]*8192
    cases=[]
    for i,pc in enumerate(pcs,1):
        tags[slot(pc)]=(i<<32)|pc
        cases.append(f'    case {i}u: fn_{pc:08x}(c); return true;\n')
    return ''.join(f'void fn_{pc:08x}(X86*);\n' for pc in pcs)+f'''static __attribute__((always_inline)) bool direct(X86* c,uint32_t va) {{
    static constexpr uint64_t tags[]={{{','.join(str(t)+'ull' for t in tags)}}};
    const uint64_t tag=tags[(va*2654435761u)>>19];
    if (uint32_t(tag)!=va) return false;
    switch(uint32_t(tag>>32)) {{
{''.join(cases)}    default: return false;
    }}
}}
'''


def pair(source,dest,plan,single=False):
    m=snapshot(source)
    require(m['files']['driver.cpp']==plan['driver'] and m['files']['source-map.json']==plan['sourceMap']
            and 'run_prefix' not in m['exports'] and m.get('dispatch')=='pages-4k',
            'wrong walk build')
    pcs=[int(s,16) for s in plan['selection']['pcs']]
    rows=graph(source,set(pcs))
    require(not set(pcs).intersection(int(x,16)for x in m['sceneRegions']) and
            all(rows[pc]['entry']==f'fn_{pc:08x}' for pc in pcs),'unexpected cold entry')
    raw=(source/'driver.cpp').read_text()
    code=kernel(raw)
    old='|| dispatch(&cpu, target)'
    require(code.count(old)==raw.count('extern "C" {')==1,'unexpected run layout')
    trial=code.replace(old,'|| direct(&cpu,target) '+old)
    if not single:
        trial=code+trial.replace('uint32_t run(', 'uint32_t run_prefix(')
        m['exports'].append('run_prefix')
    driver=raw.replace('extern "C" {',table(pcs)+'extern "C" {').replace(code,trial)
    shutil.copytree(source,dest,copy_function=os.link,
                    ignore=lambda root,names: ['driver.cpp','manifest.json'] if Path(root)==source else [])
    with (dest/'driver.cpp').open('x') as f:
        f.write(driver)
    m['files']['driver.cpp']=sha(dest/'driver.cpp')
    for name in ('cold_route.py','walk_cpu.py','paired_walk.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    with (dest/'manifest.json').open('x') as f:
        f.write(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('report',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--cache',type=Path)
    cli.add_argument('--single',action='store_true',help='build a normal run entry without the A/B wrapper')
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide fresh output')
    args.output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=args.output.parent) as tmp:
        dest=Path(tmp)/'source'
        pair(args.source,dest,json.loads(args.report.read_bytes()),args.single)
        print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
