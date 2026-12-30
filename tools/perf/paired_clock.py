"""Record frame-aligned game Worker CPU during a switchable engine or lock trial."""
import argparse
import json
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import cold_map, compose_check, linked_setter_soak, locked_pair, object_chain, pinned_lock, pump_clock, source_edges, store_pair

ENGINES = {'cold-map': cold_map.CANDIDATE, 'source-fixed': source_edges.CANDIDATE, 'compose': compose_check.CANDIDATE,
           'store-pair': store_pair.CANDIDATE,
           'direct-region': '2dcf10909a392722dd8c5914e7a7f15124c6add0dea717547dd5917d28b7f955',
           'object-chain': object_chain.CANDIDATE, 'pinned': pinned_lock.LEAN_COLD, linked_setter_soak.MODE: linked_setter_soak.CANDIDATE}


def summarize(samples, clock):
    frames = clock['frames']
    require(clock['fields'] == ['wallUs', 'cpuUs'] and not clock['parks'] and
            len(frames) == samples[-1]['frame'] and samples[0]['frame'] == 0 and
            all(len(pair) == 2 and all(type(x) is int and x >= 0 for x in pair) for pair in frames),
            'unexpected clock dimensions')
    result = {}
    for before, after in zip(samples, samples[1:]):
        pair = after['paired']
        pattern = pair['pattern']
        require(pattern in ('ABBABAAB', 'BAABABBA') and pattern not in result, 'unexpected order')
        window = frames[before['frame']:after['frame']]
        rows = pair['rows']
        require(len(rows) == len(window) >= 40, 'missing frame samples')
        error = max(abs(row[0]-wall) for row, (wall, _) in zip(rows, window))
        require(error <= 1000 and all(wall > 0 for wall, _ in window), 'misaligned clocks')
        end = len(rows)//8*8
        costs = {name: [] for name in 'AB'}
        saved = []
        for start in range(32, end, 8):
            delta = 0
            for name, (_, cpu) in zip(pattern, window[start:start+8]):
                costs[name].append(cpu)
                delta += cpu if name == 'A' else -cpu
            saved.append(delta/4000)
        result[pattern] = dict(groups=len(saved), bFaster=sum(n > 0 for n in saved),
                               medianSavedMs=median(saved), maxDifferenceUs=error,
                               **{name:dict(cpuMs=mean(times)/1000, medianMs=median(times)/1000,
                                            overBudget=sum(x*60 > 1000000 for x in times))
                                  for name, times in costs.items()})
    require(len(result) == 2, 'need both orders')
    return result


def evidence(data):
    game = data['reload']
    require(data['probe'] in ENGINES and game['wasmSha256'] == ENGINES[data['probe']] and
            data['preset'] == 'distance' and data['probeModes'] == dict(A='off', B='on'),
            'unexpected paired run')
    samples = game['soak']
    if data['probe'] == 'pinned':
        require(data['sidecarSha256'] == pinned_lock.DIGEST and data['pinModes'] == data['probeModes']
                and data['lockModes'] == 'on', 'wrong pinned lock helper')
        result = pinned_lock.verify(samples)
    elif data['probe'] == linked_setter_soak.MODE:
        result = linked_setter_soak.verify(samples, data['probe'])
    else:
        result = locked_pair.verify(samples, data['probe'])
    require(all(data['summary'][key] == value for key, value in result.items()), 'changed paired report')
    cpu = summarize(samples, data['pairClock'])
    for key, item in cpu.items():
        require(item['groups'] == result['orders'][key]['groups'], 'unmatched timing groups')
    return dict(cpu=cpu, **result)


def capture(image, chrome, key, build, mode='source-fixed'):
    module = pinned_lock if mode == 'pinned' else locked_pair
    setup = linked_setter_soak.install if mode == linked_setter_soak.MODE else module.install

    def run(launcher, prefix):
        def install(routes, *args, **kwargs):
            setup(routes, *args, **kwargs)
            pump_clock.mark_frames(routes, prefix)
        with patch.object(module, 'install', install):
            if mode == 'pinned':
                data = pinned_lock.run(image, launcher, key, build)
                data.update(probe=mode, probeModes=data['pinModes'].copy())
                return data
            verify = linked_setter_soak.verify if mode == linked_setter_soak.MODE else locked_pair.verify
            with patch.object(locked_pair, 'verify', verify):
                return locked_pair.run(image, launcher, key, build, ENGINES[mode], mode, distance=True)

    result, record = pump_clock.trace_run(chrome, run)
    samples = result['reload']['soak']
    # The clock labels are contiguous because only Present boundaries were marked.
    result['pairClock'] = pump_clock.compact([dict(frame=samples[-1]['frame'])], record['marks'])
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, required=True, type=Path)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--mode', choices=ENGINES, default='source-fixed')
    args = cli.parse_args()
    if args.output.exists() or not args.output.parent.is_dir():
        cli.error('fresh output required')
    data = capture(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.mode)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
        out.write('\n')
    print(evidence(data)['cpu'])
