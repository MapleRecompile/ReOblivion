"""Account for repeated Worker yields through an observed music-ready callback."""
import argparse
import json
from math import ceil
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import outdoor_engine, pump_clock


def groups(samples, parks):
    """Group consecutive observed parks, not network requests or track identities."""
    pending = []
    completed = []
    outside = []
    rows = [r for w in samples[1:] for r in w['musicWakes']]
    flags = [flag for w in samples[1:] for flag in w.get('musicDirect', [False]*len(w['musicWakes']))]
    require(len(rows) == len(flags), 'misaligned first music tasks')
    require(len(rows) == len(parks), 'misaligned music durations')
    for i, (wake, (wall, cpu)) in enumerate(zip(rows, parks)):
        if pending:
            last = pending[-1][0]
            require(wake[0] >= last[0] and wake[1]+1 >= last[1]+last[-1], 'misordered refill')
            # A timer promotion or expedited task consumes a credit before
            # dispatch. A later zero streak proves progress between parks,
            # even if ready() ran when no music yield was being observed.
            if wake[3] == 0 and (last[3] or last[5] == 'timer' or flags[i-1]):
                outside.append(pending)
                pending = []
        pending.append((wake, wall, cpu))
        if wake[7] is None:
            continue
        initial, first_wall, first_cpu = pending[0]
        lead = initial[2]
        completed.append(dict(
            first=initial[0], last=wake[0], count=len(pending), buffered=(
                lead is not None and lead > 5000 and initial[3] == 0),
            untilReadyUs=wake[1]-initial[1]+wake[7], firstUs=first_wall, firstCpuUs=first_cpu,
            wallUs=sum(t for _, t, _ in pending), cpuUs=sum(t for _, _, t in pending)))
        pending = []
    def counts(items):
        return dict(parks=len(items), wallUs=sum(t for _, t, _ in items),
                    cpuUs=sum(t for _, _, t in items))

    return completed, counts(pending), [dict(first=g[0][0][0], last=g[-1][0][0], **counts(g))
                                        for g in outside]


def summarize(rows):
    if not rows:
        return dict(groups=0)
    def stats(key):
        values = sorted(r[key] for r in rows)
        return dict(total=sum(values), p50=values[(len(rows)-1)//2],
                    p95=values[ceil(.95*len(rows))-1], maximum=values[-1])
    return dict(groups=len(rows), parks=sum(r['count'] for r in rows),
                repeated=sum(r['count'] > 1 for r in rows),
                multiFrame=sum(r['last'] > r['first'] for r in rows),
                over20ms=sum(r['wallUs'] > 20000 for r in rows),
                firstUs=stats('firstUs'), wallUs=stats('wallUs'), cpuUs=stats('cpuUs'),
                untilReadyUs=stats('untilReadyUs'), slowest=max(rows, key=lambda r: r['wallUs']))


def evidence(data, engine):
    verified = pump_clock.evidence(data, engine)
    samples, parks = data['reload']['soak'], data['pumpClock']['parks']
    complete, tail, outside = groups(samples, parks)
    total = summarize(complete)
    unmatched = {k: tail[k]+sum(r[k] for r in outside) for k in tail}
    require(total.get('parks', 0)+unmatched['parks'] == len(parks) and all(
        total.get(key, {}).get('total', 0)+unmatched[key] == sum(r[col] for r in parks)
        for col, key in enumerate(('wallUs', 'cpuUs'))), 'incomplete music accounting')
    return dict(policy=verified['policy'], complete=total, tail=tail, outside=outside,
                buffered=summarize([r for r in complete if r['buffered']]))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES, required=True)
    cli.add_argument('reports', nargs='+', type=Path)
    args = cli.parse_args()
    for path in args.reports:
        print(json.dumps(evidence(json.loads(path.read_bytes()), args.engine), allow_nan=False))
