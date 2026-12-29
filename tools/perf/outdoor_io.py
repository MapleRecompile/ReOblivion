"""Time a seeded 1080p walk with the play page's three-wide balanced audio reader."""
import argparse
from functools import partial
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf import frame_budget, outdoor_engine, path_clock, path_resume, path_trial, quick_soak, stability


def traffic(game):
    """Check final, drained counters and separate preparation from turn checkpoints."""
    exterior.check_balanced_worker(game, 'balanced-audio', persistent=True)
    exterior.check_resident(game, True)
    samples = game['soak']
    last = game['assets']
    require(len(samples) == 5 and samples[0]['frame'] == 0, 'missing receipt checkpoints')

    def counters(s):
        pace = s['pace']
        worker = s['ioWorker']
        row = dict(received=s['received'], requested=pace['requested'], arrived=pace['arrived'],
                   browser=pace['cachedBytes'], disk=pace['disk']['bytes'],
                   overlapped=s['readWindow']['overlapped'], reads=s['resident']['reads'])
        require(all(type(n) is int and n >= 0 for n in row.values()) and
                worker['transferred'] == row['received'] and worker['errors'] == 0 and
                s['readWindow']['width'] == 3 and pace['profile'] == 'balanced-audio' and
                pace['requestPeak100ms'] <= 262144 and pace['requestPeak1s'] <= 2097152,
                'invalid page checkpoint')
        return row

    rows = []
    for sample in samples:
        row = counters(sample['pageIO'])
        require(row['received'] == sample['received'], 'checkpoint receipt mismatch')
        rows.append(row)
    rows.append(counters(last))
    deltas = []
    for i, (a, b) in enumerate(zip(rows, rows[1:])):
        diff = {k: b[k]-a[k] for k in b}
        require(min(diff.values()) >= 0, 'counters reversed')
        if i < 4:
            require(diff['received'] == samples[i+1]['demand']['received'], 'frame receipts disagree')
        deltas.append(diff)
    # The page Worker only publishes its network snapshot on each response.
    # A request already in flight at a checkpoint may finish in a later window.
    return dict(start=rows[0], windows=deltas[:4], drain=deltas[4], total=rows[-1],
                peaks={k: v for k, v in last['pace'].items() if 'Peak' in k})


def evidence(data, engine=None):
    if engine:
        return dict(**outdoor_engine.verify(data, engine), io=traffic(data['reload']))
    clock = path_clock.evidence(data)
    with path_resume.lighting(True), path_trial.configuration('1'):
        timing = stability.analyze(data)
    return dict(clock=clock, timing=timing, io=traffic(data['reload']),
                budget=frame_budget.budget(data['reload']['soak']))


def run(image, chrome, key, build, engine=None):
    paced = partial(quick_soak.check, audio_window=True)
    if engine:
        with patch.object(quick_soak, 'check', paced):
            return outdoor_engine.run(image, chrome, key, build, engine)
    browser = exterior.check_browser
    scripts = []

    def launch(*args, **kwargs):
        scripts.append(outdoor_engine.freeze(kwargs['routes']))
        return browser(*args, **kwargs)

    with patch.object(quick_soak, 'check', paced), patch.object(exterior, 'check_browser', launch):
        data = path_clock.run(image, chrome, key, build, combined=True)
    data['hostDigest'], = scripts
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES,
                     help='measure the specified engine without the game-hour probe')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.engine)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(evidence(data, args.engine))
