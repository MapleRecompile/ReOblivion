"""Build one experimental --dispatch module with dot and adjacent x87 stores."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, region_router, sha
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store import pair
from tools.trial_routes import compare_objects


def merge(driver,paired,router,header,prefix):
    """Select the already-validated A router without exporting the A/B wrapper."""
    entry='extern "C" {'
    require(driver.count(entry)==paired.count(entry)==driver.count(router)==1 and
            'run_prefix' not in driver,'unexpected dot driver')
    before,body=driver.split(entry)
    after,comparison=paired.split(entry)
    require(after.startswith(before) and before.count('bool dot_region(')==1,'missing dot route')
    trial=after[len(before):]
    require(trial.count('bool trial_region(')==1 and trial.count('return pair_zone_')==10 and
            trial.count('return prefix_zone_')==2,'unexpected store or dot zones')
    start='uint32_t run(uint32_t budget) {'
    call='dot_region(&cpu,target,budget,previous)'
    require(body.count(start)==body.count(call)==1,'unexpected run body')
    pos=body.index(start)
    end=body.index('\n}\n}',pos)+3
    kernel=body[pos:end].replace(call,'trial_region(&cpu,target,budget,previous)')
    require(comparison==body[:end]+kernel.replace('uint32_t run(','uint32_t run_prefix(')+body[end:],
            'paired execution differs beyond routing')
    # The dot driver already contains the generated helpers and macros.
    # Keep only the additional pair_binary and disjoint zone bodies.
    require(header and prefix.startswith(header) and body.count(header)==1 and
            prefix.count('result=pair_binary<')==43,'unexpected store helpers')
    original=before[:before.index(router)+len(router)]
    return original+trial+entry+body[:pos]+kernel+body[end:]+'\n'+prefix[len(header):]


def combine(source):
    # pair() only writes into this temporary visits snapshot. Reuse all of
    # its exact site, kernel and helper checks, then restore the original
    # manifest's sources and exports, with just the driver digest changed.
    manifest=json.loads((source/'manifest.json').read_bytes())
    pcs=tuple(int(x,16) for x in manifest['sceneRegions'])
    router=region_router(pcs,indexed=True,front=True,wide=True)
    driver=source/'driver.cpp'
    raw=driver.read_text()
    header=(source/'regions.cpp').read_text().split(HEADER,1)[0]
    pair(source)
    prefix=source/'prefix.cpp'
    code=merge(raw,driver.read_text(),router,header,prefix.read_text())
    driver.write_text(code)
    prefix.unlink()
    manifest['files']['driver.cpp']=sha(driver)
    for tool in ('zone_pair_store.py','zone_pair_store_single.py'):
        manifest['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')


def generate(output,dot):
    post=ROOT/'build/post'
    cache=ROOT/'build/obj-cache'
    protected=(ROOT/'generated',post,cache,dot)
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in protected),
            'provide a fresh output outside existing builds')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    reference=json.loads((REPORT/'walk-zone-dot.json').read_bytes())
    require(reference['base']==pins['visits'],'unexpected visits selection')
    baseline=measured(post,pins['baseline'])
    original=measured(dot,pins['dot-single'])
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.stores-') as tmp:
        source,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',source,'visits')
        specialize_visits(source,reference)
        combine(source)
        trial=build(source,target,1,cache)
        compare_objects(baseline,trial)
        verify_visits(original,trial)
        target.rename(output)
        return trial['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--dot',type=Path,default=ROOT/'build/fps-dot-single/candidate')
    args=cli.parse_args()
    print(generate(args.output,args.dot))
