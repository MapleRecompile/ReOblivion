"""Pair ordinary and adaptive JS poll loops on the same stack-single engine."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf.scalar_batch import ROOT, prepare

STACK = 'd8300c31d25649b5425a759a1aaa6086d89ab307fa9ce464c9de91ad1e7a110e'
BUILD = ROOT / 'build/fps-stack-single/candidate'
SOAK = '/tests/host/exterior_soak.mjs'
SAVE = '/tests/host/save_scene.mjs'
NORMAL = exterior.poll_soak_routes

# Keep i in original poll turns, including the first check after turn zero.
# A Present can change the selected mode inside the call, so capture B first.
POLL = '''const candidate=trial.batch();
      let stop;
      if (candidate && !skip) {
        const limit=2048-(i+2047)%2048;
        stop=rt.pollBatch(limit,65536,progress);
        if (!(progress.count>=1 && progress.count<=limit)) throw Error('poll batch crossed yield boundary');
        i+=progress.count-1;
        bursts++;
        batchCalls++;
        batchTurns+=progress.count;
      } else stop=rt.poll(65536);
      if (!(i%2048)) {
        if (candidate && fullWindow) {
          if (skip) skip--;
          else if (bursts>1024) skip=7;
        }
        bursts=0;
        fullWindow=true;
      }
      if (!candidate) fullWindow=false;
      if (swapped) {
        batchRows.push([batchCalls,batchTurns]);
        batchCalls=batchTurns=0;
      }'''


def instrument(routes, reverse=False):
    with TemporaryDirectory() as tmp:
        prepare(Path(tmp), charge=True)
        for name in ('startup', 'scheduler', 'runtime'):
            path = '/web/host/' + name + '.mjs'
            data = (Path(tmp) / path[1:]).read_bytes()
            routes[path] = (routes[path][0], lambda data=data: data)
    NORMAL(routes)  # Retain the full Present event and its return assertions.

    def edit(path, changes):
        mime, read = routes[path]
        source = read().decode()
        for old, new in changes:
            require(source.count(old) == 1, 'stale scalar soak marker ' + old)
            source = source.replace(old, new)
        routes[path] = (mime, lambda: source.encode())

    edit(SAVE, [('pair:config.pairedSoak?{driver:route.driver,w,reverse:config.reversePair}:undefined',
                 'pair:{driver:route.driver,w,reverse:' + json.dumps(reverse) + '}')])
    edit(SOAK, [
        ("typeof w.run_prefix!=='function' || typeof w.run!=='function' || w.run===w.run_prefix",
         "typeof w.run!=='function' || w.run_prefix!==undefined"),
        ('two distinct Wasm kernels required', 'expected single Wasm kernel'),
        ('const kernels={A:w.run_prefix,B:w.run};', 'const kernels={A:false,B:true};'),
        ('return run(n);', 'return w.run(n);'),
        ('    record(ms,draws,wait,parked) {', '    batch:()=>run,\n    record(ms,draws,wait,parked) {'),
        ('  const trial=pair &&', '''  const progress={};
  let skip=0,bursts=0,fullWindow=false,batchCalls=0,batchTurns=0,batchRows=[];
  const trial=pair &&'''),
        ('const stop=rt.poll(65536);', POLL),
        ('const paired=trial?.take();', '''const paired=trial.take();
          paired.batchRows=batchRows;
          batchRows=[];'''),
        ('    at=performance.now();', """    if (swapped) throw Error('two Presents in one batch');
    at=performance.now();"""),
    ])


def summarize(samples, reverse=False):
    pattern = 'BAABABBA' if reverse else 'ABBABAAB'
    exterior.check_pairs(samples, pattern)
    windows = []
    for sample in samples[1:]:
        pair = sample['paired']
        require(len(pair['batchRows']) == len(pair['rows']), 'missing batch accounting')
        total = calls = turns = 0
        for i, (row, (n, k)) in enumerate(zip(pair['rows'], pair['batchRows'])):
            require(type(n) is int and type(k) is int and 0 <= n <= k <= 2048*n,
                    'invalid batch accounting')
            if pattern[i % 8] == 'A':
                require(k == 0, 'batch on control frame')
            else:
                total += row[1]
                calls += n
                turns += k
        require(turns > calls > 0, 'no batched scalar calls')
        windows.append(dict(candidateEntries=total, batchCalls=calls, batchTurns=turns,
                            paired=exterior.pair_summary([samples[0], sample])))
    return dict(pattern=pattern, A='poll', B='adaptive pollBatch', windows=windows,
                paired=exterior.pair_summary(samples))


def run(image, chrome, key, build=BUILD, reverse=False, seconds=60):
    require(exterior.digest(build/'oblivion.wasm') == STACK, 'expected stack-single build')
    require(seconds in (30, 60, 90, 120), 'invalid duration')
    with patch.object(exterior, 'poll_soak_routes', lambda routes: instrument(routes, reverse)):
        result = exterior.check(image, chrome, key, dispatch=build, soak=seconds, poll_soak=True,
                                frame_io=True, resolution='1920x1080')
    data = result['reload']
    require(data['wasmSha256'] == STACK and data['resolution'] == '1920x1080', 'unexpected engine or resolution')
    result['scalarBatch'] = summarize(data['soak'], reverse)
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, default=BUILD)
    cli.add_argument('--chrome', type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--reverse-pair', action='store_true')
    cli.add_argument('--soak-seconds', type=int, default=60)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'provide a fresh report path')
    result = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
                 args.build, args.reverse_pair, args.soak_seconds)
    with args.output.open('x') as out:
        out.write(json.dumps(result)+'\n')
    print(json.dumps(result['scalarBatch']))
