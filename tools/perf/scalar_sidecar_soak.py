"""Alternate adaptive JS and Wasm scalar batches in one seeded outdoor run."""
import argparse
from contextlib import ExitStack
import hashlib
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf import quick_soak, scalar_sidecar
from tools.perf.play_compact import COMPACT, SIDECAR, player_env
from tools.perf.scalar_soak import BUILD, SAVE, SOAK, STACK

SEED = quick_soak.seed


def instrument(routes, trial, seconds, reverse, alternate=False):
    def edit(path, changes):
        mime, read = routes[path]
        code = read().decode()
        for old, new in changes:
            require(code.count(old) == 1, 'stale sidecar marker ' + old)
            code = code.replace(old, new)
        routes[path] = (mime, lambda: code.encode())

    for name in ('runtime', 'startup', 'locals'):
        path = '/web/host/' + name + '.mjs'
        routes[path] = (routes[path][0], (trial / path[1:]).read_bytes)
    # Preserve the menu watcher's ordinary run() for Continue. The sidecar
    # must import the real function, not a Wasm-to-JS-to-Wasm trampoline.
    edit('/web/host/runtime.mjs', [
        ('memory:w.memory,run:w.run,advance', 'memory:w.memory,run:w.sidecarRun,advance'),
        ('sidecarActive:!!candidate,',
         '''sidecarActive:!!candidate,
    sidecarCalls:()=>[0,1,2,3,4].reduce((n,i)=>n+Number(candidate.stats(i)),0),'''),
    ])
    edit(SAVE, [
        ('const rt=createRuntime(route.driver,', 'route.driver.sidecarRun=w.run;\n    const rt=createRuntime(route.driver,'),
        ('pair:config.pairedSoak?{driver:route.driver,w,reverse:config.reversePair}:undefined',
         'pair:{driver:route.driver,w,reverse:' + json.dumps(reverse) + '}'),
    ])
    SEED(routes, seconds, True)
    # Preserve the shipped 2,048-turn cadence and cooldown across frames.
    # Both branches know the current attempt count before invoking Present.
    edit(SOAK, [
        ("typeof w.run_prefix!=='function' || typeof w.run!=='function' || w.run===w.run_prefix",
         "typeof w.run!=='function' || w.run_prefix!==undefined"),
        ('two distinct Wasm kernels required', 'expected a single Wasm kernel'),
        ('const kernels={A:w.run_prefix,B:w.run};', 'const kernels={A:false,B:true};'),
        ('driver.run=n=>{entries++;return run(n);};', 'driver.run=w.run;'),
        ('    record(ms,draws,wait,parked) {',
         '''    enabled:()=>run,
    record(ms,draws,wait,parked,completed) {
      entries=completed;'''),
        ('const polls=batchPoll(rt);', '''if (!rt.sidecarActive) throw Error('inactive scalar sidecar');
  const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});
  const initialIdle=rt.idleTurns();
  let previousEntries=0;'''),
        ('trial?.record(at-previous,programs,waitMs,parked);',
         '''if (swapped) throw Error('multiple Presents in a batch');
    const entries=pollTurns+polls.count-(rt.idleTurns()-initialIdle);
    trial.record(at-previous,programs,waitMs,parked,entries-previousEntries);
    previousEntries=entries;'''),
        ('      i+=polls.count-1;', '''      i+=polls.count-1;
      if (swapped && pollTurns-(rt.idleTurns()-initialIdle)!==previousEntries)
        throw Error('batch did not end on Present');'''),
        ("return {mode:'poll',pollCalls,pollTurns,frame,",
         "return {mode:'poll',pollCalls,pollTurns,idle:rt.idleTurns()-initialIdle,sideCalls:rt.sidecarCalls(),frame,"),
    ])
    # Only the JS controller selects A/B. The single entry engine does
    # not contain the second guest kernel required by paired-build trials.
    if alternate:
        quick_soak.switch_order(routes)


def summarize(samples, reverse, alternate=False):
    if alternate:
        stats = dict(orders=quick_soak.order_summaries(samples, reverse))
    else:
        exterior.check_pairs(samples, 'BAABABBA' if reverse else 'ABBABAAB')
        stats = dict(paired=exterior.pair_summary(samples))
    windows = []
    for previous, current in zip(samples, samples[1:]):
        side = current['sideCalls'] - previous['sideCalls']
        entries = current['pollTurns'] - previous['pollTurns'] - current['idle'] + previous['idle']
        rows = current['paired']['rows']
        pattern = current['paired']['pattern']
        eligible = sum(row[1] for i, row in enumerate(rows) if pattern[i % 8] == 'B')
        require(0 < side <= eligible < entries and entries == sum(row[1] for row in rows),
                'missing or inconsistent sidecar entries')
        windows.append(dict(sideCalls=side, candidateEntries=eligible,
                            paired=exterior.pair_summary([samples[0], current])))
    return dict(A='adaptive JS', B='adaptive Wasm sidecar', windows=windows, **stats)


def run(image, chrome, key, seconds, reverse, compact=False):
    alternate = compact and seconds in (60, 120)
    with ExitStack() as session:
        trial = Path(session.enter_context(TemporaryDirectory()))
        binary = scalar_sidecar.prepare(trial)
        digest = hashlib.sha256(binary).hexdigest()
        require(digest == SIDECAR, 'unverified scalar sidecar')
        if compact:
            env = session.enter_context(player_env())
            build = Path(env['REOBLIVION_PLAY_DISPATCH'])
            expected = COMPACT
        else:
            build, expected = BUILD, STACK
        require(exterior.digest(build / 'oblivion.wasm') == expected, 'wrong single-entry engine')
        with patch.object(quick_soak, 'seed', lambda routes, *_: instrument(routes, trial, seconds, reverse, alternate)):
            result = quick_soak.check(image, chrome, key, build, '1920x1080', seconds, True)
        require(result['reload']['wasmSha256'] == expected, 'wrong reported engine')
    result['sidecar'] = summarize(result['reload']['soak'], reverse, alternate)
    result['sidecar'].update(bytes=len(binary), sha256=digest)
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--chrome', type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--reverse-pair', action='store_true')
    cli.add_argument('--compact', action='store_true', help='private compact build, alternate orders at 60/120 s')
    cli.add_argument('--soak', type=int, choices=(30, 60, 90, 120), default=30)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'provide a fresh report path')
    result = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
                 args.soak, args.reverse_pair, args.compact)
    with args.output.open('x') as out:
        out.write(json.dumps(result) + '\n')
    print(json.dumps(result['sidecar']))
