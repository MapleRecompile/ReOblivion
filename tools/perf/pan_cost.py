"""Compare the first eight intervals after each outdoor mouse turn to the next eight."""
import argparse
import json
from pathlib import Path
from statistics import median

from tools.analyze.pe import require
from tools.perf.long_frames import windows

TURN_US = 1_500_000


def steady(samples):
    """Bound the mean of the ordinary frames missing from the sparse demand table.

    Exclude the first 32 intervals, last copy, >=50ms, observed waits and pages.
    Short, missing edge intervals have no known duration beyond [0,50ms].
    """
    frames = edges = 0
    remaining = raw_upper = error = 0.
    for prev, row in zip(samples, samples[1:]):
        _, start, end, demand, _, _, _ = next(windows([prev, row]))
        require(end-start > 33, 'short sampling window')
        edge = {*range(start+1, start+33), end}
        missing = len(edge-demand.keys())
        edges += missing
        # If every interval in this window is longer than 25ms, so is
        # every omitted edge. This bound uses raw wall time, not residual.
        floor = 25_000 if row['timing']['overMs'].get('25') == end-start else 0
        raw_upper += row['timing']['ms']*1000-sum(r[0] for r in demand.values())-floor*missing
        frames += end-start-len(edge | demand.keys())
        remaining += (row['timing']['ms']-row['yieldMs']-row['waitMs'])*1000
        remaining -= sum(t-w-y for t, w, y, *_ in demand.values())
        # Sparse elapsed is rounded up; parked and waited to nearest us.
        error += 2*len(demand)
    require(frames and -error <= remaining <= (frames+edges)*50_000+error, 'invalid sparse residual')
    return dict(frames=frames, unknownEdges=edges,
                meanLowerMs=max(0, remaining-error-edges*50_000)/(frames*1000),
                meanUpperMs=min(50, (min(remaining,raw_upper)+error)/(frames*1000)))


def turns(samples, lag=0):
    """Yield eligible input frame and its following 16 paired rows or None on ambiguity."""
    require(samples[0]['frame'] == samples[0]['elapsedMs'] == 0, 'expected soak origin')
    require(lag in (0,8), 'invalid pan offset')
    us = n = 0
    for prev, row in zip(samples, samples[1:]):
        _, start, end, demand, rows, _, _ = next(windows([prev, row]))
        require(rows, 'missing paired intervals')
        for i, (duration, *_rest) in enumerate(rows):
            us += duration
            n += 1
            # pairedFrames uses Math.round(ms*1000). Stop if either decision
            # is possible. nextTurn is based on the last turn, not the epoch.
            if abs(us-TURN_US)*2 <= n:
                yield None
                return
            if us < TURN_US:
                continue
            us = n = 0
            frame = start+i+1
            if i >= 31 and frame+lag+16 < end:
                span = rows[i+1:i+17+lag]
                chunk = span[lag:]
                # Exclude a second mouse event within the pair, even if its
                # timing is uncertain. Skip the final capture and all warmup.
                if sum(r[0] for r in span)+len(span)/2 < TURN_US:
                    quiet = all(r[3]+r[4] <= 1000 and not any(demand.get(f, ())[3:])
                                for f, r in enumerate(chunk, frame+lag+1))
                    yield frame, chunk, quiet


def contrast(pairs):
    def diff(pair):
        a, b = pair
        def fields(side):
            return (sum(u for u, *_ in side),
                    sum(u-w-y for u, _, _, w, y in side),
                    sum(e for _, e, *_ in side), sum(d for _, _, d, *_ in side))
        return [x-y for x, y in zip(fields(a), fields(b))]
    columns = list(zip(*(diff(pair) for pair in pairs)))
    if not columns:
        return {}
    return dict(zip(('rawUs','residualUs','entries','draws'), map(median,columns)),
                extraEntriesOver2000=sum(n>2000 for n in columns[2]),
                firstOver50=sum(r[0]>50000 for a, _ in pairs for r in a),
                controlOver50=sum(r[0]>50000 for _, b in pairs for r in b))


def compare(chunks):
    return dict(events=len(chunks), group=contrast([(c[:8], c[8:]) for c in chunks]),
                byOffset=[contrast([([c[i]], [c[i+8]]) for c in chunks]) for i in range(8)])


def analyze(reports):
    paired, sparse, ambiguous, all_chunks, quiet = {}, {}, [], [], []
    later = []
    for name, reload in reports:
        require(reload['resolution']=='1920x1080' and name not in paired and name not in sparse,
                'expected distinct 1080p reports')
        samples = reload['soak']
        if not any('paired' in row for row in samples[1:]):
            sparse[name] = steady(samples)
            continue
        current = []
        for event in turns(samples):
            if event is None:
                ambiguous.append(name)
                break
            _, chunk, clean = event
            current.append(chunk)
            if clean:
                quiet.append(chunk)
        paired[name] = dict(events=len(current), **contrast([(c[:8], c[8:]) for c in current]))
        all_chunks.extend(current)
        later.extend(event[1] for event in turns(samples, 8) if event and event[2])
    return dict(sparse=sparse, paired=paired, truncated=ambiguous,
                overall=compare(all_chunks), quiet=compare(quiet), laterQuiet=compare(later))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports', type=Path, nargs='+')
    args = cli.parse_args()
    print(json.dumps(analyze((path.name, json.loads(path.read_bytes())['reload'])
                             for path in args.reports), indent=2))
