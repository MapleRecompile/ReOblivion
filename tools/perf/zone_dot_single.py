"""Build a private single-run dot-product trial for --dispatch. Never install it."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.paired_walk import kernel
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import specialize
from tools.trial_routes import compare_objects


def single_driver(raw,pcs,zones,selected):
    router=region_router(pcs,indexed=True,front=True,wide=True)
    require(raw.count(router)==raw.count('extern "C" {')==1 and
            'run_prefix' not in raw and 'prefix_region' not in raw,'unexpected visits driver')
    body=kernel(raw)
    site='region(&cpu,target,budget,previous)'
    require(body.count(site)==1 and selected=={0x716e00,0x749c00},'unexpected dot routing')
    trial=router.replace('bool region(','bool dot_region(')
    for base in sorted(selected):
        name=f'zone_{base:08x}'
        require(router.count(f'return {name}(')==1 and zones.count(f'bool prefix_{name}(')==1,
                'missing dot zone')
        trial=trial.replace(name,'prefix_'+name)
    # The ordinary region source and its generated router remain available
    # to the snapshot checks. Only dot_region is reachable from run. Append
    # the helper definitions after the driver so macros cannot affect it.
    driver=raw.replace('extern "C" {',trial+'extern "C" {')
    return driver.replace(body,body.replace(site,'dot_'+site))+'\n'+zones


def specialize_visits(source,reference):
    manifest=snapshot(source)
    require(manifest.get('regionIndex')=='u16-driver' and not manifest.get('regionOwners') and
            manifest['files']['regions.cpp']==reference['regions'] and
            manifest['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d' and
            'run' in manifest['exports'] and 'run_prefix' not in manifest['exports'] and
            'prefix.cpp' not in manifest['sources'],'unexpected visits snapshot')
    pcs=tuple(int(k,16) for k in manifest['sceneRegions'])
    require(len(pcs)==9042 and len({pc>>9 for pc in pcs})==1439,'wrong visits selection')
    zones,selected=specialize((source/'regions.cpp').read_text())
    driver=source/'driver.cpp'
    driver.write_text(single_driver(driver.read_text(),pcs,zones,selected))
    manifest['files']['driver.cpp']=sha(driver)
    for tool in ('zone_dot_single.py','zone_dot.py','x87_shapes.py','paired_walk.py'):
        manifest['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')


def verify_visits(original,trial):
    def hashes(record):
        items=record['objects']
        result={o['source']:o['sha256'] for o in items}
        require(len(result)==len(items),'duplicate object')
        return result
    a,b=hashes(original),hashes(trial)
    require(a.keys()==b.keys() and {k for k in a if a[k]!=b[k]}=={'driver.cpp'},
            'expected only driver.cpp to change from visits')


def measured(path,pin):
    data=json.loads((path/'objects.json').read_bytes())
    require(data['wasm']['sha256']==pin==sha(path/'oblivion.wasm'),'unexpected reference module')
    return data


def generate(output,visits=None):
    post=ROOT/'build/post'
    cache=ROOT/'build/obj-cache'
    protected=[ROOT/'generated',post,cache]+([visits] if visits else [])
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in protected),
            'provide a fresh output outside existing builds')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    reference=json.loads((REPORT/'walk-zone-dot.json').read_bytes())
    require(reference['base']==pins['visits'],'unexpected dot reference')
    baseline=measured(post,pins['baseline'])
    original=measured(visits,pins['visits']) if visits else None
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.dot-') as tmp:
        source,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',source,'visits')
        specialize_visits(source,reference)
        trial=build(source,target,1,cache)
        compare_objects(baseline,trial)
        if original:
            verify_visits(original,trial)
        target.rename(output)
        return trial['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--visits',type=Path,help='also compare all object hashes to a measured visits build')
    args=cli.parse_args()
    print(generate(args.output,args.visits))
