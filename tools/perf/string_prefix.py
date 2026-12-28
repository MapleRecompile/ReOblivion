"""Add equal-word prefix scans to two pinned string loops in a private build."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import region_source, sha, snapshot


def expand(source,output,count=False):
    m=snapshot(source)
    require(m.get('walkPrefix') and m.get('regionIndex') in ('u8-driver','u16-driver') and
            'stringPrefix' not in m and 'equal_prefix.inc' not in m['files'],'expected a walk-prefix snapshot')
    require(not output.exists() and not output.is_symlink() and not output.resolve().is_relative_to(source.resolve()),
            'provide a fresh output directory outside the source tree')
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    wanted=set(pcs)
    mapping={}
    with (source/'source-map.json').open() as stream:
        for line in stream:
            if line.startswith('"0x') and int(line[1:11],16)+0x400000 in wanted:
                mapping.update(json.loads('{'+line.strip().rstrip(',')+'}'))
    options=dict(indexed=True,front=True,walk_prefix=True,owners=m.get('regionOwners',()))
    require(region_source(source,mapping,pcs,**options)==(source/'regions.cpp').read_text(),
            'unrecognized base regions')
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as work:
        dest=Path(work)/'snapshot'
        shutil.copytree(source,dest)
        hook=Path(__file__).with_name('equal_prefix.inc')
        shutil.copyfile(hook,dest/hook.name)
        m['stringPrefix']='count' if count else 'batch'
        if count:
            m['exports'].append('prefix_counts')
        code=region_source(dest,mapping,pcs,string_prefix=m['stringPrefix'],**options)
        (dest/'regions.cpp').write_text(code)
        for name in ('regions.cpp',hook.name):
            m['files'][name]=sha(dest/name)
        for name in ('tools/perf/string_prefix.py','tools/perf/equal_prefix.inc','tools/build_client.py'):
            m['generator'][name]=sha(Path(__file__).resolve().parents[2]/name)
        (dest/'manifest.json').write_text(json.dumps(m,indent=2,sort_keys=True)+'\n')
        snapshot(dest)
        dest.rename(output)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--count',action='store_true',help='instrument a separate build for string_hist.mjs')
    args=cli.parse_args()
    expand(args.source,args.output,args.count)
