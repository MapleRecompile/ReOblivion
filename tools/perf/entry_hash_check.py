"""Build and check a private fixed-PC candidate against the original late reference."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from functools import partial
import json
import mmap
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.perf import arena_entries, entry_hash, reference_engine, zone_tail
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot_single import measured, verify_visits

BASE = 'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d'


def classify(inventory, slots, *, scoped=False):
    bounded = set(inventory['added'])
    excluded = set(inventory['excluded'])
    chosen = set(slots.values())
    require(len(chosen) == len(slots) and all(entry_hash.slot(pc) == k for k, pc in slots.items())
            and not bounded.intersection(excluded) and chosen <= bounded | excluded,
            'unexpected fixed entry inventory')
    if scoped:
        zones = {pc >> 9 for pc in chosen}
        local = sum(pc >> 9 in zones for pc in bounded - chosen)
        return dict(selected=len(chosen), tested=len(chosen & bounded),
                    untested=sorted(chosen & excluded), fallbackInZone=local,
                    outsideZones=len(bounded - chosen) - local)
    collisions = [pc for pc in bounded - chosen if entry_hash.slot(pc) in slots]
    return dict(selected=len(chosen), tested=len(chosen & bounded),
                untested=sorted(chosen & excluded), fallbackCollisions=len(collisions),
                fallbackEmpty=len(bounded) - len(chosen & bounded) - len(collisions))


def check(report):
    require(report['baseline'] == BASE and report['candidate'] != BASE and
            report['layout'] == report['candidateLayout'] and report['routeChecks'] > 0 and
            report['finalGuestFirstDiffPerPage'] == [], 'incompatible driver result')
    rows = report['results']
    require([r['budget'] for r in rows] == [1, 2, 4, 8] and rows[0]['entries'] == 8993 and
            all(r['entries']*8 == r['checks'] == r['complete']+r['traps']+r['other'] and
                not r['mismatches'] and r['complete'] > 0 for r in rows), 'incomplete entry run')
    return sum(r['checks'] for r in rows)


def include_copies(selection, report):
    pcs = [0x532438, 0x532455, 0x7305d3]
    require(selection['untested'] == pcs and report.get('fixedCopies') ==
            dict(pcs=pcs, budget=1, checks=48), 'incomplete copy differential')
    return dict(selection, tested=selection['tested']+len(pcs), untested=[])


def verify_bench(rows, candidate):
    reference = {'dynamic': (814, 1, 149774, 82251, 39099), 'direct': (121, 0, 87847, 19665, 0)}
    require([r['mode'] for r in rows] == ['dynamic', 'direct', 'direct', 'dynamic', 'dynamic', 'direct'],
            'changed process order')
    for row in rows:
        sizes = tuple(row[k] for k in ('entries', 'trapped', 'total', 'visits', 'hits'))
        require(row['baseline'] == BASE and row['candidate'] == candidate and
                sizes == reference[row['mode']] and row['pairs'] == 24 and
                0 <= row['fasterPairs'] <= row['pairs'], 'unexpected timing inventory')


def bench(base, trial):
    order = ['dynamic', 'direct', 'direct', 'dynamic', 'dynamic', 'direct']
    results = []
    for mode in order:
        raw = subprocess.check_output(['node', 'tools/perf/rank_bench.mjs', mode, base, trial],
                                      cwd=ROOT, timeout=180)
        row = json.loads(raw)
        print(mode, row['visits'], row['hits'], row['savedNs'], flush=True)
        results.append(row)
    return results


def run(limit, benchmark=False, scoped=False):
    require(not benchmark or limit == 64, 'only the reviewed 64-entry build can be timed')
    slots, counts = entry_hash.analyze(limit)
    inventory = arena_entries.select()
    selection = classify(inventory, slots, scoped=scoped)
    with TemporaryDirectory(prefix='.fixed-pc-', dir=ROOT/'build') as folder:
        base, trial = Path(folder)/'base', Path(folder)/'trial'
        # Two private source trees, one compiler job per build. Only the
        # immutable, content-keyed game shards are shared between builds.
        with ThreadPoolExecutor(max_workers=2) as pool:
            baseline = pool.submit(build_trial, base, True, reference_engine.rewrite, late_prefix=True)
            changed = pool.submit(build_trial, trial, True, partial(entry_hash.rewrite, slots=slots, scoped=scoped),
                                  late_prefix=True)
            baseline.result()
            original = measured(base, BASE)
            print('Reference verified', flush=True)
            digest = changed.result()
        candidate = measured(trial, digest['sha256'])
        verify_visits(original, candidate)
        print('Candidate verified', digest['sha256'], flush=True)
        wasm = trial/'oblivion.wasm'
        with wasm.open('rb') as file, mmap.mmap(file.fileno(), 0, access=mmap.ACCESS_READ) as data:
            spans = list(zone_tail.spans(data, b'fixed_pc_'))
        require(len(spans) == limit, 'unexpected number of emitted fixed entry functions')
        flag = '--fixed-copies' if limit == 64 else '--fixed'
        process = subprocess.run(['node', 'tools/perf/driver_entries.mjs', flag, base, trial],
                                 input=json.dumps(inventory), text=True, capture_output=True,
                                 cwd=ROOT, timeout=300)
        require(not process.returncode, 'driver differential failed '+process.stderr[-600:]+process.stdout[:600])
        report = json.loads(process.stdout)
        require(report['candidate'] == digest['sha256'], 'unexpected candidate digest')
        checks = check(report)
        if limit == 64:
            selection = include_copies(selection, report)
            checks += report['fixedCopies']['checks']
        result = dict(coverage=counts, selection=selection, baselineBytes=(base/'oblivion.wasm').stat().st_size,
                      trialBytes=wasm.stat().st_size, functionBytes=sum(end-start for start, end in spans),
                      checks=checks, report=report)
        if scoped:
            result['scoped'] = True
        if benchmark:
            result['bench'] = bench(base, trial)
            verify_bench(result['bench'], report['candidate'])
        return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--limit', type=int, default=64)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--benchmark', action='store_true')
    cli.add_argument('--scoped', action='store_true', help='probe only inside the selected zone')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    result = run(args.limit, args.benchmark, args.scoped)
    with args.output.open('x') as out:
        json.dump(result, out, indent=2)
        out.write('\n')
    print(result['selection'], result['checks'], result['trialBytes']-result['baselineBytes'])
