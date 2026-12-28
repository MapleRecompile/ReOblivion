"""Compare multiple exterior dispatchers in one Wasm instance, without replaying a save between variants."""
import argparse
import json
import os
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.walk_blocks import capture, normalize


def kernel(driver):
    source=driver[driver.index('uint32_t run(uint32_t budget) {'):]
    require(source.endswith('}\n}\n'),'unexpected end of driver')
    return source[:-2]


def rename(text):
    return text.replace('zone_','prefix_zone_').replace('region(','prefix_region(')


def combine(prefix,steady,work):
    base,full=snapshot(prefix),snapshot(steady)
    require(base['files'].keys()==full['files'].keys() and
            {k for k,v in base['files'].items() if full['files'][k]!=v}=={'driver.cpp','regions.cpp'},
            'expected only region routing differences')
    routers=[region_router(tuple(int(pc,16) for pc in m['sceneRegions']),indexed=True,front=True,
                           wide=m.get('regionIndex')=='u16-driver',owners=m.get('regionOwners',()))
             for m in (base,full)]
    raw=(steady/'driver.cpp').read_text()
    require(raw.count(routers[1])==raw.count('extern "C" {')==1 and
            raw.replace(routers[1],routers[0])==(prefix/'driver.cpp').read_text(),'mismatched drivers')
    code=kernel(raw)
    early=rename(code).replace('uint32_t run(','uint32_t run_prefix(')
    driver=raw.replace('extern "C" {',rename(routers[0])+'extern "C" {')
    full['exports'].append('run_prefix')
    shutil.copytree(steady,work)
    (work/'driver.cpp').write_text(driver.replace(code,code+early))
    (work/'prefix.cpp').write_text(rename((prefix/'regions.cpp').read_text()))
    full['sources'].append('prefix.cpp')
    for file in ('driver.cpp','prefix.cpp'):
        full['files'][file]=sha(work/file)
    full['generator']['tools/perf/paired_walk.py']=sha(Path(__file__))
    (work/'manifest.json').write_text(json.dumps(full,sort_keys=True,indent=2)+'\n')


def measure(key,folder,order):
    options=os.environ.get('NODE_OPTIONS','')+' --import=./tools/perf/paired_walk.mjs'
    with patch.dict(os.environ,NODE_OPTIONS=options.strip(),REOBLIVION_WALK_PAIR=order):
        result=normalize(capture(key,timing=folder))
    require(result['wasm']==json.loads((folder/'objects.json').read_bytes())['wasm']['sha256'],
            'unexpected paired module')
    sample=result['sample']
    require(sample['pattern']==order and len(sample['frames'])==44 and
            all(f['elapsedUs']>0 for f in sample['frames']),'incomplete paired walk')
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cmd=cli.add_subparsers(dest='command',required=True)
    create=cmd.add_parser('build')
    create.add_argument('--prefix',type=Path,required=True)
    create.add_argument('--steady',type=Path,required=True)
    create.add_argument('--output',type=Path,required=True)
    create.add_argument('--cache',type=Path)
    replay=cmd.add_parser('run')
    replay.add_argument('--from-wasm',required=True)
    replay.add_argument('--build',type=Path,required=True)
    replay.add_argument('--order',choices=['ABBA','BAAB'],required=True)
    replay.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    if args.command=='build':
        require(not args.output.exists() and not args.output.is_symlink(),'provide a fresh output directory')
        with TemporaryDirectory() as tmp:
            source=Path(tmp)/'source'
            combine(args.prefix,args.steady,source)
            print(build(source,args.output,1,args.cache)['wasm']['sha256'])
    else:
        result=measure(args.from_wasm,args.build,args.order)
        args.output.write_text(json.dumps(result,indent=2)+'\n')
