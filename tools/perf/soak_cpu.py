"""Sample only the middle of two 30-second outdoor windows, after Continue."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf.chrome_cpu import capture, profile_summary
from tools.perf.hd_exterior import SIZES


def instrument(routes):
    name='/tests/host/exterior_soak.mjs'
    mime,read=routes[name]
    code=read().decode()
    changes=[
        ('let measure,swapped=false', 'let cpu;\n  let measure,swapped=false'),
        ('    frame++;', '''    frame++;
    const elapsed=at-times[0];
    if (!cpu && elapsed>=10000) {
      cpu={first:frame,begin:at-start,draws:0,waitMs:-waitMs,yieldMs:-parked};
      console.profile('walk-steady');
    } else if (cpu && !cpu.last) {
      cpu.draws+=programs;
      if (elapsed>=25000) {
        console.profileEnd('walk-steady');
        cpu.last=frame;
        cpu.end=at-start;
        cpu.waitMs+=waitMs;
        cpu.yieldMs+=parked;
      }
    }'''),
        ('yieldMs:parked});','yieldMs:parked,cpu}); cpu=undefined;')]
    for old,new in changes:
        require(code.count(old)==1,'missing CPU probe marker '+old)
        code=code.replace(old,new)
    routes[name]=(mime,lambda:code.encode())
    return routes


def summarize(result,profiles,interval):
    data=result['reload']
    samples=data['soak']
    require(len(profiles)==2 and len(samples)==3,'expected two outdoor profiles')
    windows=[]
    for prev,row,profile in zip(samples,samples[1:],profiles):
        timing=row['cpu']
        dt=timing['end']-timing['begin']
        count=timing['last']-timing['first']
        require(profile['interval']==interval and prev['frame']<timing['first']<timing['last']<=row['frame']
                and prev['elapsedMs']+10000<=timing['begin']<prev['elapsedMs']+25000
                and prev['elapsedMs']+25000<=timing['end']<=row['elapsedMs']
                and (timing['last']<row['frame'] or timing['end']==row['elapsedMs'])
                and timing['draws']>=count and min(timing['waitMs'],timing['yieldMs'])>=0
                and timing['waitMs']+timing['yieldMs']<=dt,
                'invalid outdoor profile window')
        windows.append(dict(timing,meanMs=dt/count,jsLocations=profile.get('jsLocations',[]),
                            **profile_summary(profile,dt*1000)))
    return dict(wasm=data['wasmSha256'],browser=data['browser'],resolution=data.get('resolution','640x480'),windows=windows,
                movement=data['movement'],musicUnderruns=data['music']['underruns'])


def run(image,chrome,key,build,interval,resolution=None):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        result,profiles=capture(chrome,interval,lambda launcher:
            exterior.check(image,launcher,key,soak=60,dispatch=build,poll_soak=True,resolution=resolution))
    return summarize(result,profiles,interval)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--resolution',choices=SIZES)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--interval',type=int,choices=(100,173,500),default=173)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.interval,args.resolution)
    with args.output.open('x') as output:
        output.write(json.dumps(report,indent=2)+'\n')
    for window in report['windows']:
        print(window['meanMs'],window['hits'])
