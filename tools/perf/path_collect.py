"""Measure the result-collection lock separately from path submission."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_phases, path_trace

DIGEST = 'd0eae61189bada8ad9befecba66b40b4f1a5fba33f73a2ce86b059a9b5182510'
BASE = path_phases.extend
SUMMARY = path_phases.summarize


def extend(source):
    code = BASE(source)
    begin = 'if (lock==0xae5180 && target==0x497b2a && parent==0x66d46a) return 1;'
    end = 'if (lock==0xae5180 && parent==0x66d67c) return 2;'
    require(code.count(begin) == code.count(end) == 1, 'unexpected path boundaries')
    return code.replace(begin, begin+'''
        if (lock==0xae5180 && target==0x497b2a && parent==0x66ca59) return 5;''').replace(end, end+'''
        if (lock==0xae5180 && parent==0x66cb06) return 6;
        if (lock==0xae5180 && parent==0x66cb47) return 7;''')


def original(samples):
    filtered = []
    for s in samples:
        phases = []
        for frame, n, marks in s['phases']:
            keep = [m for m in marks if m[1] <= 4]
            if keep:
                phases.append([frame, n, keep])
        filtered.append(dict(s, phases=phases))
    return SUMMARY(filtered)


def run(image, chrome, key, build):
    with patch.object(path_phases, 'DIGEST', DIGEST), patch.object(path_phases, 'extend', extend), \
            patch.object(path_phases, 'summarize', original):
        return path_phases.run(image, chrome, key, build, '1')


def partition(samples, frame):
    """Partition a marked frame, validating pairs across all four windows.

    A concurrent search on another guest thread wins over either main
    operation. Only report uninterrupted return-to-next-entry gaps.
    """
    require(not samples[0]['phases'], 'marks before measurement')
    parts = {k: [0, 0, 0] for k in ('submit', 'search', 'collect', 'toCollect', 'toSubmit', 'other')}
    counts = dict(entered=0, yes=0, no=0, toCollect=0, toSubmit=0)
    owners = {}
    found = False
    for before, after in zip(samples, samples[1:]):
        last = before['frame']
        for n, lookups, marks in after['phases']:
            require(type(n) is int and last < n <= after['frame'] and marks, 'invalid collection frame')
            last = n
            i = n-before['frame']-1
            us, hits = after['frameRows'][i][0], after['locks'][i]
            prior = [0, 0, 0]
            previous = owner = 0
            found |= n == frame
            for t, kind, thread, h, l in [*marks, (us, 0, 0, hits, lookups)]:
                point = [t, h, l]
                delta = [x-y for x, y in zip(point, prior)]
                require(all(type(x) is int for x in [*point, kind, thread]) and min(delta) >= 0 and
                        delta[2] <= delta[1], 'invalid collection deltas')
                if n == frame:
                    key = ('search' if 3 in owners else 'submit' if 1 in owners else
                           'collect' if 5 in owners else 'toCollect' if previous == 2 and kind == 5
                           and owner == thread else 'toSubmit' if previous in (6, 7) and kind == 1
                           and owner == thread else 'other')
                    parts[key] = [a+b for a, b in zip(parts[key], delta)]
                    if key in ('toCollect', 'toSubmit'):
                        counts[key] += 1
                    if kind in (5, 6, 7):
                        counts[{5: 'entered', 6: 'yes', 7: 'no'}[kind]] += 1
                prior = point
                previous, owner = kind, thread
                if not kind:
                    require(not thread and point == [us, hits, lookups], 'unexpected end of collection frame')
                    continue
                require(1 <= kind <= 7 and thread > 0, 'invalid collection mark')
                if kind in (1, 3, 5):
                    require(kind not in owners and (kind == 3 or (1 not in owners and 5 not in owners)),
                            'overlapping result and submit locks')
                    owners[kind] = thread
                else:
                    require(owners.pop(5 if kind == 7 else kind-1, None) == thread, 'unmatched release')
    require(found and not owners, 'incomplete collection trace')
    return dict(frame=frame, counts=counts, parts=parts)


def evidence(data):
    with patch.object(path_trace, 'DIGEST', DIGEST):
        require(path_trace.verify(data, '1') == data['pathTrial'], 'changed path trial')
    samples = data['reload']['soak']
    require(original(samples) == data['pathPhases'], 'changed path phases')
    return partition(samples, data['pathPhases']['firstSearch']['frame'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(evidence(data))
