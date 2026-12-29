"""Screen second-tier dispatch candidates without extending the primary router."""
from collections import Counter
import json
from pathlib import Path

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.ordinary_blocks import analyze
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph


def screen(record,hot,rows,minimum):
    """Use the earlier window only for selection, then weight by later samples."""
    require(type(minimum) is int and minimum>=1,'bad training minimum')
    cold=analyze(record,hot,set(),rows.keys())['cold']
    held={pc:b for pc,a,b in record['counts'] if pc not in hot and a>=minimum}
    require(held and all(rows[pc]['entry']==f'fn_{pc:08x}' for pc in held),'missing cold body')
    groups=Counter(pc>>9 for pc in held)
    # region_source can follow an exact same-zone successor after the block.
    # Exclude calls: the target list can include the return continuation.
    # A static target alone does not prove that execution took that edge.
    linked=0
    for pc,count in held.items():
        if rows[pc]['exit'] not in ('branch','jump','fallthrough','switch'):
            continue
        targets=(int(t,16)+0x400000 for t in rows[pc]['targets'])
        if any(t in held and t>>9==pc>>9 for t in targets):
            linked+=count
    hits=sum(held.values())
    per_frame=hits*record['period']/record['windows'][1]['frames']
    return dict(minimum=minimum,blocks=len(held),groups=len(groups),maxGroup=max(groups.values()),
                coldHeld=cold['held'],held=hits,linkEligible=linked,
                estimatedBlocksPerFrame=round(per_frame,2),
                nsForTwoMs=round(2_000_000/per_frame,2) if hits else None)


def report():
    profile=json.loads((REPORT/'ordinary-blocks-d8300c31d256-512.json').read_bytes())
    source=ROOT/'generated/post'
    manifest=json.loads((source/'manifest.json').read_bytes())
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    digest=sha(source/'source-map.json')
    require(digest==profile['sourceMap']==manifest['files']['source-map.json']
            and profile['wasm']==pins['stack-single'],'different source map or engine')
    walks=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    hot=set(selection(tuple(int(k,16) for k in manifest['sceneRegions']),digest,walks))
    require(len(hot)==9042,'wrong primary router')
    record=profile['ordinary']
    rows=graph(source,{pc for pc,_,_ in record['counts']})
    return [screen(record,hot,rows,n) for n in (1,2,4,8,16,32)]


if __name__=='__main__':
    print(json.dumps(report(),indent=2))
