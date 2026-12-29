"""Compare the seven-path driver to the scan and cold engines before timing."""
import argparse
import json
from pathlib import Path
import subprocess

from tools.analyze.pe import REPORT, ROOT, require
from tools.perf import arena_entries, cold_spike, compose_cold, lean_engine, spike_entries
from tools.perf.play_compact import SCAN
from tools.perf.zone_dot_single import measured, verify_visits


SPECIAL = ('type_miss', 'type_scan', 'state_parent', 'lod_math', 'bitmap_wrappers', 'lookup_match')


def compare(reference, cold, lean_cold, trial, lean_trial):
    full = measured(trial, compose_cold.COMBINED_TRANSFORM)
    verify_visits(measured(cold, cold_spike.COLD), full)
    verify_visits(measured(lean_cold, lean_engine.LEAN_COLD),
                  measured(lean_trial, compose_cold.LEAN_COMBINED_TRANSFORM))
    measured(reference, SCAN)

    def run(name, base=reference, *, args=(), flags=(), data=None, engine=trial):
        return json.loads(subprocess.check_output(
            ['node', 'tools/perf/'+name+'.mjs', *flags, base, engine, *args], cwd=ROOT, text=True,
            input=json.dumps(data) if data is not None else None, timeout=300))

    hot = run('driver_entries', data=arena_entries.select())
    general = run('optimized_entries')
    inventory = spike_entries.select(REPORT/'spike-blocks-d9d2d7b2943e-128.json', 8, two=True, scan=True)
    spike = run('spike_entries', args=['--branches'], data=inventory)
    traps = run('cold_traps')
    result = dict(hot=hot, cold=general, spike=spike, traps=traps)
    for key in SPECIAL:
        flags = [] if key in ('bitmap_wrappers', 'lookup_match') else ['--release']
        result[key] = run(key, cold, flags=flags)
    for key, item in result.items():
        require(item['candidate'] == compose_cold.COMBINED_TRANSFORM and
                item['baseline'] == (cold_spike.COLD if key in SPECIAL else SCAN), 'wrong comparison engine')
    result['compose'] = dict(baseline=lean_engine.LEAN_COLD, candidate=compose_cold.LEAN_COMBINED_TRANSFORM,
                             **run('compose_check', lean_cold, flags=['--fixed'], engine=lean_trial,
                                   args=[compose_cold.LEAN_COMBINED_TRANSFORM]))
    require(result['compose']['checks'] == 1974 and result['compose']['guestBytes'] == 1 << 30,
            'incomplete transform comparison')
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('reference', 'cold', 'lean-cold', 'trial', 'lean-trial', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    report = compare(args.reference, args.cold, args.lean_cold, args.trial, args.lean_trial)
    with args.output.open('x') as out:
        json.dump(report, out, indent=2, allow_nan=False)
        out.write('\n')
    print('Verified', ', '.join(report))
