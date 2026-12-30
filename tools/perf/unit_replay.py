"""Replay measured selector order, separately from the game and JS driver."""
import argparse
import json
from pathlib import Path
from statistics import median
import subprocess

from tools.analyze.pe import require
from tools.build_client import sha
from tools.perf import unit_probe, unit_soak, unit_window

WINDOWS = ((0x65eded, 0x65ffc0, 0x65fffe), (0x66000a, 0x66000a, 0x6601ff))


def commands(wasm, data):
    summary = unit_soak.evidence(data)
    samples = data['reload']['soak']
    fixed = [pc for row in samples[1:] for pc in row['unitSample']['trace']]
    require(all(w['sample']['sampled'] == w['sample']['selected'] for w in summary['windows']),
            'fixed frame trace truncated')
    remaining = len(fixed)
    for unit,start,end in WINDOWS:
        direct, pcs = unit_window.extract(wasm, unit)
        keys = set(pcs)
        held = [pc for pc in fixed if pc in keys]
        require(held, 'missing fixed unit')
        remaining -= len(held)
        candidate = unit_window.prepend(direct, pcs, start, end)
        blob = unit_window.module(direct, candidate, pcs)
        yield unit_window, dict(wasm=blob.hex(), pcs=pcs, held=held, bench=True, source='trace',
                                start=start, end=end, addedBytes=len(candidate)-len(direct))
    require(remaining == 0, 'unrecognized fixed unit address')
    direct, pcs = unit_probe.extract(wasm)
    keys = set(pcs)
    held = samples[-1]['unitPeak']['trace']
    require(held and all(pc in keys for pc in held), 'unrecognized peak unit address')
    yield unit_probe, dict(wasm=unit_probe.module(direct, pcs).hex(), pcs=pcs, held=held,
                           bench=True, ordered=True)


def benchmark(wasm, data, processes, *, ordered=False):
    require(type(processes) is int and 1 <= processes <= 32, 'invalid process count')
    result = {}
    if ordered:
        from tools.perf.unit_order import ordered_commands
        requests = ordered_commands(wasm, data)
    else:
        requests = commands(wasm, data)
    for module, request in requests:
        cmd = ['node', str(Path(module.__file__).with_suffix('.mjs'))]
        payload = json.dumps(request)
        rows = [json.loads(subprocess.check_output(cmd, input=payload, text=True)) for _ in range(processes)]
        require(all(row['held'] == len(request['held']) and row['keys'] == len(request['pcs'])
                    for row in rows), 'unexpected unit replay')
        times = {key:median(row[key] for row in rows) for key in rows[0] if key.endswith('Ns')}
        wins = {key:sum(row[key] for row in rows) for key in ('faster','jumpFaster') if key in rows[0]}
        result[f"{min(request['pcs']):08x}"] = dict(rows=rows, median=times, wins=wins)
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    cli.add_argument('--report', type=Path, required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--processes', type=int, default=6)
    cli.add_argument('--ordered-list', action='store_true', help='train on fixed frames 1 and 2, replay 3 and 4')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    runs = benchmark(args.build/'oblivion.wasm', json.loads(args.report.read_bytes()), args.processes,
                     ordered=args.ordered_list)
    report = dict(node=subprocess.check_output(['node', '-v'], text=True).strip(),
                  source=sha(args.report), processes=args.processes, runs=runs)
    with args.output.open('x') as out:
        json.dump(report, out, indent=2, allow_nan=False)
        out.write('\n')
    for key, result in runs.items():
        print(key, result['rows'][0]['held'], result['median'], result['wins'])
