"""Keep every Present interval from a standalone 1080p lock-cache trial."""
import argparse
import json
from math import ceil
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import ini_soak, lock_soak, quick_soak
from tools.perf.scalar_soak import SOAK

LIMIT=2_500_000
WARMUP=32
FIELDS=('elapsedUs','draws','waitUs','parkedUs')


def instrument(routes):
    mime,read=routes[SOAK]
    code=read().decode()
    # Match framePages' elapsed rounding so strict thresholds survive.
    # Accumulate pauses before rounding to avoid drift across a whole window.
    for old,new in [
        ('  const locks=[];', '''  const locks=[];
  let frameRows=[],priorWait=0,priorPark=0;'''),
        ('    pages?.record(frame,at-previous,waitMs,parked);', '''    pages?.record(frame,at-previous,waitMs,parked);
    const waitUs=Math.round(waitMs*1000),parkedUs=Math.round(parked*1000);
    const ms=at-previous,us=Math.floor(ms*1000);
    frameRows.push([us+Number(ms>us/1000),programs,waitUs-priorWait,parkedUs-priorPark]);
    priorWait=waitUs;
    priorPark=parkedUs;'''),
        ('yieldMs:parked,locks:', 'yieldMs:parked,frameRows,locks:'),
        ('io=waits=waitMs=parked=0;', '''io=waits=waitMs=parked=0;
          frameRows=[];
          priorWait=priorPark=0;''')]:
        require(code.count(old)==1,'unexpected frame probe site '+old)
        code=code.replace(old,new)
    routes[SOAK]=(mime,lambda:code.encode())


def metrics(rows):
    # Same nearest-rank percentiles and slowest ceil(n/100) intervals as
    # metrics.mjs. Re-rank pooled frames instead of averaging window rates.
    times=sorted(r[0] for r in rows)
    n=len(times)
    total=sum(times)
    slow=times[-ceil(n/100):]
    return dict(intervals=n,ms=total/1000,meanMs=total/(n*1000),fps=n*1e6/total,
                p95Ms=times[ceil(.95*n)-1]/1000,p99Ms=times[ceil(.99*n)-1]/1000,
                longestMs=times[-1]/1000,low1Fps=1e6*len(slow)/sum(slow),
                overMs={str(t):sum(us>round(t*1000) for us in times) for t in (16.67,25,33.3,50,100)},
                draws=sum(r[1] for r in rows),waitMs=sum(r[2] for r in rows)/1000,
                yieldMs=sum(r[3] for r in rows)/1000)


def check_timing(stats,timing,pauses):
    n=stats['intervals']
    require(n==timing['intervals'] and stats['overMs']==timing['overMs'] and
            -.000001<=stats['ms']-timing['ms']<=n*.001+.000001 and
            abs(1000/stats['fps']-1000/timing['fps'])<=.001001 and
            abs(stats['longestMs']-timing['longestMs'])<=.001001 and
            all(abs(stats[k]-pauses[k])<=.000501 for k in ('waitMs','yieldMs')),
            'inconsistent frame totals')
    if 'low1Fps' in timing:
        require(all(abs(stats[k]-timing[k])<=.001001 for k in ('p95Ms','p99Ms')) and
                abs(1000/stats['low1Fps']-1000/timing['low1Fps'])<=.001001,
                'inconsistent frame percentiles')


def verify(data,preset=None):
    samples=data['reload']['soak']
    seconds=data.get('soakSeconds',60)
    selected=data.get('preset','control')
    require(type(seconds) is int and seconds in (60,120) and len(samples)==seconds//30+1
            and samples[0]['frame']==0 and data['reload']['resolution']=='1920x1080'
            and all(data[k]=='on' for k in ('scanModes','stateModes','inlineModes','lockModes','mergeModes'))
            and data['asyncMusicStart'] is True and (preset is None or preset==selected),
            'unexpected standalone configuration')
    lock_soak.check_preset(data['ini'],selected)
    windows=[]
    all_rows,steady=[],[]
    for prev,cur in zip(samples,samples[1:]):
        rows=cur['frameRows']
        require(len(rows)==cur['frame']-prev['frame']>WARMUP and 'paired' not in cur and
                all(len(r)==4 and all(type(x) is int and x>=0 for x in r)
                    and r[0]>0 and r[1]>0 and r[2]+r[3]<=r[0]+2 for r in rows),'invalid frame rows')
        demand={row[0]:row[1:4] for row in cur['demand']['rows']}
        for frame,(us,_,wait,park) in enumerate(rows,prev['frame']+1):
            expected=demand.pop(frame,None)
            if expected:
                require(all(abs(a-b)<=1 for a,b in zip((us,wait,park),expected)),
                        'inconsistent frame demand')
            else:
                require(us<=50000 and not wait,'missing frame demand')
        stats=metrics(rows)
        require(not demand and stats['draws']==cur['programTotals']['draws']-prev['programTotals']['draws'],
                'unmatched frame or draw count')
        check_timing(stats,cur['timing'],cur)
        windows.append(dict(all=stats,steady=metrics(rows[WARMUP:])))
        all_rows.extend(rows)
        steady.extend(rows[WARMUP:])
    combined=metrics(all_rows)
    check_timing(combined,data['summary'],data['summary'])
    require(abs(combined['meanMs']-data['summary']['meanMs'])<=.001001,'inconsistent overall mean')
    return dict(fields=FIELDS,warmupPerWindow=WARMUP,windows=windows,all=combined,steady=metrics(steady))


def run(image,chrome,key,build,digest,*,seconds=60,preset='control'):
    require(type(seconds) is int and seconds in (60,120),'expected 60 or 120 seconds')
    require(preset in ini_soak.PRESETS,'unknown graphics preset')
    install=lock_soak.install
    browser=quick_soak.exterior.check_browser
    received=[]

    def setup(routes,host,**kw):
        install(routes,host,**kw)
        instrument(routes)

    def capture(*args,**kw):
        raw,sizes=browser(*args,**kw)
        size=len(raw.encode('utf8'))
        require(0<size<=kw['max_result_bytes']==LIMIT,'unexpected browser result size')
        received.append(size)
        return raw,sizes

    with patch.object(lock_soak,'install',setup),patch.object(quick_soak.exterior,'check_browser',capture):
        options=dict(timing=True,async_music=True,seconds=seconds)
        if preset!='control':
            options['preset']=preset
        data=lock_soak.run(image,chrome,key,build,digest,**options)
    require(len(received)==1,'expected a single browser measurement')
    data['soakSeconds']=seconds
    data.setdefault('preset',preset)
    data['browserResultBytes']=received[0]
    data['summary']['frames']=verify(data,preset)
    return data


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--seconds',type=int,choices=(60,120),default=60)
    cli.add_argument('--preset',choices=ini_soak.PRESETS,default='control')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             seconds=args.seconds,preset=args.preset)
    with args.output.open('x') as stream:
        stream.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['frames'],data['browserResultBytes'])


if __name__=='__main__':
    main()
