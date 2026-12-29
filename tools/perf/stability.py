"""Bound whole-run 60 Hz metrics across the 30 s checkpoint boundaries."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import opt_soak

TEN_SECONDS=10_000_000
TARGETS=dict(fps=59.4,worst10sFps=59,p99Ms=18,low1Fps=55)


def worst(intervals):
    # Same (t, t+10s] convention as metrics.mjs. Only the expiry of an
    # old frame can decrease the count. Do not restart at checkpoints.
    elapsed=0
    times=[0]
    for interval in intervals:
        require(type(interval) is int and interval>0,'expected positive microseconds')
        elapsed+=interval
        times.append(elapsed)
    require(elapsed>=TEN_SECONDS,'less than ten seconds')
    right=0
    count=len(times)
    for left,start in enumerate(times):
        end=start+TEN_SECONDS
        if end>elapsed:
            break
        while right+1<len(times) and times[right+1]<=end:
            right+=1
        if right-left<count:
            count=right-left
            first=start
    return dict(fps=count/10,startUs=first)


def bounds(rows):
    # The archive rounds each interval UP to microseconds. Longer intervals
    # admit fewer frames at each start and introduce more eligible starts.
    # Evaluating both endpoints therefore brackets the full sliding minimum.
    slow=[r[0] for r in rows]
    fast=[n-1 for n in slow]
    require(all(n>0 for n in fast),'insufficient timestamp precision')
    lower,upper=worst(slow),worst(fast)
    require(lower['fps']<=upper['fps'],'inconsistent sliding rate')
    return lower,upper


def analyze(data):
    stats=opt_soak.verify(data)['all']
    windows=data['reload']['soak'][1:]
    for window in windows:
        a,b=bounds(window['frameRows'])
        require(a['fps']<=window['timing']['worst10sFps']<=b['fps'],'inconsistent sliding window')
    rows=[r for window in windows for r in window['frameRows']]
    lower,upper=bounds(rows)
    fast=opt_soak.metrics([[us-1,*rest] for us,*rest in rows])
    ranges={name:[stats[name],fast[name]] for name in ('fps','low1Fps')}
    ranges['p99Ms']=[fast['p99Ms'],stats['p99Ms']]
    ranges['worst10sFps']=[lower['fps'],upper['fps']]
    def verdict(name,limit):
        low,high=ranges[name]
        if name=='p99Ms':
            return 'pass' if high<=limit else 'fail' if low>limit else 'uncertain'
        return 'pass' if low>=limit else 'fail' if high<limit else 'uncertain'
    return dict(intervals=len(rows),metrics=ranges,targets=TARGETS,
                status={key:verdict(key,value) for key,value in TARGETS.items()},
                slowBoundStartMs=lower['startUs']/1000,fastBoundStartMs=upper['startUs']/1000)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('files',type=Path,nargs='+')
    for path in cli.parse_args().files:
        print(json.dumps(dict(report=path.name,**analyze(json.loads(path.read_bytes())))))
