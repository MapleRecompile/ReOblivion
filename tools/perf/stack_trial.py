"""Shared, private trial build on top of the measured stack dispatcher."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine
from tools.perf.zone_stack_single import rewrite as stack


def build_trial(output,paired,rewrite,*,tail_source=None,simd_source=None,late_prefix=False,driver_opt=None):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    cache=ROOT/'build/obj-cache'
    base=ROOT/'build/fps-stack-single/candidate'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    original=measured(base,pins['stack-single'])
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.stack-trial-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        counts=stack(src,'both')
        require(counts['entries']==1642 and counts['zones']==778,'changed stack selection')
        rewrite(src,paired)
        result=build(src,target,1,cache,tail_source=tail_source,simd_source=simd_source,late_prefix=late_prefix,driver_opt=driver_opt)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+int(paired)==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return result['wasm']
