"""Extend an existing wide dispatcher by source frequency, including single-block leaves."""
import argparse
from collections import Counter
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.walk_blocks import capture, normalize


def select(hot,rows,minimum):
    require(type(minimum) is int and minimum>=1 and hot,'invalid visit threshold or empty baseline')
    train,held=Counter(),Counter()
    lo,hi=min(hot)>>12,max(hot)>>12
    for pc,_,a,b in rows:
        require(all(type(v) is int and v>=0 for v in (pc,a,b)),'invalid block sample')
        if pc not in hot:
            train[pc]+=a
            held[pc]+=b
    added={pc for pc,n in train.items() if n>=minimum and lo<=pc>>12<=hi}
    return dict(minimum=minimum,coldSamples=[sum(train.values()),sum(held.values())],
                covered=[sum(freq[pc] for pc in added) for freq in (train,held)],
                blocks=len(hot|added),zones=len({pc>>9 for pc in hot|added}),
                added=[hex(pc) for pc in sorted(added)])


def analyze(source,build,data,minimum):
    m=snapshot(source)
    obj=json.loads((build/'objects.json').read_bytes())
    require(m.get('regionIndex')=='u16-driver' and not m.get('regionOwners') and
            obj['profile']==m['profile'] and obj['wasm']['sha256']==data['wasm']==sha(build/'oblivion.wasm'),
            'expected a verified wide build')
    sample=normalize(data['sample'])
    count=sample['samples']
    rows=sample['targets']
    require(sample['intervals']==len(sample['frames'])==43 and sample['period']==128 and
            sum(row['samples'] for row in sample['frames'])==count and count>0 and
            sum(a for _,_,a,b in rows)==count//2 and sum(b for _,_,a,b in rows)==count-count//2,
            'incomplete visit distribution')
    hot={int(pc,16) for pc in m['sceneRegions']}
    files=m['files']
    return dict(strategy='block-visits',wasm=data['wasm'],driver=files['driver.cpp'],
                regions=files['regions.cpp'],sourceMap=files['source-map.json'],samples=count,
                period=sample['period'],intervals=sample['intervals'],draws=sample['draws'],
                selection=select(hot,rows,minimum))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source',type=Path)
    cli.add_argument('build',type=Path)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--minimum',type=int,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    report=analyze(args.source,args.build,capture(args.from_wasm,steady=args.build),args.minimum)
    args.output.write_text(json.dumps(report,indent=2)+'\n')
