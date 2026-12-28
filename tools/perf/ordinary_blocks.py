"""Retain the full ordinary outdoor PC histogram, with a later holdout."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT, ROOT, require
from tools.perf.spike_blocks import instrument
from tools.perf.walk_cpu import graph
from tools.perf.zone_spike import plan


def analyze(record,hot,added,known):
    windows=record['windows']
    rows=record['counts']
    require(record['period']==512 and record['threshold']==80000 and
            [(w['start'],w['end']) for w in windows]==[(5000,20000),(35000,50000)] and
            all(w['frames']>=64 and w['skipped']>=0 and 0<w['entries']<=80000*w['frames']
                and w['samples']>0 for w in windows),'bad ordinary windows')
    require(0<len(rows)<=32000 and all(len(row)==3 and all(type(x) is int and x>=0 for x in row)
            and row[1]+row[2]>0 for row in rows),'invalid ordinary counts')
    pcs=[pc for pc,_,_ in rows]
    require(pcs==sorted(set(pcs)) and set(pcs)<=known and
            [sum(row[i] for row in rows) for i in (1,2)]==[w['samples'] for w in windows],
            'unknown, duplicate or missing ordinary sample')
    cold=[r for r in rows if r[0] not in hot]
    def stats(subset):
        return dict(blocks=len(subset),zones=len({pc>>9 for pc,_,_ in subset}),
                    train=sum(a for _,a,_ in subset),held=sum(b for _,_,b in subset))
    return dict(distinct=len(rows),cold=stats(cold),spike=stats([r for r in cold if r[0] in added]),
                coverage=[dict(minimum=t,**stats([r for r in cold if r[1]>=t])) for t in (2,8,32,128,512)],
                topCold=sorted(cold,key=lambda r:(-r[1],r[0]))[:20])


def run(image,chrome,key,build):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw),ordinary=True)):
        data=exterior.check(image,chrome,key,soak=60,dispatch=build,poll_soak=True)['reload']
    rows=data['soak']
    record=rows[-1]['blocks']
    source=ROOT/'generated/post'
    spike=json.loads((REPORT/'spike-blocks-d9d2d7b2943e-128.json').read_bytes())
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    hot,added,_=plan(source,spike,pins['pair-store-single'],8)
    require(data['wasmSha256']==pins['stack-single'] and len(added)==559,'wrong dispatch build')
    known=graph(source,{pc for pc,_,_ in record['counts']})
    return dict(wasm=data['wasmSha256'],sourceMap=spike['sourceMap'],browser=data['browser'],
                movement=data['movement'],musicUnderruns=data['music']['underruns'],
                ordinary=record,summary=analyze(record,set(hot),set(added),known.keys()))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh report path required')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as f:
        f.write(json.dumps(result,separators=(',',':'))+'\n')
    print(result['ordinary']['windows'],result['summary'])
