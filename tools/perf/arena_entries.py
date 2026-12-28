"""Supply every bounded active hot entry to the independent Wasm probe."""
import json
from pathlib import Path

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.play_dispatch import selection
from tools.perf.spike_entries import inventory


def select():
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    digest=sha(source/'source-map.json')
    require(m['files']['source-map.json']==digest,'wrong source map')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in m['sceneRegions']),digest,reports)
    require(len(pcs)==9042 and len({pc>>9 for pc in pcs})==1439,'wrong hot entry inventory')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    return dict(baseline=pins['stack-single'],**inventory(source,(),pcs))


if __name__=='__main__':
    print(json.dumps(select()))
