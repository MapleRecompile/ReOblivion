"""Time path submission and search lock intervals in a disposable distance run."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import sys
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, lock_cache, lock_sites, path_trace, path_trial, plane_soak
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = '5d9cd78a03ed25e48d8baff8e04d4de1086fbf1c71a0295d081cb727474e0b0b'
CODE = """
IMPORT(pathMark) void pathMark(U,U,Counter,Counter);
static volatile Counter GLOBAL lookups;
EXPOSE(pathLookups) Counter pathLookups(void) { return lookups; }
// Classify before lock_fast or advance can overwrite the stack mirror.
// 401010 tail jumps. 401020 pushes ECX and calls, so its parent is at +8.
static inline U boundary(U p) {
    if (p!=enter && p!=leave) return 0;
    U a=load(regs+16);
    if (a<65536 || bytes<12 || a>bytes-12) return 0;
    U lock=load(guest+a+4);
    if (lock!=0xae5180 && lock!=0xae4f80) return 0;
    U target=load(guest+a),parent=load(guest+a+8);
    if (p==enter) {
        if (lock==0xae5180 && target==0x497b2a && parent==0x66d46a) return 1;
        if (lock==0xae4f80 && target==0x669f9d) return 3;
    } else if (target==0x401027) {
        if (lock==0xae5180 && parent==0x66d67c) return 2;
        if (lock==0xae4f80 && parent==0x66a142) return 4;
    }
    return 0;
}
"""


def extend(source):
    source = path_trace.extend(source)
    for old, new in [
        ('static inline U lock_fast(', CODE+'static inline U lock_fast('),
        ('        U p=load(regs+32);', '        U p=load(regs+32),mark=boundary(p);'),
        ('hit:\n    addr+=guest;', '''hit:
    if (!exiting && addr==0xad5b00 && target==0x41cd8e) lookups++;
    addr+=guest;'''),
        ('        site=load(last);\n        completed=n+1;', '''        if (mark) pathMark(mark,thread,lock_enters+lock_leaves,lookups);
        site=load(last);\n        completed=n+1;''')]:
        require(source.count(old) == 1, 'unexpected path phase hook '+old)
        source = source.replace(old, new)
    return source


def prepare(host):
    baseline = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected phase helper')
    change(host, 'runtime', [
        (base64.b64encode(baseline).decode(), base64.b64encode(raw).decode()),
        ('  function advance(thread,pc)', '''  const pathEvents=[];
  function pathMark(kind,thread,hits,lookups) {
    pathEvents.push([performance.now(),kind,thread,Number(hits),Number(lookups)]);
  }
  function advance(thread,pc)'''),
        ('run:w.run,advance,', 'run:w.run,advance,pathMark,'),
        ('lockBatch,lockCount,', '''lockBatch,lockCount,paths:()=>[candidate.paths(0)>>>0,candidate.paths(1)>>>0],
    pathEvents,pathLookups:()=>Number(candidate.pathLookups()),''')])
    return raw


def instrument(routes):
    path_trace.instrument(routes)
    mime, read = routes[SOAK]
    source = read().decode()
    for old, new in [
        ('  let priorPaths=rt.paths();', '''  let priorPaths=rt.paths(),priorLookups=rt.pathLookups();
  const phases=[];
  rt.pathEvents.length=0;'''),
        ('    priorWait=waitUs;', '''    priorWait=waitUs;
    const lookups=rt.pathLookups();
    if (rt.pathEvents.length) {
      const marks=rt.pathEvents.splice(0).map(([t,k,id,h,l])=>
        [Math.round((t-previous)*1000),k,id,h-lastLocks,l-priorLookups]);
      phases.push([frame,lookups-priorLookups,marks]);
    }
    priorLookups=lookups;'''),
        ('paths:priorPaths,', 'phases:phases.splice(0),paths:priorPaths,')]:
        require(source.count(old) == 1, 'unexpected phase hook')
        source = source.replace(old, new)
    routes[SOAK] = mime, lambda: source.encode()


def summarize(samples):
    """Partition marked frames by wall time. Search takes priority if nested."""
    require(not samples[0]['phases'], 'unexpected warmup marks')
    active = {}
    rows = []
    for before, after in zip(samples, samples[1:]):
        searches = {frame: [main, other] for frame, main, other in after['pathRows']}
        last = before['frame']
        for frame, lookups, marks in after['phases']:
            require(type(frame) is int and last < frame <= after['frame'] and marks, 'invalid phase frame')
            last = frame
            i = frame-before['frame']-1
            us, hits = after['frameRows'][i][0], after['locks'][i]
            parts = {key: [0, 0, 0] for key in ('before', 'submit', 'search', 'outside')}
            prior = [0, 0, 0]
            starts = [0, 0]
            submits = 0
            require(all(len(m) == 5 and m[1] in (1, 2, 3, 4) for m in marks), 'invalid mark')
            began = bool(active)
            for t, kind, thread, h, l in [*marks, [us, 0, 0, hits, lookups]]:
                point = [t, h, l]
                delta = [a-b for a, b in zip(point, prior)]
                require(all(type(x) is int for x in [*point, kind, thread]) and min(delta) >= 0 and
                        delta[2] <= delta[1], 'invalid phase deltas')
                key = ('search' if 3 in active else 'submit' if 1 in active else
                       'outside' if began else 'before')
                parts[key] = [a+b for a, b in zip(parts[key], delta)]
                prior = point
                if not kind:
                    require(not thread and point == [us, hits, lookups], 'invalid frame end')
                    continue
                require(1 <= kind <= 4 and thread > 0, 'unknown boundary')
                began = True
                if kind % 2:
                    require(kind not in active, 'overlapping lock owners')
                    active[kind] = thread
                    if kind == 3:
                        starts[thread != 1] += 1
                    else:
                        submits += 1
                else:
                    require(active.pop(kind-1, None) == thread, 'unmatched release')
            require(starts == searches.pop(frame, [0, 0]), 'search census mismatch')
            rows.append(dict(frame=frame, us=us, locks=hits, submits=submits, starts=starts, parts=parts))
        require(not searches, 'missing search marks')
    require(not active and any(sum(row['starts']) for row in rows), 'incomplete path trace')
    return dict(markedFrames=len(rows), mostLocks=max(rows, key=lambda row: row['locks']),
                firstSearch=next(row for row in rows if sum(row['starts'])))


def run(image, chrome, key, build, mode):
    launch = plane_soak.inline_run

    def measured(image, chrome, key, build, digest, name, setup, *, module, seconds):
        require(module is lock_cache and digest == LEAN_COLD, 'unexpected baseline')
        def probe(routes, host):
            setup(routes, host)
            instrument(routes)
        return launch(image, chrome, key, build, digest, name, probe,
                      module=sys.modules[__name__], seconds=seconds)

    with path_trial.configuration(mode), patch.object(plane_soak, 'inline_run', measured):
        data = approach.run(image, chrome, key, build, LEAN_COLD, seconds=120, preset='distance')
    with patch.object(path_trace, 'DIGEST', DIGEST):
        data['pathTrial'] = path_trace.verify(data, mode)
    data['pathPhases'] = summarize(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--background', choices=('0', '1'), required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.background)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'))
    print(data['pathPhases'])
