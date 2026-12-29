"""Calculate how much sustained frame time remains after removing measured waits."""
import argparse
import json
from pathlib import Path

from tools.accept_exterior import frame_io_summary, soak_summary
from tools.analyze.pe import require


def page_mix(rows):
    """Call after frame_io_summary. Sparse rows include every cache fill, even in short frames."""
    totals=dict.fromkeys(('sound','voices','music','other'),0)
    active=[]
    for sample in rows[1:]:
        for frame,_,_,_,*sizes in sample['demand']['rows']:
            received=sum(sizes)
            if not received:
                continue
            active.append((received,frame))
            for kind,size in zip(totals,sizes):
                totals[kind]+=size
    # Worker receipt can lag delivery. This distribution is per active
    # Present interval and cannot establish a wire-rate or request peak.
    peak,first=max(active,key=lambda item:item[0],default=(0,None))
    p95=sorted(active)[(95*len(active)-1)//100][0] if active else 0
    return dict(bytesByKind=totals,activeFrames=len(active),activeP95Bytes=p95,
                maxBytes=peak,firstMaxFrame=first)


def excess(windows):
    """Partition missed 60 Hz time without letting early frames cancel late ones.

    Input is the complete frameRows series validated by opt_soak.verify.
    Use thirds of a microsecond so one ideal frame costs exactly 50,000.
    Wait and yield share one bucket since they can both occur in one frame.
    """
    total = pauses = ordinary = slow = 0
    for window in windows:
        frames = window['frameRows']
        require(len(frames) == window['timing']['intervals'] > 0, 'incomplete frame rows')
        for elapsed, _, wait, parked in frames:
            require(elapsed > 0 and min(wait, parked) >= 0 and wait + parked <= elapsed + 2,
                    'invalid frame pauses')
            over = max(0, 3 * elapsed - 50000)
            covered = min(over, 3 * (wait + parked))
            total += over
            pauses += covered
            if elapsed > 50000:
                slow += over - covered
            else:
                ordinary += over - covered
    return dict(totalMs=total / 3000, pauseMs=pauses / 3000,
                residualAtMost50Ms=ordinary / 3000, residualOver50Ms=slow / 3000)


def receipt_excess(samples):
    """Split already validated frameRows by resource receipts, not network traffic."""
    frame_io_summary(samples)
    groups = {'withoutPages': [], 'withPages': []}
    for prev, cur in zip(samples, samples[1:]):
        rows = cur['frameRows']
        require(len(rows) == cur['timing']['intervals'] == cur['frame']-prev['frame'], 'incomplete rows')
        receipts = {r[0] for r in cur['demand']['rows'] if any(r[4:])}
        for frame, row in enumerate(rows, prev['frame']+1):
            groups['withPages' if frame in receipts else 'withoutPages'].append(row)
    result = {}
    for key, rows in groups.items():
        n = len(rows)
        window = [dict(frameRows=rows, timing=dict(intervals=n))] if n else []
        result[key] = dict(intervals=n, **excess(window))
    return result


def tail_budget(samples):
    """Re-rank every interval without recorded pauses. Input has passed outdoor_io.evidence."""
    from tools.perf import stability
    frames = []
    for prev, cur in zip(samples, samples[1:]):
        start = prev['frame']
        require(cur['frame'] - start == len(cur['frameRows']) == cur['timing']['intervals'],
                'incomplete tail window')
        receipts = {r[0] for r in cur['demand']['rows'] if any(r[4:])}
        for i, (us, _, wait, parked) in enumerate(cur['frameRows'], start+1):
            require(us > 0 and min(wait, parked) >= 0 and wait+parked <= us+2, 'invalid tail pauses')
            frames.append((i, us, max(0, us-wait-parked), wait, parked, i in receipts))
    require(frames, 'empty tail')
    count = (len(frames)+99)//100
    def slowest(field):
        return sorted(frames, key=lambda r: -r[field])[:count]
    raw, residual = slowest(1), slowest(2)
    raw_ids = {row[0] for row in raw}
    total = sum(row[2] for row in residual)
    # Even if the slowest set changes again, this particular subset
    # must stay within the 1% limit. Other frames may need work too.
    limit = count*1e6/stability.TARGETS['low1Fps']
    return dict(count=count, rawUs=sum(row[1] for row in raw),
                rawWaitUs=sum(row[3] for row in raw), rawYieldUs=sum(row[4] for row in raw),
                rawWithPages=sum(row[5] for row in raw), residualUs=total,
                residualWithPages=sum(row[5] for row in residual),
                overlap=sum(row[0] in raw_ids for row in residual),
                residualGapMs=max(0, total-limit)/1000,
                longestResidualFrame=residual[0][0], longestResidualUs=residual[0][2])


def budget(rows):
    """Hold all other work constant. This is arithmetic, not a projected Worker speedup."""
    require(len(rows)>=2 and all(
        'demand' in r and
        sum(item[3] for item in r['demand']['rows'])<=1000*r['yieldMs']+len(r['demand']['rows'])+1
        for r in rows[1:]),'expected frame I/O report with bounded yields')
    io=frame_io_summary(rows)
    s=soak_summary(rows)
    n=s['intervals']
    require(n>0 and s['ms']>0 and all(
        cur['frame']-prev['frame']==cur['timing']['intervals']>0 and
        abs(cur['elapsedMs']-prev['elapsedMs']-cur['timing']['ms'])<1 and
        0<=cur['waitMs']<cur['timing']['ms'] and
        0<=cur['yieldMs']<cur['timing']['ms']-cur['waitMs']
        for prev,cur in zip(rows,rows[1:])), 'invalid frame accounting')
    # demand.rows is sparse. Every interval >=50 ms is present, but
    # shorter intervals without a wait or page can be omitted.
    slow=[(t-w-y) for row in rows[1:] for _,t,w,y,*_ in row['demand']['rows'] if t>50000]
    require(len(slow)==s['overMs']['50'],'missing slow frame')
    rest=(s['ms']-s['waitMs']-s['yieldMs'])/n
    return dict(intervals=n,fps=s['fps'],meanMs=s['meanMs'],waitMs=s['waitMs']/n,
                yieldMs=s['yieldMs']/n,residualMs=rest,remainingGapMs=max(0,rest-1000/60),
                over50=s['overMs']['50'],residualOver50=sum(t>50000 for t in slow),
                over100=io.get('longFrames',0),residualOver100=sum(t>100000 for t in slow),
                received=sum(r['demand']['received'] for r in rows[1:]),pageReceipts=page_mix(rows))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--excess', action='store_true', help='partition 60 Hz overruns in complete frame traces')
    cli.add_argument('reports',nargs='+',type=Path)
    args=cli.parse_args()
    for path in args.reports:
        data=json.loads(path.read_bytes())
        run=data['reload']
        if args.excess:
            from tools.perf import opt_soak
            opt_soak.verify(data)
            print(json.dumps(dict(report=path.name, **excess(run['soak'][1:]))))
            continue
        print(json.dumps(dict(report=path.name,resolution=run.get('resolution','640x480'),
                              wasm=run['wasmSha256'],**budget(run['soak']))))
