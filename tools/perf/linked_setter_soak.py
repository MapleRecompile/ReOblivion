"""Private same-instance timing and per-frame list counters for linked_setter."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import locked_pair as pair

INSTALL, VERIFY = pair.install, pair.verify
MODE = 'linked-setter'
CANDIDATE = '6e0e159820b071ceb7785310753de1a887a5084fe8523dbe4e7fcde5254ead49'


def install(routes, host, mode, *, distance=False):
    require(mode == MODE, 'wrong linked setter trial')
    INSTALL(routes, host, 'source-fixed', distance=distance)
    for path, key, replacement in [
        (pair.lock_soak.RUNTIME, 'routeSelect:w.route_select,',
         'routeSelect:w.route_select,linked:()=>[w.linked_attempts()>>>0,w.linked_hits()>>>0,w.linked_nodes()>>>0],'),
        (pair.SOAK, 'hits:rt.routeCount(),misses:0}', 'hits:rt.routeCount(),misses:0,detail:rt.linked()}')]:
        kind, read = routes[path]
        body = read().decode()
        require(body.count(key) == 1, 'unexpected paired counter hook')
        routes[path] = kind, lambda text=body.replace(key, replacement): text.encode()


def verify(samples, mode):
    require(mode == MODE, 'wrong linked setter trial')
    basic = [samples[0]] + [dict(s, probes=[p[:2] for p in s['probes']]) for s in samples[1:]]
    report = VERIFY(basic, 'source-fixed')
    for before, after in zip(samples, samples[1:]):
        key, _, end = pair.plane_soak.check_paired(before, after, *pair.plane_soak.fixed_batches(before, after))
        attempts = hits = nodes = 0
        for i, row in enumerate(after['probes']):
            require(len(row) == 5 and all(type(v) is int and 0 <= v < 2**32 for v in row),
                    'invalid linked setter counters')
            runs, _, calls, done, count = row
            require(done <= calls and done <= count <= 32*done and
                    5*count+calls-done <= 65536*runs, 'impossible linked setter counts')
            if 32 <= i < end:
                attempts += calls
                hits += done
                nodes += count
        window = report['probeCoverage'][key]
        require(attempts > 0, 'linked setter was never reached')
        window.update(attempts=attempts, merged=hits, nodes=nodes, nodesPerFrame=nodes/window['frames'],
                      nodesPerMerge=nodes/hits if hits else None)
    return report


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--sha256', required=True)
    cli.add_argument('--short-distance', action='store_true')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    with patch.multiple(pair, install=install, verify=verify):
        data = pair.run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
                        args.sha256, MODE, distance=args.short_distance)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps(data['summary']['probeCoverage']))
