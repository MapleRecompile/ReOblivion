"""Measure a temporary horizon cutoff with the same path counters and approach."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import camera_match, ini_soak, path_trace, path_trial


def configuration(far):
    require(type(far) is int and 2000 <= far <= 10000, 'invalid far distance')
    return patch.dict(ini_soak.DISTANCE, land=('LOD', 'bDisplayLODLand', '0'),
                      far=('Display', 'fFarDistance', f'{far}.0000'))


def compare(baseline, candidate, far):
    require(path_trace.verify(baseline, '1') == baseline['pathTrial'], 'invalid reference')
    with configuration(far):
        require(path_trace.verify(candidate, '1') == candidate['pathTrial'], 'invalid candidate')
    # Compare only after validating every INI read with its own preset.
    settings = dict(candidate['ini']['settings'])
    for name in ('land', 'far'):
        row = settings.pop(name)
        require(not row['writes'] and 0 < row['reads'] <= 32, 'ambiguous distance override')
    with path_trial.configuration('1'):
        return camera_match.compare(baseline, dict(candidate, ini=dict(candidate['ini'], settings=settings)))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--far', type=int, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    with configuration(args.far):
        data = path_trace.run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, '1')
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(data['pathTrial'])
