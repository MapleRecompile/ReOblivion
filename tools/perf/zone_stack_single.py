"""Generate a private single-entry stack trial, preserving the paired A bodies."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine
from tools.perf.zone_stack import rewrite as pair


def merge(driver,paired,header,prefix):
    entry='extern "C" {'
    begin='static __attribute__((always_inline)) bool trial_region('
    require(driver.count(entry)==paired.count(entry)==driver.count(begin)==1 and
            'run_prefix' not in driver,'unexpected store driver')
    before,body=driver.split(entry)
    both,comparison=paired.split(entry)
    require(both.startswith(before) and both.count('bool stack_region(')==1,'missing stack router')
    trial=both[len(before):]
    start=body.index('uint32_t run(uint32_t budget) {')
    end=body.index('\n}\n}',start)+3
    original=body[start:end]
    require(original.count('trial_region(')==1,'unexpected original kernel')
    kernel=original.replace('trial_region(','stack_region(')
    require(comparison==body[:end]+kernel.replace('uint32_t run(','uint32_t run_prefix(')+body[end:],
            'paired execution differs beyond routing')
    require(header and body.count(header)==1 and prefix.startswith(header),'unexpected helper header')
    # Only ordinary zones are eligible. Never emit duplicate hot functions
    # for the existing dot and pair-store zones or rename their call sites.
    pcs={h[:8] for h in body.split(HEADER)[1:]}
    added={h[:8] for h in prefix.split(HEADER)[1:]}
    require(added and not pcs.intersection(added) and
            trial.count('return stack_zone_')==prefix.count('bool stack_zone_')>0,
            'overlapping stack zones')
    return before[:before.index(begin)]+trial+entry+body[:start]+kernel+body[end:]+'\n'+prefix[len(header):]


def rewrite(source,mode):
    manifest=json.loads((source/'manifest.json').read_bytes())
    driver=source/'driver.cpp'
    original=driver.read_text()
    header=(source/'regions.cpp').read_text().split(HEADER,1)[0]
    counts=pair(source,mode)
    prefix=source/'prefix.cpp'
    code=merge(original,driver.read_text(),header,prefix.read_text())
    driver.write_text(code)
    prefix.unlink()
    manifest['files']['driver.cpp']=sha(driver)
    for tool in ('zone_stack.py','zone_stack_single.py'):
        manifest['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')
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
    with TemporaryDirectory(dir=output.parent,prefix='.single-stack-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        counts=rewrite(src,mode)
        result=build(src,target,1,cache)
        verify_visits(original,result)
        target.rename(output)
        return dict(counts,wasm=result['wasm']['sha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--mode',choices=('both','push','pop'),default='both')
    args=cli.parse_args()
    print(json.dumps(generate(args.output,args.mode)))
