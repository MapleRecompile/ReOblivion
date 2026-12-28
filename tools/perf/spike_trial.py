"""Time matched-size driver batches inside a single dispatch-heavy frame."""
import argparse
import json
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import ROOT, require


def instrument(routes):
    script='/tools/perf/spike_trial.mjs'
    routes[script]=('text/javascript',(ROOT/script[1:]).read_bytes)
    name='/tests/host/exterior_soak.mjs'
    mime,read=routes[name]
    code=read().decode()
    marker='pair && pairedFrames('
    require(code.count(marker)==1,'unexpected paired driver')
    code="import {burstFrames} from '"+script+"';\n"+code.replace(marker,'pair && burstFrames(')
    routes[name]=(mime,lambda:code.encode())
    return routes


def compare(pattern,times):
    require(pattern in ('ABBABAAB','BAABABBA') and len(times)>=8,'incomplete burst groups')
    diffs=[]
    for i in range(0,len(times)-7,8):
        group=times[i:i+8]
        diffs.append(sum(t if k=='A' else -t for t,k in zip(group,pattern))/4000)
    result=dict(groups=len(diffs),medianDiffMs=median(diffs),meanDiffMs=mean(diffs),
                aFaster=sum(d<0 for d in diffs),bFaster=sum(d>0 for d in diffs))
    for name in 'AB':
        values=[t for i,t in enumerate(times[:8*len(diffs)]) if pattern[i%8]==name]
        result[name]=dict(n=len(values),meanMs=mean(values)/1000,medianMs=median(values)/1000)
    return result


def summarize(rows):
    exterior.check_pairs(rows)
    bursts=[]
    normal=[]
    pattern=rows[1]['paired']['pattern']
    for prev,row in zip(rows,rows[1:]):
        pair=row['paired']
        frames=pair['rows']
        require(pair['threshold']==80000 and pair['width']==512 and
                [i for i,r in enumerate(frames) if r[1]>80000]==[b['index'] for b in pair['bursts']],
                'missing burst record')
        for burst in pair['bursts']:
            i=burst['index']
            groups=burst['groups']
            us,entries,draws,wait,parked=frames[i]
            require(len(groups)==(entries-80001)//512 and all(type(t) is int and t>=0 for t in groups)
                    and sum(groups)<=us+len(groups)+1,'invalid batch duration or count')
            bursts.append(dict(frame=prev['frame']+1+i,us=us,entries=entries,draws=draws,
                               waitUs=wait,parkedUs=parked,groups=groups))
        # Do not assign a frame containing both kernels to either arm.
        for i in range(32,len(frames)-7,8):
            block=frames[i:i+8]
            if all(r[1]<=80000 for r in block):
                normal.extend(r[0] for r in block)
    require(bursts,'no frames passed the driver threshold')
    peak=max(bursts,key=lambda r:r['entries'])
    require(peak['us']>100000 and len(peak['groups'])>=64,'no sustained burst')
    return dict(pattern=pattern,threshold=80000,width=512,ordinary=compare(pattern,normal),
                peak=peak,burstCount=len(bursts),tail=compare(pattern,peak['groups']))


def run(image,chrome,key,build,reverse):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        data=exterior.check(image,chrome,key,soak=120,dispatch=build,poll_soak=True,frame_io=True,
                            paired_soak=True,reverse_pair=reverse)['reload']
    rows=data['soak']
    return dict(wasm=data['wasmSha256'],browser=data['browser'],movement=data['movement'],
                musicUnderruns=data['music']['underruns'],timing=exterior.soak_summary(rows),
                **summarize(rows))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--reverse',action='store_true')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.reverse)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(result['ordinary'],result['tail'])
