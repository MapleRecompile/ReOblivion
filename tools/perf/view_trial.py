"""Measure a temporary distant-terrain toggle with checked path counters."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import camera_match, ini_soak, path_phases, path_trace, path_trial


def configuration():
    # 1.0.228 has a template entry for fFarDistance but no matching
    # fFarDistance:Display registration. Never claim an override for it.
    return patch.dict(ini_soak.DISTANCE, land=('LOD', 'bDisplayLODLand', '0'))


def verify(data, phases):
    digest = path_phases.DIGEST if phases else path_trace.DIGEST
    with patch.object(path_trace, 'DIGEST', digest):
        require(path_trace.verify(data, '1') == data['pathTrial'], 'invalid path counters')
    if phases:
        require(path_phases.summarize(data['reload']['soak']) == data['pathPhases'], 'invalid phase counters')
    else:
        require('pathPhases' not in data, 'unexpected phase counters')


def compare(baseline, candidate):
    phases = 'pathPhases' in baseline
    verify(baseline, phases)
    with configuration():
        verify(candidate, phases)
    # Compare only after validating every INI read with its own preset.
    settings = dict(candidate['ini']['settings'])
    row = settings.pop('land')
    require(not row['writes'] and 0 < row['reads'] <= 32 and
            all(e.get('stored') == '1' for e in row['events']), 'ambiguous terrain override')
    with path_trial.configuration('1'):
        return camera_match.compare(baseline, dict(candidate, ini=dict(candidate['ini'], settings=settings)))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--phases', action='store_true')
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    probe = path_phases if args.phases else path_trace
    with configuration():
        data = probe.run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, '1')
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(data['pathTrial'])
