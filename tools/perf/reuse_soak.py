"""Measure lock eviction ages and sound ReadFile windows in the same private turn."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import lock_reuse, path_lock_sources as sources, sound_windows


def instrument(routes):
    lock_reuse.instrument(routes)
    sound_windows.instrument(routes)


def counters(samples):
    return dict(lockReuse=lock_reuse.summarize(samples), soundWindows=sound_windows.summarize(samples))


def run(image, chrome, key, build):
    with patch.multiple(sources.mix, prepare=lock_reuse.prepare, instrument=instrument, DIGEST=sources.DIGEST):
        data = sources.mix.run(image, chrome, key, build, io3=True, timer=True)
    samples = data['reload']['soak']
    data.update(lockSources=sources.summarize(samples), **counters(samples))
    return data


def evidence(data):
    require(data['mixIO3'] and data['mixTimer'], 'wrong reuse configuration')
    baseline = sources.evidence(data)
    stats = counters(data['reload']['soak'])
    require(all(data[k] == v for k, v in stats.items()), 'changed reuse counters')
    sound = stats['soundWindows']['soak']
    require(sound.get('calls', 0) > 0 and sound['enabled'] == sound['calls'], 'missing sound window')
    return dict(**stats, **baseline)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output', 'replay'):
        cli.add_argument('--'+name, type=Path)
    cli.add_argument('--from-wasm')
    args = cli.parse_args()
    options = (args.chrome, args.build, args.output, args.from_wasm)
    if args.replay:
        require(not any(options), 'replay takes no options')
        data = json.loads(args.replay.read_bytes())
    else:
        require(all(options) and not args.output.exists() and args.output.parent.is_dir(),
                'provide Chrome, build, seed and fresh output')
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
        with args.output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
    result = evidence(data)
    print(json.dumps(dict(locality=sound_windows.locality(data['reload']['soak']),
                          **{k: result[k] for k in ('lockReuse', 'soundWindows', 'timing')})))
