"""Produce one private --dispatch module from the bounded cross-zone A/B trial."""
import argparse
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_hop import rewrite as pair
from tools.perf.zone_pair_store_single import combine


def merge(driver,paired,header,prefix):
    """Keep the paired A route and ordinary run ABI, including run_watched."""
    entry='extern "C" {'
    begin='static __attribute__((always_inline)) bool trial_region('
    require(driver.count(entry)==paired.count(entry)==driver.count(begin)==1 and
            'run_prefix' not in driver and 'hop_hot_' not in driver,'unexpected store driver')
    before,body=driver.split(entry)
    both,comparison=paired.split(entry)
    require(both.startswith(before) and both.count('bool hop_region(')==1,'missing A router')
    trial=both[len(before):]
    start=body.index('uint32_t run(uint32_t budget) {')
    end=body.index('\n}\n}',start)+3
    original=body[start:end]
    require(original.count('trial_region(')==1,'unexpected B kernel')
    kernel=original.replace('trial_region(','hop_region(')
    require(comparison==body[:end]+kernel.replace('uint32_t run(','uint32_t run_prefix(')+body[end:],
            'paired kernel differs beyond routing')
    require(header and body.count(header)==1 and prefix.startswith(header),'missing shared helpers')
    # The original region() must remain as unreferenced source for the compiler
    # snapshot check. Remove trial_region() so B copies of the replaced zones
    # have no reachable use except as actual one-hop destinations. Never rename
    # destination calls into hop_zone_*: those could recurse through a cycle.
    helpers=prefix[len(header):]
    require('if (hop_zone_' not in helpers and
            trial.count('return hop_zone_')==helpers.count('bool hop_zone_')>0,'invalid hop zones')
    helpers=re.sub(r'\bhot_([0-9a-f]{8})\(',r'hop_hot_\1(',helpers)
    return before[:before.index(begin)]+trial+entry+body[:start]+kernel+body[end:]+'\n'+helpers


def rewrite(source):
    manifest=json.loads((source/'manifest.json').read_bytes())
    driver=source/'driver.cpp'
    original=driver.read_text()
    header=(source/'regions.cpp').read_text().split(HEADER,1)[0]
    pair(source)
    prefix=source/'prefix.cpp'
    code=merge(original,driver.read_text(),header,prefix.read_text())
    driver.write_text(code)
    prefix.unlink()
    manifest['files']['driver.cpp']=sha(driver)
    for tool in ('zone_hop_single.py','zone_hop.py','walk_cpu.py'):
        manifest['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')


def generate(output,base):
    cache=ROOT/'build/obj-cache'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve())
                for p in (ROOT/'generated',ROOT/'build/post',cache,base)),'provide a fresh trial directory')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(base,pins['pair-store-single'])
    reference=json.loads((REPORT/'walk-zone-dot.json').read_bytes())
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.single-hop-') as tmp:
        source,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',source,'visits')
        specialize_visits(source,reference)
        combine(source)
        rewrite(source)
        trial=build(source,target,1,cache)
        verify_visits(original,trial)
        target.rename(output)
        return trial['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--base',type=Path,default=ROOT/'build/fps-pair-store-single/candidate')
    args=cli.parse_args()
    print(generate(args.output,args.base))
