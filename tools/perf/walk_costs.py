"""Measure an isolated outdoor walk, keeping the original acceptance checks."""
import argparse
import json
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools import accept_exterior


def instrument(routes,stride=1):
    """Only change the test worker's in-memory responses for this run."""
    if stride not in (1,2,4,8,16,32):
        raise ValueError('unsupported sampling stride')
    name='/tests/host/save_scene.mjs'
    mime,load=routes[name]
    code=load().decode()
    for old,new in [
        ('const pending=new Set(),times=[];', 'let costs; const pending=new Set(),times=[];'),
        ('let deadline=200000000,stage;', f'''costs=walkCosts(route.driver,target,undefined,{stride});
    let deadline=200000000,stage;'''),
        ('player?.present(rt,trace.sceneSwaps);','''player?.present(rt,trace.sceneSwaps);
        costs.present(trace.sceneSwaps-player.quest.controlsAt-exterior.options.detour.record.exterior?.down,times.at(-1));'''),
        ('const reading=rt.serviceMusic?.();','const tick=performance.now(); const reading=rt.serviceMusic?.();'),
        ('else await scheduler.yield();','else await scheduler.yield(); costs.yielded(performance.now()-tick);'),
        ('if (full) await full;','if (full) {const tick=performance.now(); await full; costs.readback(performance.now()-tick);}'),
        ('if (exterior) exterior.wait(performance.now()-start);','if (exterior) {const ms=performance.now()-start; costs.wait(ms); exterior.wait(ms);}'),
        ('return exterior.finish({','return {walkCosts:costs.rows,...await exterior.finish({'),
        ('audio:action.audio});','audio:action.audio})};'),
        ('finally {sequence.close();','finally {costs?.stop();sequence.close();')]:
        if code.count(old)!=1:
            raise ValueError('unrecognized probe location: '+old)
        code=code.replace(old,new)
    data=("import {walkCosts} from '/tools/perf/walk_costs.mjs';\n"+code).encode()
    routes[name]=(mime,lambda:data)
    for filename in ('walk_costs.mjs','scene_costs.mjs'):
        routes['/tools/perf/'+filename]=(mime,Path(__file__).with_name(filename).read_bytes)
    return routes


def summarize(rows):
    # Frames 1 and 2 are warmup. Keep 21 consecutive probe/control pairs.
    if len(rows)!=44 or any(r['frame']!=i or ('guestUs' in r)!=(i>2 and i%2==1)
                            for i,r in enumerate(rows,1)):
        raise ValueError('unexpected probe sequence')
    stride=rows[2].get('stride',1)
    for r in rows:
        if 'guestUs' in r:
            count=r.get('sampled',r['calls'])
            if r.get('stride',1)!=stride or not r['calls']//stride<=count<=(r['calls']+stride-1)//stride:
                raise ValueError('invalid sampled call count')
        if r['wallUs']!=sum(r[k] for k in ('ioUs','yieldUs','readbackUs','runUs')):
            raise ValueError('mismatched walk interval')
        if 'guestUs' in r and (r['guestUs']+r['drawUs']+r['otherUs']!=r['runUs'] or
                               r['fixedUs']>r['drawUs'] or r['fixedCalls']>r['drawCalls'] or r['calls']<=0):
            raise ValueError('mismatched synchronous costs')
    probes,controls=rows[2::2],rows[3::2]
    def averages(group):
        return {k:round(mean(r[k] for r in group),2) for k in group[0] if k!='frame'}
    delta=[a['runUs']-b['runUs'] for a,b in zip(probes,controls)]
    return dict(pairs=len(delta),probe=averages(probes),control=averages(controls),
                meanProbeDeltaUs=round(mean(delta),2),medianProbeDeltaUs=median(delta))


def extract(result):
    rows=result['walkCosts']
    if [r['wallUs'] for r in rows]!=result['intervals']:
        raise ValueError('timing endpoints differ')
    return dict(wasm=result['wasmSha256'],timing=result['timing'],summary=summarize(rows),rows=rows)


def measure(image,chrome,key,restart=False,stride=1):
    serve=accept_exterior.server_routes
    with patch.object(accept_exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw),stride)):
        options=dict(restart=True) if restart else {}
        result=accept_exterior.check(image,chrome,key,**options)
    return {name:extract(data) for name,data in result.items()} if restart else extract(result)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--restart',action='store_true')
    parser.add_argument('--stride',type=int,choices=(1,2,4,8,16,32),default=1)
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    data=measure(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.restart,args.stride)
    args.output.write_text(json.dumps(data,indent=2)+'\n')
    print(json.dumps({k:v['summary'] for k,v in data.items()} if args.restart else data['summary']))
