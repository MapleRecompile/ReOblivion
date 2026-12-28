"""Sample timestamp-query render pass durations without blocking any Present."""
import argparse
import json
import math
import os
from pathlib import Path
from statistics import median
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import ROOT, require
from tools.perf.hd_exterior import SIZES


def instrument(routes,*,fixed_batch=False):
    script='/tools/perf/gpu_passes.mjs'
    routes[script]=('text/javascript',(ROOT/script[1:]).read_bytes)

    def edit(name,replacements,helper=None):
        mime,read=routes[name]
        code=read().decode()
        for old,new in replacements:
            require(code.count(old)==1,'unexpected GPU marker '+old)
            code=code.replace(old,new)
        if helper:
            code=f"import {{{helper}}} from '{script}';\n"+code
        routes[name]=(mime,lambda:code.encode())

    if fixed_batch:
        edit('/tests/host/exterior_worker.mjs',[('display(device,canvas,{batch:true})',
                                                  'display(device,canvas,{batch:true,fixedBatch:true})')])
    edit('/web/gpu/probe.mjs',[('const requiredFeatures=[];',"""const requiredFeatures=[];
  if (adapter.features.has('timestamp-query')) requiredFeatures.push('timestamp-query');""")])
    for name,enc in (('fixed','encoder'),('display','encoder'),('programmable','enc')):
        changes=[(enc+'.beginRenderPass(',f'timedPass({enc},')]
        if name=='display':
            changes.append(('timedPass(encoder,desc).end()', 'timedPass(encoder,desc,true).end()'))
        edit('/web/gpu/'+name+'.mjs',changes,'timedPass')
    edit('/tests/host/exterior_soak.mjs',[
        ('const samples=[];', 'const samples=[],gpuPasses=samplePasses(device);'),
        ('    frame++;','    frame++;\n    gpuPasses.present(frame,at-previous);'),
        ('    return samples;', '    samples.at(-1).passes=await gpuPasses.finish();\n    return samples;'),
        ('    pages?.close();','    gpuPasses.close();\n    pages?.close();')],'samplePasses')
    return routes


def metrics(stats,frames):
    stride=stats['stride']
    rows=stats['rows']
    require(isinstance(stats['supported'],bool) and stride==7 and frames>0 and
            all(type(stats[k]) is int and stats[k]>=0 for k in ('busy','invalid','overflow')),
            'bad timestamp probe')
    total=len(rows)+stats['busy']+stats['invalid']+stats['overflow']
    if not stats['supported']:
        require(total==0,'timestamps without device support')
        return None
    require(total==math.ceil(frames/stride),'missing GPU samples')
    last=0
    for i,us,n,zeros,work,span,peak,covered,clears in rows:
        require(last<i<=frames and (i-1)%stride==0 and us>0 and
                0<=zeros<=n<=1024 and n>0 and span>0 and 0<peak<=covered<=min(work,span) and clears>=0 and
                work<=(n-zeros)*peak,'invalid GPU sample')
        last=i
    if not rows:
        return None

    def distribution(seq):
        s=sorted(seq)
        return dict(median=median(s),p95=s[math.ceil(.95*len(s))-1],
                    p99=s[math.ceil(.99*len(s))-1],maximum=s[-1])
    return dict(valid=len(rows),passes=sum(r[2] for r in rows),zeroPasses=sum(r[3] for r in rows),
                passesPerFrame=distribution(r[2] for r in rows),
                presentMs=distribution(r[1]/1e3 for r in rows),
                sumPassMs=distribution(r[4]/1e6 for r in rows),
                coveredMs=distribution(r[7]/1e6 for r in rows),
                gapsMs=distribution((r[5]-r[7])/1e6 for r in rows),
                excludedClears=sum(r[8] for r in rows),
                spanMs=distribution(r[5]/1e6 for r in rows),
                peakPassMs=distribution(r[6]/1e6 for r in rows))


def run(image,chrome,key,build,resolution,*,fixed_batch=False):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw),fixed_batch=fixed_batch)):
        run=exterior.check(image,chrome,key,soak=30,dispatch=build,poll_soak=True,resolution=resolution)
    data=run['reload']
    row=data['soak'][-1]
    stats=row['passes']
    return dict(fixedBatch=fixed_batch,wasm=data['wasmSha256'],browser=data['browser'],resolution=data['resolution'],
                movement=data['movement'],musicUnderruns=[run[k]['music']['underruns'] for k in ('exit','reload')],
                frames=row['frame'],timing=row['timing'],probe=stats,summary=metrics(stats,row['frame']))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--fixed-batch',action='store_true',help='batch consecutive fixed-function draws')
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--resolution',choices=SIZES,default='1920x1080')
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution,fixed_batch=args.fixed_batch)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(result['summary'],{k:v for k,v in result['probe'].items() if k!='rows'})
