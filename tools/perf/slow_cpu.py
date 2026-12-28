"""Compare anchored Worker samples for adjacent slow and ordinary outdoor frames."""
import argparse
from bisect import bisect_left
from collections import Counter
from itertools import groupby
import json
import math
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf import spike_cpu
from tools.perf.chrome_cpu import capture
from tools.perf.hd_exterior import SIZES
from tools.perf.long_frames import LIMIT, windows


def instrument(routes):
    # Keep the existing walk-spike timeline format and unique JS clock anchors.
    name='/tests/host/exterior_soak.mjs'
    mime,read=spike_cpu.instrument(routes)[name]
    code=read().decode()
    for old,new in [
        ('let spike;', 'let spike,lastWait,lastPark;'),
        ('const status=present();','const submit=performance.now(); const status=present();'),
        ('if (!spike && at-start>=91000)', '''if (spike && !spike.last)
      spike.rows.push([frame,Math.round((at-start)*1000),programs,Math.round((at-submit)*1000),
        Math.round((waitMs-lastWait)*1000),Math.round((parked-lastPark)*1000)]);
    lastWait=waitMs;
    lastPark=parked;
    if (!spike && at-times[0]>=10000)'''),
        ('spike={first:frame','spike={rows:[],first:frame'),
        ('at-start>=117000','at-times[0]>=25000'),
        ('yieldMs:parked,spike});','yieldMs:parked,spike}); spike=undefined;')]:
        require(code.count(old)==1,'missing slow frame marker '+old)
        code=code.replace(old,new)
    routes[name]=(mime,lambda:code.encode())
    return routes


def slices(prev,row,profile,demand):
    """Use only samples inside the frame for every feasible clock offset."""
    spike=row['spike']
    first,last=spike['first'],spike['last']
    begin,end=spike['begin'],spike['end']
    frames=spike['rows']
    require(prev['frame']+32<=first<last-1 and last<row['frame'] and
            prev['elapsedMs']+10000<=begin<=spike['armed']<=spike['leading'][0]<
            spike['leading'][1]<prev['elapsedMs']+25000<=end<=spike['trailing'][0]<
            spike['trailing'][1]<=spike['closed']<=row['elapsedMs'] and
            len(frames)==last-first,'invalid 10–25 second window')
    labels,ticks=profile['labels'],profile['ticks']
    previous=-1
    for at,index in ticks:
        require(type(at) is int and previous<=at<=profile['elapsedUs'] and at>=0 and
                type(index) is int and 0<=index<len(labels),'invalid or regressing CPU tick')
        previous=at
    low,high=spike_cpu.alignment(spike,profile)
    require(low<=spike['armed']+1 and high>=begin-1 and
            low+profile['elapsedUs']/1000<=spike['closed']+1 and
            high+profile['elapsedUs']/1000>=spike['trailing'][1]-1,'profile outside clock brackets')
    result=[]
    start=round(begin*1000)
    for n,(frame,stop,draws,submit,wait,park) in enumerate(frames,first+1):
        elapsed=stop-start
        require(frame==n and all(type(v) is int and v>=0 for v in (stop,draws,submit,wait,park))
                and draws>0 and elapsed>0 and submit+wait+park<=elapsed+2 and
                (frame==last or stop<(prev['elapsedMs']+25000)*1000+1),'invalid Present sequence')
        page=demand.get(frame)
        if page:
            require(abs(page[0]-elapsed)<=2 and page[1:3]==[wait,park],'inconsistent demand timing')
            elapsed=page[0]  # same ceiling and strict threshold as long_frames
        else:
            require(not wait and elapsed<=LIMIT,'missing frame demand')
        if frame==first+1:
            # Starting the profiler and spinning the first anchor cost part
            # of this one interval. The trailing anchor starts after last.
            require(stop>=spike['leading'][1]*1000-1,'anchor crosses Present')
        else:
            lo=math.ceil(start-low*1000+1000)
            hi=math.floor(stop-high*1000-1000)
            require(0<=lo<hi<=profile['elapsedUs'],'unresolved frame interior')
            a=bisect_left(ticks,[lo])
            b=bisect_left(ticks,[hi])
            points=[lo]+[t for t,_ in ticks[a:b]]+[hi]
            result.append(dict(frame=frame,elapsed=elapsed,wait=wait,park=park,draws=draws,submit=submit,
                               slow=elapsed-wait-park>LIMIT,pages=sum(page[3:]) if page else 0,
                               interior=hi-lo,maxGap=max(y-x for x,y in zip(points,points[1:])),
                               hits=Counter(tuple(labels[i]) for _,i in ticks[a:b])))
        start=stop
    require(abs(start-end*1000)<=1,'missing last Present')
    return result,[low,high]


def match(rows):
    """Match each slow run to an unused equal-length block immediately before or after."""
    slow,control,offsets=[],[],[]
    used=set()
    start=0
    for retained,group in groupby(rows,key=lambda r:r['slow']):
        left=start
        run=list(group)
        n=len(run)
        start+=n
        if not retained:
            continue
        draws=sum(r['draws'] for r in run)
        choices=[]
        for i in (left-n,start):
            if i<0 or i+n>len(rows):
                continue
            ref=rows[i:i+n]
            delta=abs(draws-sum(r['draws'] for r in ref))
            if delta<=draws*.05 and all(r['elapsed']<=LIMIT and r['frame'] not in used for r in ref):
                choices.append((delta,i))
        if choices:
            _,i=min(choices)
            ref=rows[i:i+n]
            used.update(r['frame'] for r in ref)
            offsets.append([run[0]['frame'],ref[0]['frame'],n])
            slow.extend(run)
            control.extend(ref)
    return slow,control,offsets


def metrics(rows):
    hits=Counter()
    for row in rows:
        hits.update(row['hits'])
    kinds=Counter()
    for (kind,_),count in hits.items():
        kinds[kind]+=count
    totals={field:sum(r[field] for r in rows) for field in ('elapsed','wait','park','submit','pages','draws','interior')}
    return dict(frames=len(rows),**totals,maxGap=max((r['maxGap'] for r in rows),default=0),
                emptyFrames=sum(not r['hits'] for r in rows),samples=hits.total(),hits=dict(kinds),
                top=[[kind,name,count] for (kind,name),count in hits.most_common(10)])


def sensitivity(slow,control):
    # A missing tick can reflect profiling overhead or scheduling. Exclude
    # both partners together for this secondary comparison only.
    def dense(r):
        return r['hits'] and r['maxGap']<2000 and r['wait']+r['park']<=1000 and not r['pages']
    kept=[(a,b) for a,b in zip(slow,control,strict=True) if dense(a) and dense(b)]
    def gaps(rows):
        return [{k:r[k] for k in ('frame','elapsed','maxGap','wait','park','submit','pages')}
                for r in rows if r['maxGap']>=5000]
    return dict(slowGaps=gaps(slow),controlGaps=gaps(control),
                kept=[[a['frame'],b['frame']] for a,b in kept],
                matchedSlow=metrics([a for a,_ in kept]),control=metrics([b for _,b in kept]))


def summarize(result,profiles,interval):
    data=result['reload']
    samples=data['soak']
    require(len(samples)==3 and len(profiles)==2,'expected both windows')
    output=[]
    for index,_,_,demand,_,_images,_boundary in windows(samples):
        profile=profiles[index-1]
        require(profile['interval']==interval,'wrong sampling rate')
        rows,bounds=slices(samples[index-1],samples[index],profile,demand)
        slow,ref,pairs=match(rows)
        count=sum(r['slow'] for r in rows)
        output.append(dict(first=rows[0]['frame'],last=rows[-1]['frame'],originBoundsMs=bounds,
                           anchorFrame=rows[0]['frame']-1,intervals=len(rows),slow=count,unmatched=count-len(slow),
                           pairs=pairs,matchedSlow=metrics(slow),control=metrics(ref),
                           sensitivity=sensitivity(slow,ref)))
    return dict(wasm=data['wasmSha256'],browser=data['browser'],resolution=data.get('resolution','640x480'),
                intervalUs=interval,windows=output,musicUnderruns=data['music']['underruns'])


def run(image,chrome,key,build,interval,resolution):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        result,profiles=capture(chrome,interval,lambda launcher:
            exterior.check(image,launcher,key,soak=60,dispatch=build,poll_soak=True,
                           resolution=resolution,frame_io=True))
    return summarize(result,profiles,interval)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--resolution',choices=SIZES,default='1920x1080')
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
        print(window['first'],window['last'],window['slow'],window['unmatched'])
