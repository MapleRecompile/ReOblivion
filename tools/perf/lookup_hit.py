"""Add a private second dispatcher with a guarded five-block lookup hit."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, sha, snapshot
from tools.perf.paired_walk import rename
from tools.perf.zone_state import prepare


def pair(source,dest,caller=False):
    manifest=snapshot(source)
    require(manifest['files']['regions.cpp']=='1c3103e40681bef1b45035019e666c5ddbe135692898b5f3217134e39a10d774'
            and manifest['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d'
            and manifest['files']['walk_prefix.inc']=='8e68a36a8ad0c6eb420eb4aff556aac70ac14053c30886c70822975c12bf81be',
            'expected the verified 723-zone walk translation')
    # Reuse the paired driver, replacing its experimental unit in full so
    # that both dispatchers have exactly the original aliasing annotations.
    prepare(source,dest,False)
    module='prefix.cpp'
    helper=Path(__file__).with_name('lookup_hit.inc')
    regions=rename((source/'regions.cpp').read_text())
    head='        hot_006dff70(c);\n'
    start='#include "walk_prefix.inc"\n'
    require(regions.count(start)==regions.count(head)==1,'unexpected entry layout')
    trial=regions.replace(start,start+helper.read_text())
    if caller:
        extra=helper.with_name('lookup_caller.inc')
        marker='        prev=0x6d8117u;\n        if (!left || reob_fault) return true;\n'
        require(trial.count(marker)==1,'unexpected caller')
        counters=('static uint32_t caller_counts[4];\n'
                  'extern "C" uint32_t caller_count(uint32_t i) { return i<4 ? caller_counts[i] : 0; }\n')
        trial=trial.replace(start,start+counters).replace(marker,marker+extra.read_text())
    else:
        trial=trial.replace(head,head+'        if (c->eip==0x6dff83u && lookup_hit(c,left,prev)) return true;\n')
    (dest/module).write_text(trial)
    data=json.loads((dest/'manifest.json').read_text())
    if caller:
        data['exports'].append('caller_count')
        data['generator']['tools/perf/lookup_caller.inc']=sha(extra)
    data['files'][module]=sha(dest/module)
    for path in (Path(__file__),helper):
        data['generator']['tools/perf/'+path.name]=sha(path)
    (dest/'manifest.json').write_text(json.dumps(data,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('output',type=Path)
    cli.add_argument('--cache',type=Path)
    cli.add_argument('--caller',action='store_true')
    args=cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()),'provide a fresh output directory')
    with TemporaryDirectory() as work:
        dest=Path(work)/'source'
        pair(args.source,dest,args.caller)
        print(build(dest,args.output,1,args.cache)['wasm']['sha256'])
