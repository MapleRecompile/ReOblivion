"""Compare a guarded NiTransform candidate with the pinned full reference engine."""
import argparse
import json
from pathlib import Path
import subprocess

from tools.analyze.pe import ROOT, require
from tools.perf import arena_entries, entry_hash_check
from tools.perf.zone_dot_single import measured, verify_visits

CANDIDATE = '74bf76f979dbecc9574ec44fbe2d221ae9ce0f00493a704798d556a0665b940f'


def validate(general, focused):
    count = entry_hash_check.check(general)
    require(general['candidate'] == CANDIDATE and count == 100360 and
            general['routeChecks'] == 88 and general['routeCount'] == count+88,
            'incomplete general comparison')
    require(focused == dict(checks=3948, enabled=1974, hits=528, attempts=1692, guards=36,
                            short=1128, guestBytes=1 << 30), 'incomplete transform coverage')


def compare(reference, trial):
    verify_visits(measured(reference, entry_hash_check.BASE), measured(trial, CANDIDATE))
    general = json.loads(subprocess.check_output(
        ['node', 'tools/perf/driver_entries.mjs', '--route', reference, trial],
        input=json.dumps(arena_entries.select()), cwd=ROOT, text=True, timeout=300))
    focused = json.loads(subprocess.check_output(
        ['node', 'tools/perf/compose_check.mjs', reference, trial], cwd=ROOT, timeout=180))
    validate(general, focused)
    return dict(general=general, focused=focused,
                bytesAdded=(trial/'oblivion.wasm').stat().st_size-(reference/'oblivion.wasm').stat().st_size)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for key in ('reference', 'trial', 'output'):
        cli.add_argument('--'+key, type=Path, required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    result = compare(args.reference, args.trial)
    with args.output.open('x') as out:
        json.dump(result, out, indent=2)
        out.write('\n')
    print(result['focused'], result['bytesAdded'])
