"""Measure residual Present intervals after subtracting recorded waits and yields.

The residual includes all other elapsed time. Holding it constant gives an
arithmetic zero-wait, zero-yield rate, without identifying the work involved.
"""
import argparse
import json
from pathlib import Path

from tools.perf import opt_soak


def metrics(rows):
    """Summarize verified intervals in milliseconds, using nearest ranks."""
    if not rows:
        return None
    # Independently rounded pause counters can exceed elapsed by up to 2 us.
    times=sorted(max(0,elapsed-wait-parked) for elapsed,_,wait,parked in rows)
    n=len(times)
    total=sum(times)
    slow=times[-((n+99)//100):]
    excess=[us*60-1_000_000 for us in times if us*60>1_000_000]

    def rank(p):
        return times[(p*n-1)//100]/1000

    def gap(us,count):
        return max(0,us*60-count*1_000_000)/(60_000*count)

    return dict(intervals=n,meanMs=total/(1000*n),p50Ms=rank(50),p95Ms=rank(95),p99Ms=rank(99),
                over60=len(excess),over60Rate=len(excess)/n,meanGapMs=gap(total,n),
                meanExcessMs=sum(excess)/(60_000*n),low1MeanMs=sum(slow)/(1000*len(slow)),
                low1GapMs=gap(sum(slow),len(slow)),zeroWaitYieldFps=n*1_000_000/total if total else None)


def describe(rows):
    # Group by wait alone. An interval with only a yield belongs to noWait.
    waited=metrics([r for r in rows if r[2]])
    free=metrics([r for r in rows if not r[2]])
    delta=waited['meanMs']-free['meanMs'] if waited and free else None
    return dict(metrics(rows),byWait=dict(wait=waited,noWait=free,waitMinusNoWaitMs=delta))


def analyze(data):
    warmup=opt_soak.verify(data)['warmupPerWindow']
    windows=[s['frameRows'] for s in data['reload']['soak'][1:]]
    # Re-rank all intervals together, dropping the warmup per window.
    return dict(all=describe([r for rows in windows for r in rows]),
                steady=describe([r for rows in windows for r in rows[warmup:]]))


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports',type=Path,nargs='+')
    args=cli.parse_args()
    results=[dict(report=str(path),**analyze(json.loads(path.read_bytes()))) for path in args.reports]
    print(json.dumps(results,separators=(',',':'),allow_nan=False))


if __name__=='__main__':
    main()
