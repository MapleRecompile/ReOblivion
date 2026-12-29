"""Run one disposable 120 s distance trial with a checked pathfinding setting."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, ini_soak, lock_soak, opt_soak


def configuration(mode):
    require(mode in ('0', '1'), 'unknown pathfinding mode')
    return patch.dict(ini_soak.DISTANCE, pathing=('PathFinding', 'bBackgroundPathing', mode))


def analyze(data, mode):
    with configuration(mode):
        require(data['soakSeconds'] == 120 and data['summary']['approach'] == approach.verify(data['reload']),
                'unexpected approach')
        stats = opt_soak.verify(data, 'distance')
        recorded = data['summary']['frames']
        require(stats == {**recorded, 'fields': tuple(recorded['fields'])}, 'inconsistent frame results')
        samples = data['reload']['soak']
        lock_soak.verify(samples, timing=True, seconds=120)
        row = data['ini']['settings']['pathing']
        require(0 < row['reads'] <= 32 and row['writes'] == 0 and
                all(e['stored'] in ('0', '1') for e in row['events']), 'ambiguous pathing reads')
        frames = []
        for prev, cur in zip(samples, samples[1:]):
            for frame, (locks, timing) in enumerate(zip(cur['locks'], cur['frameRows']), prev['frame']+1):
                us, draws, wait, park = timing
                frames.append(dict(frame=frame, locks=locks, ms=us/1000, draws=draws,
                                   waitMs=wait/1000, yieldMs=park/1000))
        return dict(background=mode, mostLocks=max(frames, key=lambda r: r['locks']),
                    slowest=max(frames, key=lambda r: r['ms']),
                    over100ms=sum(r['ms'] > 100 for r in frames), fps=stats['all']['fps'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--background', choices=('0', '1'), required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--sha256', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    with configuration(args.background):
        data = approach.run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
                            args.build, args.sha256, seconds=120, preset='distance')
    data['pathTrial'] = analyze(data, args.background)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'))
    print(data['pathTrial'])
