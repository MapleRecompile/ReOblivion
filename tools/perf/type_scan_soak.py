"""Measure CRT scan coverage against the same short-distance camera path."""
import argparse
import json
import os
from pathlib import Path
from statistics import median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, lock_soak, opt_soak
from tools.perf.scalar_soak import SOAK


def instrument(routes):
    def edit(path, changes):
        mime, read = routes[path]
        code = read().decode()
        for marker, extra in changes:
            require(code.count(marker) == 1, 'unexpected scan instrumentation hook ' + marker)
            code = code.replace(marker, marker + extra)
        routes[path] = (mime, lambda: code.encode())

    edit(lock_soak.RUNTIME, [('sidecarActive:!!candidate,',
                             'typeCounts:()=>[w.type_scan_count(0)>>>0,w.type_scan_count(1)>>>0],')])
    edit(SOAK, [
        ('  const locks=[];', """
  const scanRows=[];
  let scanStart=rt.typeCounts();"""),
        ('        lastLocks=totalLocks;', """
        const scanEnd=rt.typeCounts();
        scanRows.push(scanEnd.map((v,i)=>(v-scanStart[i])>>>0));
        scanStart=scanEnd;"""),
        ('lockHits:rt.lockCount(),', 'scanCounts:scanStart,scanRows:scanRows.splice(0),')
    ])


def verify(samples):
    windows = []
    require(samples[0]['scanRows'] == [], 'expected empty initial scan window')
    for before, after in zip(samples, samples[1:]):
        rows = after['scanRows']
        times = after['frameRows']
        require(len(rows) == len(times) == after['frame'] - before['frame'] > 0,
                'missing CRT frame counters')
        require(all(len(row) == 2 and all(type(n) is int and 0 <= n < 2**32 for n in row)
                    for row in rows), 'invalid CRT counts')
        totals = list(map(sum, zip(*rows)))
        require([(v + n) % 2**32 for v, n in zip(before['scanCounts'], totals)] == after['scanCounts'],
                'inconsistent CRT totals')

        def detail(i):
            return dict(frame=before['frame'] + 1 + i, us=times[i][0], hits=rows[i][0], misses=rows[i][1])

        windows.append(dict(totals=totals, medianHits=median(r[0] for r in rows),
                            busiest=detail(max(range(len(rows)), key=lambda i: sum(rows[i]))),
                            slowest=detail(max(range(len(times)), key=lambda i: times[i][0]))))
    return windows


def run(image, chrome, key, build, digest):
    base = opt_soak.instrument

    def setup(routes):
        base(routes)
        instrument(routes)

    with patch.object(opt_soak, 'instrument', setup):
        data = approach.run(image, chrome, key, build, digest, seconds=120, preset='distance')
    data['summary']['typeScan'] = verify(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--chrome', type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--sha256', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    result = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.sha256)
    with args.output.open('x') as file:
        file.write(json.dumps(result, separators=(',', ':')) + '\n')
    print(result['summary']['typeScan'])
