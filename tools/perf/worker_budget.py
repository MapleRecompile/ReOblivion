"""Separate the serial Worker CPU budget from measured gaps between Presents."""
import argparse
import json
from math import ceil
from pathlib import Path
from statistics import mean,median

from tools.analyze.pe import require
from tools.perf.slow_cpu import match
from tools.perf.long_frames import LIMIT
from tools.perf.worker_soak import totals


BASE=['frame','elapsed','trace','cpu','wait','park','draws','pages']
ENGINE=['gc','wasm','jit','engineUnion']


def engine_budget(rows):
    """Engine spans are wall time and can overlap both waits and CPU."""
    for r in rows:
        components=[r[k] for k in ENGINE[:-1]]
        require(max(components)<=r['engineUnion']<=min(sum(components),r['trace']),
                'inconsistent engine union')
    result={}
    for name in ENGINE:
        values=sorted(r[name] for r in rows)
        result[name]=dict(frames=sum(t>0 for t in values),meanMs=mean(values)/1000,
                          p99Ms=values[ceil(.99*len(values))-1]/1000,maxMs=values[-1]/1000,
                          over1=sum(t>1000 for t in values),over8=sum(t>8000 for t in values))
    return result


def music_budget(windows):
    """Break down background tasks that cover delivery of a music packet."""
    rows=[]
    empty=0
    for window in windows:
        spans=window['yieldDetail']['spans']
        active=None
        for frame,kind,start,wall,cpu,inside in spans:
            if kind=='refill':
                if inside!='background':
                    continue
                require(active and active[0]==frame and active[1]<=start and
                        start+wall<=active[2],'refill outside background task')
                if not active[3]:
                    # More than one packet can arrive during the same task.
                    active[3]=True
                    rows.append([frame,active[2]-active[1],start-active[1],wall,active[2]-start-wall])
            else:
                if active and not active[3]:
                    empty+=1
                active=[frame,start,start+wall,False] if kind=='background' else None
        if active and not active[3]:
            empty+=1
    return dict(fields=['frame','wall','before','refill','after'],rows=rows,empty=empty,
                afterMs=sum(r[-1] for r in rows)/1000,worstAfterMs=max((r[-1] for r in rows),default=0)/1000)


def deadline(rows,sorted_cpu):
    """Classify the clocks independently. Their difference has no unique cause."""
    counts=dict(neitherOver=0,elapsedOnlyOver=0,cpuOnlyOver=0,bothOver=0)
    excess=run=longest=0
    previous=None
    for i,r in enumerate(rows):
        frame=r.get('frame',i)
        window=r.get('window')
        if previous!=(window,frame-1):
            run=0
        previous=(window,frame)
        elapsed_over=r['elapsed']*60>1_000_000
        # Keep the fractional microsecond in 1/60 s until the final division.
        delta=r['cpu']*60-1_000_000
        if delta>0:
            counts['bothOver' if elapsed_over else 'cpuOnlyOver']+=1
            excess+=delta
            run+=1
            longest=max(longest,run)
        else:
            counts['elapsedOnlyOver' if elapsed_over else 'neitherOver']+=1
            run=0
    n=len(rows)
    return dict(counts,cpuP99Ms=sorted_cpu[ceil(.99*n)-1]/1000,
                cpuExcessTotalMs=excess/60000,cpuExcessPerFrameMs=excess/(60000*n),
                maxConsecutiveCpuOver=longest)


def describe(rows):
    if not rows:
        return None
    cpu=sorted(r['cpu'] for r in rows)
    n=len(cpu)
    limits=deadline(rows,cpu)
    trace=sum(r['trace'] for r in rows)
    # Do not subtract waits from CPU. Both explicit waits and scheduler
    # stalls may already contribute to the difference between clocks.
    result=dict(frames=n,wallMs=trace/n/1000,cpuMs=mean(cpu)/1000,
                cpuMedianMs=median(cpu)/1000,cpuP95Ms=cpu[ceil(.95*n)-1]/1000,
                cpuOver60=limits['cpuOnlyOver']+limits['bothOver'],deadline=limits,
                wallOver50=sum(r['elapsed']>LIMIT for r in rows),
                cpuOver50=sum(t>LIMIT for t in cpu),
                cpuOver50OutsideSlow=sum(r['cpu']>LIMIT and
                    r['elapsed']-r['wait']-r['park']<=LIMIT for r in rows),
                meanExcessMs=max(0,mean(cpu)/1000-1000/60),
                gapMs=(trace-sum(cpu))/n/1000,
                waitAndParkMs=mean(r['wait']+r['park'] for r in rows)/1000,
                draws=mean(r['draws'] for r in rows),pages=sum(r['pages'] for r in rows))
    if 'engineUnion' in rows[0]:
        result['engine']=engine_budget(rows)
    return result


def compare(window,rows):
    """Use only complete groups of eight, aligned to the original checkpoint."""
    pattern=window['pattern']
    first=window['firstFrame']
    hits=window['inlineHits']
    require(pattern in ('ABBABAAB','BAABABBA') and type(first) is int and
            0<first<=rows[0]['frame'] and len(rows)==len(hits),'invalid Worker pairing')
    for row,n in zip(rows,hits):
        mode=pattern[(row['frame']-first)%8]
        require(type(n) is int and n>=0 and (mode=='B' or not n),'unexpected inline hit')
    start=(first-rows[0]['frame'])%8
    stop=start+8*((len(rows)-start)//8)
    require(start<stop,'missing complete Worker group')
    group=rows[start:stop]
    result=dict(pattern=pattern,groups=len(group)//8,discarded=len(rows)-len(group))
    for name in ('A','B'):
        subset=[r for i,r in enumerate(group) if pattern[i%8]==name]
        result[name]=describe(subset)
        result[name]['cpuP99Ms']=result[name]['deadline']['cpuP99Ms']
    require(sum(hits[start:stop])>0,'inactive inline path')
    result['hitsPerEnabledFrame']=sum(hits[start:stop])/result['B']['frames']
    for key in ('cpu','trace'):
        delta=[sum((1 if pattern[j]=='A' else -1)*group[i+j][key]
                   for j in range(8))/4000 for i in range(0,len(group),8)]
        result[key]=dict(medianSavedMs=median(delta),bFaster=sum(t>0 for t in delta))
    return result


def budget(report):
    fields=report['fields']
    require(report['timeUnit']=='us' and fields in (BASE,BASE+ENGINE)
            and report['windows'],'expected Worker timing report in microseconds')
    all_rows=[]
    slow=[]
    controls=[]
    unmatched=0
    windows=[]
    for index,window in enumerate(report['windows']):
        rows=[dict(zip(fields,row,strict=True)) for row in window['rows']]
        require(rows and (not all_rows or all_rows[-1]['frame']<rows[0]['frame']),'overlapping windows')
        for i,r in enumerate(rows):
            require(all(type(v) is int and v>=0 for v in r.values()) and r['frame']==rows[0]['frame']+i
                    and r['elapsed'] and r['trace'] and r['draws'] and abs(r['elapsed']-r['trace'])<=1000
                    and r['cpu']<=r['trace']+1000 and r['wait']+r['park']<=r['elapsed']+2,
                    'invalid Worker interval')
            r['window']=index
            r['slow']=r['elapsed']-r['wait']-r['park']>LIMIT
        selected,ref,pairs=match(rows)
        extra=sum(r['slow'] for r in rows)-len(selected)
        require(window['all']==totals(rows) and window['pairs']==pairs and
                window['matchedSlow']==totals(selected) and window['control']==totals(ref) and
                window['unmatched']==extra,'mismatched Worker totals')
        unmatched+=extra
        all_rows.extend(rows)
        slow.extend(selected)
        controls.extend(ref)
        detail=describe(rows)
        if 'inlineHits' in window:
            detail['paired']=compare(window,rows)
        windows.append(detail)
    result=dict(windows=windows,all=describe(all_rows),matchedSlow=describe(slow),
                control=describe(controls),unmatched=unmatched)
    if all('yieldDetail' in w for w in report['windows']):
        result['music']=music_budget(report['windows'])
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    args=cli.parse_args()
    print(json.dumps(budget(json.loads(args.report.read_bytes())),indent=2))
