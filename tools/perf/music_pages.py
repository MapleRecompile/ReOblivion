"""Compare per-frame yield time with and without a music page receipt.

A Present interval can contain multiple yields. Receipt is measured on the
game Worker and neither implies a network miss nor explains the yield time.
Residuals remove only yields, retaining foreground waits and all other work.
"""
import argparse
import json
from pathlib import Path

from tools.accept_exterior import frame_io_summary
from tools.analyze.pe import require
from tools.perf import opt_soak


def intervals(samples):
    require(len(samples) >= 2 and all('frameRows' in w and 'demand' in w for w in samples[1:]),
            'expected complete frame and demand records')
    frame_io_summary(samples)  # Check sparse frame order, page totals and explicit waits.
    for prev, window in zip(samples, samples[1:]):
        rows = window['frameRows']
        require(len(rows) == window['frame'] - prev['frame'] > 0 and
                all(len(r) == 4 and all(type(x) is int and x >= 0 for x in r)
                    and r[0] and r[1] and r[2] + r[3] <= r[0] + 2 for r in rows),
                'invalid frame rows')
        opt_soak.check_timing(opt_soak.metrics(rows), window['timing'], window)
        demand = {r[0]: r for r in window['demand']['rows']}
        for frame, (elapsed, _, wait, parked) in enumerate(rows, prev['frame'] + 1):
            row = demand.get(frame)
            if row:
                # Per-interval and cumulative rounding differ by up to one microsecond.
                require(all(abs(x-y) <= 1 for x, y in zip((elapsed, wait, parked), row[1:4])),
                        'inconsistent frame demand')
            else:
                # Even a 20+ ms yield can be absent from the sparse page log.
                require(elapsed <= 50000 and not wait, 'missing frame demand')
            yield frame, elapsed, wait, parked, row[6] if row else 0


def summarize(rows):
    long = [dict(frame=f, elapsedMs=t/1000, waitMs=w/1000, yieldMs=y/1000,
                 residualMs=(t-y)/1000, musicBytes=b)
            for f, t, w, y, b in rows if y > 20000]
    return dict(frames=len(rows), musicBytes=sum(r[4] for r in rows),
                yieldMs=sum(r[3] for r in rows)/1000,
                maxYieldMs=max((r[3] for r in rows), default=0)/1000,
                over20=len(long), over20Fraction=len(long)/len(rows) if rows else None,
                over20YieldMs=sum(r[3] for r in rows if r[3] > 20000)/1000,
                over50=sum(t > 50000 for _, t, *_ in rows),
                residualOver50=sum(t-y > 50000 for _, t, _, y, _ in rows),
                longYields=long)


def analyze(data):
    groups = {'music': [], 'other': []}
    for row in intervals(data['reload']['soak']):
        groups['music' if row[4] else 'other'].append(row)
    return {name: summarize(rows) for name, rows in groups.items()}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports', nargs='+', type=Path)
    for path in cli.parse_args().reports:
        print(json.dumps(dict(report=path.name, **analyze(json.loads(path.read_bytes())))))
