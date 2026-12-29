"""Named Wasm and JS CPU samples for four windows of the streamed exterior trial."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (chrome_cpu, compose_cold, lock_soak, outdoor_engine, outdoor_io,
                        soak_cpu)

ENGINE = 'named-combined-transform'


def run(image, chrome, key, build, interval):
    require(type(interval) is int and 100 <= interval <= 2000, 'invalid sampling interval')
    original = lock_soak.install

    def setup(routes, host, **options):
        soak_cpu.instrument(routes)
        original(routes, host, **options)

    def launch(browser):
        with patch.object(lock_soak, 'install', setup), patch.dict(
                outdoor_engine.ENGINES, {ENGINE: compose_cold.COMBINED_TRANSFORM}):
            return outdoor_io.run(image, browser, key, build, engine=ENGINE, timer=True)

    data, profiles = chrome_cpu.capture(chrome, interval, launch, expected=4)
    # The pipe has already reduced the profiles to exclusive leaf counts.
    # Drop launcher events, paths, call trees and sample times.
    data['cpuLeaves'] = [{k: p[k] for k in ('interval', 'samples', 'elapsedUs', 'gaps', 'rows', 'jsLocations')}
                         for p in profiles]
    return data


def histogram(profile):
    """Do not count a unit dispatch sample as a translated block or an input PC."""
    rows = profile['rows']
    require(type(profile['samples']) is int and 0 < profile['samples'] and
            type(profile['gaps']) is int and 0 <= profile['gaps'] <= profile['samples'],
            'invalid CPU sample totals')
    counts = Counter()
    halves = [0, 0]
    for kind, label, a, b in rows:
        require(kind in ('zone', 'unit', 'fn', 'js', 'router', 'engine', 'idle', 'gc', 'otherWasm', 'wasm')
                and type(label) is str and 0 < len(label) <= 80 and
                (kind, label) not in counts and all(type(n) is int and n >= 0 for n in (a, b))
                and a+b > 0, 'invalid CPU leaf')
        if kind in ('zone', 'unit', 'fn'):
            require(len(label) == 8 and all(c in '0123456789abcdef' for c in label), 'invalid CPU address')
        counts[kind, label] = a+b
        halves[0] += a
        halves[1] += b
    total = profile['samples']
    require(halves == [(total+1)//2, total//2], 'misaligned CPU half windows')
    return counts


def coverage(profiles):
    """Rank on the first two windows only. Keep the late lock burst separate."""
    require(len(profiles) == 4, 'missing CPU windows')
    counts = [histogram(p) for p in profiles]
    active = [sum(n for (kind, _), n in c.items() if kind != 'idle') for c in counts]
    require(min(active) > 0, 'no active CPU samples')
    trained = counts[0]+counts[1]
    ranking = sorted((k for k in trained if k[0] == 'zone'), key=lambda k: (-trained[k], k))
    return dict(active=active, top=[[k[1], *(c[k] for c in counts)] for k in ranking[:15]],
                coverage={str(n): [sum(c[k] for k in ranking[:n]) for c in counts]
                          for n in (10, 50, 100, 200)})


def evidence(data):
    with patch.dict(outdoor_engine.ENGINES, {ENGINE: compose_cold.COMBINED_TRANSFORM}):
        trial = outdoor_io.evidence(data, ENGINE)
    profiles = data['cpuLeaves']
    game = data['reload']
    require(len(profiles) == 4 and len(game['soak']) == 5, 'missing CPU windows')
    interval = profiles[0]['interval']
    require(type(interval) is int and 100 <= interval <= 2000, 'invalid sampling interval')
    windows = []
    for first in (0, 2):
        pair = dict(data, reload=dict(game, soak=game['soak'][first:first+3]))
        windows.extend(lock_soak.profile_report(pair, profiles[first:first+2], interval)['windows'])
    return dict(windows=windows, io=trial['io'], ranking=coverage(profiles))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--interval', type=int, default=733)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.interval)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    for window in evidence(data)['windows']:
        print(window['hits'], window['hot']['zone']['top'][:5])
