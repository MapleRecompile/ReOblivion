"""Pair Enter, bounded extra-data list traversal and Leave on the private lock helper."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import lock_cache, lock_sites, outdoor_engine, outdoor_io, plane_soak
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = 'c79cb947d61190e6e7772adae39956d63e1357a8b2618ad12860f004aa268177'


def extend(source):
    loop = 'static U loop(U budget,U limit,U thread,U teb) {'
    commit = '            // Commit through the ordinary loop footer, including site/count.'
    require(source.count(loop) == source.count(commit) == 1, 'unexpected lock helper')
    body = Path(__file__).with_suffix('.inc').read_text()
    return source.replace(loop, body+'\n'+loop).replace(commit, '''            if (p==enter && (pc==0x41cb73 || pc==0x41e5d2) &&
                lists_on && limit-n>=2) n+=list_leave(budget,thread,teb);''')


def prepare(host):
    base = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected list helper '+sha256(raw).hexdigest())
    change(host, 'runtime', [
        (base64.b64encode(base).decode(), base64.b64encode(raw).decode()),
        ('lockBatch,lockCount,', '''lockBatch,lockCount,
    listsMode:on=>candidate.listsMode(+on),
    listsTotal:()=>[0,1,2].map(i=>Number(candidate.listsTotal(i))),''')])
    return raw


def instrument(routes, enabled):
    mime, read = routes[SOAK]
    code = read().decode()
    for old, new in [
        ('  const locks=[];', '''  const locks=[],listRows=[];
  let priorLists=rt.listsTotal();
  rt.listsMode('''+json.dumps(enabled)+''');'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const totals=rt.listsTotal();
        if (totals.some((n,i)=>n!==priorLists[i]))
          listRows.push([frame,...totals.map((n,i)=>n-priorLists[i])]);
        priorLists=totals;'''),
        ('lockHits:rt.lockCount(),', 'lockHits:rt.lockCount(),lists:priorLists,listRows:listRows.splice(0),')]:
        require(code.count(old) == 1, 'unexpected list instrumentation')
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def summarize(samples, enabled):
    require(samples[0]['lists'] == [0, 0, 0] and not samples[0]['listRows'], 'unexpected list preroll')
    totals = [0, 0, 0]
    events = []
    for before, after in zip(samples, samples[1:]):
        previous = before['frame']
        for frame, count, filtered, nodes in after['listRows']:
            require(all(type(n) is int and n >= 0 for n in (frame, count, filtered, nodes))
                    and previous < frame <= after['frame'], 'invalid list row')
            i = frame-before['frame']-1
            locks = after['locks'][i]
            require(0 < 2*(count+filtered) <= locks and nodes <= 64*(count+filtered), 'invalid list traffic')
            previous = frame
            totals = [a+b for a, b in zip(totals, [count, filtered, nodes])]
            events.append(dict(frame=frame, count=count, filtered=filtered, nodes=nodes,
                               locks=locks, ms=after['frameRows'][i][0]/1000))
        require(totals == after['lists'], 'list totals disagree')
    require(bool(events) == enabled, 'unexpected list coverage')
    return dict(totals=totals, activeFrames=len(events),
                peak=max(events, key=lambda e:e['count']+e['filtered'], default=None))


def evidence(data):
    samples = data['reload']['soak']
    accept_exterior.check_soak(data['reload'], {i: {} for i in range(len(samples))}, 120, 1920*1080)
    enabled, io3 = data['listsEnabled'], data['listsIO3']
    require(type(enabled) is bool and type(io3) is bool and
            all(('pageIO' in s) == io3 for s in samples) and
            all(('timedPromotions' in s) == io3 for s in samples[1:]), 'different list trial options')
    summary = summarize(samples, enabled)
    require(summary == data['listSummary'], 'changed list summary')
    with patch.object(lock_cache, 'DIGEST', DIGEST):
        result = outdoor_io.evidence(data, 'cold') if io3 else outdoor_engine.verify(data, 'cold')
    return dict(lists=summary, **result)


def run(image, chrome, key, build, enabled, *, io3=False):
    launch = plane_soak.inline_run

    def trial(image, browser, key, build, digest, mode, setup, *, module, seconds):
        require(module is lock_cache and mode == 'lock', 'expected ordinary lock helper')

        def install(routes, host):
            # Keep outdoor_io's music timer and path_resume hooks intact.
            # quick_soak installs the paced reader after this hook returns.
            setup(routes, host)
            instrument(routes, enabled)

        return launch(image, browser, key, build, digest, mode, install,
                      module=sys.modules[__name__], seconds=seconds)

    with patch.object(plane_soak, 'inline_run', trial):
        if io3:
            data = outdoor_io.run(image, chrome, key, build, 'cold', timer=True)
        else:
            data = outdoor_engine.run(image, chrome, key, build, 'cold')
    data['listsEnabled'] = enabled
    data['listsIO3'] = io3
    data['listSummary'] = summarize(data['reload']['soak'], enabled)
    return data


def micro(build):
    from tools.perf.quick_soak import digest
    require(digest(build/'oblivion.wasm') == outdoor_engine.ENGINES['cold'], 'expected lean cold engine')
    with TemporaryDirectory(prefix='list-guest-') as tmp:
        host = Path(tmp).resolve()
        prepare(host)
        subprocess.run(['node', Path(__file__).with_suffix('.mjs'), host, build], check=True)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--replay', type=Path, help='verify a saved list trial without launching Chrome')
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path)
    cli.add_argument('--from-wasm')
    cli.add_argument('--micro', action='store_true', help='compare CPU time for two charged guest turns')
    cli.add_argument('--baseline', action='store_true')
    cli.add_argument('--io3', action='store_true', help='use balanced three-page reads and music timer')
    args = cli.parse_args()
    if args.micro:
        require(args.build and not any((args.replay, args.output, args.chrome, args.from_wasm,
                                        args.io3, args.baseline)), 'micro needs only the build')
        micro(args.build)
        return
    if args.replay:
        require(not any((args.output, args.chrome, args.build, args.from_wasm, args.io3, args.baseline)),
                'replay takes its options from the report')
        data = json.loads(args.replay.read_bytes())
    else:
        require(all((args.output, args.chrome, args.build, args.from_wasm)), 'missing trial arguments')
        require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
                   not args.baseline, io3=args.io3)
    report = evidence(data)
    if not args.replay:
        with args.output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps({k: report[k] for k in ('lists', 'timing', 'timers') if k in report}))


if __name__ == '__main__':
    main()
