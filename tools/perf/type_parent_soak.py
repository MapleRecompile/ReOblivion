"""Capture only verified return sites for the busiest scan frame in each window."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import type_parents, type_scan_soak
from tools.perf.lock_soak import RUNTIME
from tools.perf.scalar_soak import SOAK


def instrument(routes, valid):
    def edit(path, changes):
        kind, read = routes[path]
        body = read().decode()
        for anchor, extra in changes:
            require(body.count(anchor) == 1, 'unexpected cast hook')
            body = body.replace(anchor, anchor + extra)
        routes[path] = (kind, lambda: body.encode())

    edit(RUNTIME, [('sidecarActive:!!candidate,', '''
    clearCast:w.cast_clear,
    castSites:()=>{
      const allowed=new Set(''' + json.dumps(sorted(valid)) + ''');
      const indexed=new Map(),other=[0,0,0];
      for(let i=0;i<''' + str(type_parents.SLOTS) + ''';i++){
        const word=w.cast_get(i);
        if(!word) break;
        const stage=Number((word>>24n)&255n),pc=Number(word&0xffffffn),n=Number(word>>32n);
        if(stage>2||!n) throw Error('invalid cast entry');
        if(!allowed.has(pc)) {other[stage]+=n; continue;}
        if(!indexed.has(pc)) indexed.set(pc,[pc,0,0,0]);
        indexed.get(pc)[stage+1]+=n;
      }
      return {other,rows:[...indexed.values()],dropped:Number(w.cast_get(''' +
                     str(type_parents.SLOTS) + '''))};
    },''')])
    edit(SOAK, [
        ('  let scanStart=rt.typeCounts();', '\n  let castPeak=null;\n  rt.clearCast();'),
        ('        scanStart=scanEnd;', '''
        const compared=scanRows.at(-1)[0]+scanRows.at(-1)[1];
        if(!castPeak||castPeak.compared<compared) castPeak={frame,compared,...rt.castSites()};
        rt.clearCast();'''),
        ('scanRows:scanRows.splice(0),', 'castPeak,'),
        ('          frameRows=[];', '\n          castPeak=null;')
    ])


def verify(samples, valid):
    windows = type_scan_soak.verify(samples)
    result = []
    require(samples[0]['castPeak'] is None, 'expected no initial peak')
    for window, sample in zip(windows, samples[1:]):
        peak = sample['castPeak']
        require(peak['frame'] == window['busiest']['frame'] and
                peak['compared'] == window['busiest']['hits'] + window['busiest']['misses'],
                'wrong cast peak')
        rows = peak['rows']
        require(len({row[0] for row in rows}) == len(rows) and peak['dropped'] == 0 and
                len(peak['other']) == 3 and all(len(row) == 4 and row[0] in valid for row in rows),
                'unexpected cast return or lost entries')
        values = [peak['other']] + [row[1:] for row in rows]
        require(all(type(v) is int and v >= 0 for row in values for v in row), 'bad cast count')
        calls, first, second = map(sum, zip(*values))
        require(first + second == peak['compared'], 'incomplete cast counts')
        result.append(dict(frame=peak['frame'], calls=calls, first=first, second=second,
                           other=peak['other'], top=sorted(rows, key=lambda r: -sum(r[2:]))[:8]))
    return result


def run(image, chrome, key, build, digest):
    valid = type_parents.callers()
    base = type_scan_soak.instrument

    def setup(routes):
        base(routes)
        instrument(routes, valid)

    with patch.object(type_scan_soak, 'instrument', setup):
        result = type_scan_soak.run(image, chrome, key, build, digest)
    result['summary']['castSites'] = verify(result['reload']['soak'], valid)
    return result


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
    print(result['summary']['castSites'][-1])
