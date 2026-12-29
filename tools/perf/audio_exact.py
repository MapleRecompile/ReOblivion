"""Offline same-demand replay of rounded and exact balanced-audio windows.

Each foreground read queues its missing pages together (at most three).
A following read starts once the last response arrives. Model only sound
payloads, with identical demand order, token rate and response delay.
"""
import argparse
from collections import deque
from itertools import combinations, groupby, product
import json
from math import prod
from pathlib import Path
import os

from tools.analyze.pe import require
from tools.image.resources import _File
from tools.image.source import open_source
from tools.pack import assets
from tools.perf import sound_codec as codec

DELTA = codec.DEFAULT.with_name(codec.DEFAULT.name.replace('timer-io3', 'timer-delta-io3'))
BURST, RATE = 262144, 2097152


def replay(groups, delay, quantum):
    """Start with earned idle credit. Return wait and actual start times in ms."""
    require(quantum in (1, 4096) and delay >= 0, 'invalid timing')
    now = prev = 0
    tokens = BURST
    issued = []
    # Like the shipping 512-slot ring, bound tiny requests conservatively.
    windows = [(100.001, BURST, deque()), (1000.001, RATE, deque())]
    for group in groups:
        require(len(group) <= 3, 'unexpected reader window')
        for size in group:
            require(type(size) is int and 0 < size <= codec.PAGE, 'invalid sound page')
            charge = (size + quantum-1)//quantum*quantum
            now = max(now, prev + (size-tokens)*1000/RATE)
            for width, limit, events in windows:
                total = sum(n for _, n in events)
                while events and (len(events) >= 512 or total+charge > limit or events[0][0]+width <= now):
                    stamp, n = events.popleft()
                    total -= n
                    now = max(now, stamp+width)
            for _, _, events in windows:
                events.append((now, charge))
            tokens = min(BURST, tokens+(now-prev)*RATE/1000)-size
            require(tokens >= -1e-6, 'negative token balance')
            prev = now
            issued.append(now)
        if group:
            now += delay
    return now, issued


def analyze(data, sizes, delays=(5, 20, 40, 80, 150)):
    requests, pages, _ = codec.demands(data)
    windows = data['reload']['soak'][1:]
    observed = {r[0]: r[2] for w in windows for r in w['demand']['rows'] if r[4]}
    times = [0]
    for w in windows:
        for elapsed, _, wait, _ in w['frameRows']:
            times.append(times[-1]+max(0, elapsed-wait-1))
        require(len(times) == w['frame']+1, 'missing frame times')
    # Prove the isolated bursts can be replayed independently. Even omitting
    # all waits, there is enough time between them to refill, and the worst
    # possible one-second charge fits without relying on page selection.
    recent, gap = deque(), []
    frames = []
    choices = 1
    for frame, reads in groupby(requests, key=lambda r: r[0]):
        if frames:
            gap.append((times[frame-1]-times[frames[-1][0]])/1000)
        options = [list(combinations([sizes[p] for p in new], count)) for _, new, count in reads]
        require(prod(map(len, options)) <= 512, 'too many cache choices within one interval')
        cases = list(product(*options))
        choices *= len(cases)
        rows = [tuple(n for read in case for n in read) for case in cases]
        while recent and times[frame-1]-times[recent[0][0]] >= 1000001:
            recent.popleft()
        recent.append((frame, max(sum((n+4095)//4096*4096 for n in row) for row in rows)))
        require(sum(n for _, n in recent) <= RATE, 'one-second isolation not established')
        frames.append((frame, cases, rows))
    require(times[frames[0][0]-1] >= 125000 and min(gap, default=125) >= 125, 'insufficient refill gap')
    result = dict(reads=len(requests), touched=len(pages), receipts=sum(n for _, _, n in requests),
                  frames=len(frames), choices=choices, minGapMs=min(gap, default=None),
                  observedWaitMs=sum(observed.values())/1000)

    def bounds(fn):
        scores = [[fn(row) for row in rows] for _, _, rows in frames]
        return [sum(op(row) for row in scores) for op in (min, max)]

    result['wastedChargeBytes'] = bounds(lambda row: sum(-n % 4096 for n in row))
    for q in (4096, 1):
        result[f'overWindow{q}'] = bounds(lambda row: int(sum(n+(-n % q) for n in row) > BURST))
    result['replays'] = {}
    for delay in delays:
        pairs = []
        changed = []
        for frame, cases, _ in frames:
            costs = []
            for case in cases:
                before = replay(case, delay, 4096)[0]
                after = replay(case, delay, 1)[0]
                costs.append((before, after, before-after))
            pairs.append(costs)
            if any(abs(row[2]) > 1e-6 for row in costs):
                changed.append(frame)

        def interval(i, aggregate=sum):
            return [round(aggregate(op(case[i] for case in group) for group in pairs), 3)
                    for op in (min, max)]
        result['replays'][delay] = dict(roundedMs=interval(0), exactMs=interval(1), savedMs=interval(2),
            roundedMaxMs=interval(0, max), exactMaxMs=interval(1, max), changedFrames=changed)
    return result


def revisit(data, prior, sizes):
    """Bound network demand if the other run's touched sound pages are still readable.

    Model both routes on the same delta release. Only the current read's
    missing count is known. Enumerate which subset was absent, then discard
    pages the other run has supplied. No latency credit for disk reads.
    """
    requests, touched, _ = codec.demands(data)
    low, high = [], []
    for frame, candidates, count in requests:
        remaining = [p for p in candidates if p not in prior]
        # If a cold miss could have been in either set, both choices matter.
        low.append((frame, remaining, max(0, count-(len(candidates)-len(remaining)))))
        high.append((frame, remaining, min(len(remaining), count)))
    lower, upper = codec.bounds(low, sizes), codec.bounds(high, sizes)
    return dict(shared=len(touched & prior), onlyPrior=len(prior-touched),
                networkPages=[sum(n for _, _, n in rows) for rows in (low, high)],
                **{k: [lower[k][0], upper[k][1]] for k in lower})


def measure(image):
    reports = [json.loads(path.read_bytes()) for path in (DELTA, codec.DEFAULT)]
    pages = set.union(*(codec.demands(data)[1] for data in reports))
    with open_source(image, image=True) as source:
        archive = _File(source, codec.SOUNDS)
        sizes = {p: len(assets.encode_sound(archive.read(p*codec.PAGE, codec.PAGE))[1])
                 for p in sorted(pages)}
    results = {}
    for path, data, other in zip((DELTA, codec.DEFAULT), reports, reversed(reports)):
        results[path.name] = analyze(data, sizes)
        results[path.name]['revisit'] = revisit(data, codec.demands(other)[1], sizes)
    return results


if __name__ == '__main__':
    argparse.ArgumentParser(description=__doc__).parse_args()
    print(json.dumps(measure(Path(os.environ['REOBLIVION_IMAGE'])), indent=2))
