"""Reproduce a measured interactive dispatcher from generated/post in a disposable directory."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, region_router, region_source, sha, snapshot
from tools.export.regions import WALK_PCS
from tools.trial_routes import compare_objects


def selection(old,source_map,reports):
    pcs=set(old)
    for extra in [WALK_PCS]+[tuple(int(x,16) for x in r['selection']['added']) for r in reports]:
        require(len(set(extra))==len(extra) and not pcs.intersection(extra),'overlapping walk selections')
        pcs.update(extra)
    for r in reports:
        require(r['sourceMap']==source_map or source_map in r['selection'].get('verifiedRegionSources',{}),
                'walk selection for a different source map')
    require(min(pcs)>>12==min(old)>>12 and max(pcs)>>12==max(old)>>12,'walk selection outside routed pages')
    return tuple(sorted(pcs))


def prepare(source,dest,variant):
    m=snapshot(source)
    require(m.get('regionIndex')=='u8-driver' and not m.get('walkPrefix') and not m.get('regionOwners'),
            'expected the ordinary post-window source')
    names=['steady','wide']+(['visits'] if variant=='visits' else [])
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in names]
    old=tuple(int(k,16) for k in m['sceneRegions'])
    pcs=selection(old,m['files']['source-map.json'],reports)
    before=region_router(old,indexed=True,front=True)
    after=region_router(pcs,indexed=True,front=True,wide=True)
    driver=(source/'driver.cpp').read_text()
    require(driver.count(before)==1,'unexpected post driver')
    wanted=set(pcs)
    mapping={}
    with (source/'source-map.json').open() as stream:
        for line in stream:
            if line.startswith('"0x') and int(line[1:11],16)+0x400000 in wanted:
                mapping.update(json.loads('{'+line.strip().rstrip(',')+'}'))
    shutil.copytree(source,dest)
    shutil.copyfile(ROOT/'runtime/walk_prefix.inc',dest/'walk_prefix.inc')
    (dest/'driver.cpp').write_text(driver.replace(before,after))
    (dest/'regions.cpp').write_text(region_source(dest,mapping,pcs,indexed=True,front=True,walk_prefix=True))
    m.update(walkPrefix=True,sceneRegions=[f'0x{pc:08X}' for pc in pcs],regionIndex='u16-driver')
    for name in ('walk_prefix.inc','driver.cpp','regions.cpp'):
        m['files'][name]=sha(dest/name)
    for path in [Path(__file__),ROOT/'runtime/walk_prefix.inc',ROOT/'tools/export/regions.py',
                 *(REPORT/f'walk-{name}.json' for name in names)]:
        m['generator'][path.resolve().relative_to(ROOT).as_posix()]=sha(path)
    (dest/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(variant,output):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_text())
    base=ROOT/'build/post'
    original=json.loads((base/'objects.json').read_bytes())
    require(sha(base/'oblivion.wasm')==original['wasm']['sha256']==pins['baseline'],'unmeasured baseline')
    require(not output.exists() and not output.is_symlink() and
            not output.resolve().is_relative_to(ROOT/'generated'),'provide a fresh build output')
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.dispatch-') as work:
        source,target=Path(work)/'source',Path(work)/'candidate'
        prepare(ROOT/'generated/post',source,variant)
        result=build(source,target,1,ROOT/'build/obj-cache')
        compare_objects(original,result)
        require(result['wasm']['sha256']==pins[variant],'unmeasured dispatcher, refusing to install')
        target.rename(output)
        return result['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--variant',choices=['wide','visits'],default='visits')
    cli.add_argument('--output',type=Path)
    args=cli.parse_args()
    print(generate(args.variant,args.output or ROOT/'build'/('fps-'+args.variant)/'candidate'))
