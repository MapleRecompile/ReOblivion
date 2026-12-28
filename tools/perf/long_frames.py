"""Classify --frame-io Present gaps. Residual wall time is not CPU time."""
import argparse
from collections import Counter
import json
from pathlib import Path
from statistics import median

from tools.accept_exterior import check_pairs
from tools.analyze.pe import require
from tools.perf.frame_budget import budget

LIMIT=50_000


def windows(samples):
    """Validate sparse demand data; join complete paired rows by absolute frame."""
    budget(samples)
    paired=any('paired' in row for row in samples[1:])
    if paired:
        require(all('paired' in row for row in samples[1:]),'partial paired report')
        check_pairs(samples)
    for index,(prev,row) in enumerate(zip(samples,samples[1:]),1):
        begin,end=prev['frame'],row['frame']
        demand={r[0]:r[1:] for r in row['demand']['rows']}
        require(sum(r[0]>LIMIT for r in demand.values())==row['timing']['overMs']['50'],
                'missing slow interval in window')
        # present() samples the time BEFORE capture(). The first copy is
        # inside the final interval, the second after the final timestamp.
        images=row.get('images',[])
        if images:
            require([im['frame'] for im in images]==[end-1,end],'unexpected image boundaries')
        if paired:
            for frame,(us,entries,draws,wait,park) in enumerate(row['paired']['rows'],begin+1):
                if frame in demand:
                    elapsed,*other=demand[frame]
                    require(elapsed-us in (0,1) and other[:2]==[wait,park],'paired interval mismatch')
                else:
                    require(us<=LIMIT and wait==0,'missing paired demand')
        yield index,begin,end,demand,row.get('paired',{}).get('rows'),bool(images),row.get('boundary')


def add_boundary(stats,boundary,first):
    """Report the measured setup once. Readback and progress are parts of setup."""
    ms,setup,read,progress=(boundary[k] for k in ('firstMs','setupMs','readbackMs','progressMs'))
    require(0<=setup<=ms<10001 and min(read,progress)>=0 and read+progress<=setup+.001 and
            (abs(ms*1000-first[0])<=1 if first else ms<50),'invalid checkpoint interval')
    stats['windows']+=1
    for name in ('firstMs','setupMs','readbackMs','progressMs'):
        stats[name]+=boundary[name]
    if first:
        residual=first[0]-first[1]-first[2]
        require(setup*1000<=residual+2,'checkpoint overlaps recorded waits')
        stats['residualOver50']+=residual>LIMIT
        stats['afterSetupOver50']+=residual-setup*1000>LIMIT


def describe(pairs):
    def spread(values):
        return dict(min=min(values),median=median(values),max=max(values))
    return dict(intervals=len(pairs),driverEntries=spread([x for x,_ in pairs]),
                programmableDraws=spread([y for _,y in pairs])) if pairs else dict(intervals=0)


def summarize(reports,warmup=32,top=5):
    """Pass (report name, reload object) pairs. Include short unrecorded gaps in denominators."""
    require(warmup>=1 and top>=0,'invalid warmup or top count')
    groups={key:Counter(intervals=0,rawOver50=0,rawOver100=0,residualOver50=0,residualOver100=0,
                        residualNear50=0,
                        residualExcessUs=0,noPages=0,noPagesAndWaitYieldAtMost1ms=0)
            for key in ('all','start','afterCheckpoint','otherWarmup','capture','ordinary')}
    paired_fast,paired_long=[],[]
    page_kinds=Counter()
    boundary_stats=Counter(windows=0,residualOver50=0,afterSetupOver50=0)
    runs,examples=[],[]
    inputs=[]
    window_count=0
    for name,report in reports:
        inputs.append(name)
        for index,begin,end,demand,pairs,images,boundary in windows(report['soak']):
            window_count+=1
            if boundary is not None:
                add_boundary(boundary_stats,boundary,demand.get(begin+1))
            run=0
            for offset in range(1,end-begin+1):
                if offset==1:
                    key='start' if index==1 else 'afterCheckpoint'
                elif offset<=warmup:
                    key='otherWarmup'
                elif images and begin+offset==end:
                    key='capture'
                else:
                    key='ordinary'
                frame=begin+offset
                # Missing sparse records are short and supply no timing.
                row=demand.get(frame)
                slow=row is not None and row[0]>LIMIT
                residual=row[0]-row[1]-row[2] if slow else 0
                retained=residual>LIMIT
                if retained:
                    elapsed,wait,park,*pages=row
                    kinds=[k for k,n in zip(('sound','voices','music','other'),pages) if n]
                for bucket in (groups[key],groups['all']):
                    bucket['intervals']+=1
                    bucket['rawOver50']+=slow
                    bucket['rawOver100']+=slow and row[0]>100_000
                    # Elapsed is rounded up, waits and yields to nearest us.
                    bucket['residualNear50']+=abs(residual-LIMIT)<=2
                    if retained:
                        bucket['residualOver50']+=1
                        bucket['residualOver100']+=residual>100_000
                        bucket['residualExcessUs']+=residual-LIMIT
                        bucket['noPages']+=not kinds
                        bucket['noPagesAndWaitYieldAtMost1ms']+=not kinds and wait+park<=1000
                if key!='ordinary':
                    continue
                if pairs:
                    _,entries,draws,_,_=pairs[offset-1]
                    if retained:
                        paired_long.append((entries,draws))
                    elif not slow:
                        paired_fast.append((entries,draws))
                if retained:
                    run+=1
                    kind='+'.join(kinds) or 'none'
                    page_kinds[kind]+=1
                    examples.append(dict(report=name,frame=frame,elapsedUs=elapsed,waitUs=wait,yieldUs=park,
                                         residualUs=residual,pages=kind,
                                         **(dict(driverEntries=entries,programmableDraws=draws) if pairs else {})))
                elif run:
                    runs.append(run)
                    run=0
            if run:
                runs.append(run)
    require(inputs and len(set(inputs))==len(inputs),'expected distinct reports')
    return dict(reports=len(inputs),windows=window_count,warmupPerWindow=warmup,groups=groups,
                measuredBoundaries=boundary_stats if boundary_stats['windows'] else None,
                ordinary=dict(pages=page_kinds,consecutiveRuns=sum(n>=2 for n in runs),
                              inConsecutiveRuns=sum(n for n in runs if n>=2),maxRun=max(runs,default=0),
                              pairedRawAtMost50=describe(paired_fast),pairedResidualOver50=describe(paired_long),
                              longest=sorted(examples,key=lambda r:-r['residualUs'])[:top]))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports',nargs='+',type=Path)
    cli.add_argument('--warmup',type=int,default=32,help='intervals per window, including checkpoint')
    cli.add_argument('--top',type=int,default=5,help='include the longest ordinary intervals after waits')
    args=cli.parse_args()
    print(json.dumps(summarize(((str(p),json.loads(p.read_bytes())['reload']) for p in args.reports),
                               args.warmup,args.top),indent=2))
