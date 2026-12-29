"""Measure disposable graphics overrides with checked path counters."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import camera_match, ini_soak, path_phases, path_trace, path_trial


LIGHTING = ('canopy', 'specular', 'waterDepth')
EFFECTS = {
    'land': ('LOD', 'bDisplayLODLand', '0'),
    'canopy': ('Display', 'bDoCanopyShadowPass', '0'),
    'specular': ('Display', 'bDoSpecularPass', '0'),
    'waterDepth': ('Water', 'bUseWaterDepth', '0'),
}


def configuration(effects=('land',)):
    # 1.0.228 has a template entry for fFarDistance but no matching
    # fFarDistance:Display registration. Never claim an override for it.
    require(isinstance(effects, (list, tuple)) and effects and len(set(effects)) == len(effects)
            and set(effects) <= EFFECTS.keys(), 'invalid graphics overrides')
    return patch.dict(ini_soak.DISTANCE, {key: EFFECTS[key] for key in effects})


def verify(data, phases):
    digest = path_phases.DIGEST if phases else path_trace.DIGEST
    with patch.object(path_trace, 'DIGEST', digest):
        require(path_trace.verify(data, '1') == data['pathTrial'], 'invalid path counters')
    if phases:
        require(path_phases.summarize(data['reload']['soak']) == data['pathPhases'], 'invalid phase counters')
    else:
        require('pathPhases' not in data, 'unexpected phase counters')


def check_effects(data, effects):
    for key in effects:
        row = data['ini']['settings'][key]
        require(not row['writes'] and 0 < row['reads'] <= 32 and len(row['events']) == row['reads'] and
                all(e.get('stored') == '1' for e in row['events']), 'ambiguous override '+key)


def compare(baseline, candidate, effects=('land',)):
    phases = 'pathPhases' in baseline
    verify(baseline, phases)
    with configuration(effects):
        verify(candidate, phases)
    # Compare only after validating every INI read with its own preset.
    check_effects(candidate, effects)
    settings = {key: row for key, row in candidate['ini']['settings'].items() if key not in effects}
    with path_trial.configuration('1'):
        return camera_match.compare(baseline, dict(candidate, ini=dict(candidate['ini'], settings=settings)))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--effects', choices=tuple(EFFECTS), nargs='+', default=['land'])
    cli.add_argument('--phases', action='store_true')
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    probe = path_phases if args.phases else path_trace
    with configuration(args.effects):
        data = probe.run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, '1')
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(data['pathTrial'])
