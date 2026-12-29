"""Check time between submissions in the first marked search frame."""
import argparse
from contextlib import nullcontext
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import path_trial, stability, view_trial


def partition(row, marks, lookups):
    """Split outside time at the last release. Never include nested searches in a gap."""
    active = set()
    previous = [0, 0, 0]
    groups = {name: [0, 0, 0] for name in ('before', 'submit', 'search', 'between', 'tail')}
    gaps = []
    end = [row['us'], 0, 0, row['locks'], lookups]
    for i, (t, kind, _, locks, reads) in enumerate([*marks, end]):
        point = [t, locks, reads]
        delta = [x-y for x, y in zip(point, previous)]
        if 3 in active:
            name = 'search'
        elif 1 in active:
            name = 'submit'
        elif i == 0:
            name = 'before'
        elif not kind:
            name = 'tail'
        else:
            name = 'between'
            gaps.append(dict(startUs=previous[0], us=delta[0], locks=delta[1], lookups=delta[2]))
        groups[name] = [x+y for x, y in zip(groups[name], delta)]
        previous = point
        if kind:
            if kind % 2:
                active.add(kind)
            else:
                active.remove(kind-1)
    outside = [x+y for x, y in zip(groups['between'], groups['tail'])]
    require(all(row['parts'][k] == groups[k] for k in ('before', 'submit', 'search'))
            and row['parts']['outside'] == outside, 'inconsistent phase partition')
    return dict(frame=row['frame'], parts=groups, intervals=len(gaps),
                busiest=max(gaps, key=lambda g:g['locks'], default=None),
                longest=max(gaps, key=lambda g:g['us'], default=None))


def analyze(data, *, land_off):
    with view_trial.configuration() if land_off else nullcontext():
        view_trial.verify(data, True)
        with path_trial.configuration('1'):
            score = stability.analyze(data)
    row = data['pathPhases']['firstSearch']
    for window in data['reload']['soak']:
        for frame, lookups, marks in window['phases']:
            if frame == row['frame']:
                return dict(first=partition(row, marks, lookups), stability=score)
    raise ValueError('missing first search')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('baseline', type=Path)
    cli.add_argument('candidate', type=Path)
    args = cli.parse_args()
    a, b = (json.loads(p.read_bytes()) for p in (args.baseline, args.candidate))
    print(json.dumps(dict(camera=view_trial.compare(a, b), baseline=analyze(a, land_off=False),
                          candidate=analyze(b, land_off=True)), allow_nan=False))
