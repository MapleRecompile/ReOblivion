"""Correlate every Present and music yield with the same Worker's CPU clock."""
import argparse
from math import ceil
import json
import os
from pathlib import Path
import secrets
import shlex
import signal
import time
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import (audio_deadline, camera_match, music_wake, outdoor_engine, outdoor_io, path_resume, path_trial, scan_worker,
                        worker_budget, worker_soak)

PARK = 1_000_000


def instrument(routes, prefix, direct, *, continuation=False):
    require(not (direct and continuation), 'conflicting first music tasks')
    if direct or continuation:
        audio_deadline.instrument(routes, continuation=continuation)
    else:
        music_wake.instrument(routes)
    mark_frames(routes, prefix, music=True)


def mark_frames(routes, prefix, *, music=False):
    name = path_resume.SOAK
    mime, read = routes[name]
    code = read().decode()
    # Fetch a private nonce just before the clock starts, keeping the script
    # identical across repetitions and the token out of the report.
    routes['/clock-prefix'] = 'text/plain', lambda: prefix.encode()
    markers = [
        ('  const pages=frameIO?framePages(source):undefined;', """  const clockPrefix=await fetch('/clock-prefix').then(r=>r.text());
  const pages=frameIO?framePages(source):undefined;"""),
        ('  const start=performance.now(),times=[start];', """
  function tag(n) {
    const label=clockPrefix+n;
    const t=performance.mark(label).startTime;
    performance.clearMarks(label);
    return t;
  }
  let nextPark=1000000;
  const start=tag(0),times=[start];"""),
        ('    at=performance.now();', '    at=tag(frame+1);'),
        ('        const before=performance.now();', '''        const timedMusic=reading && samples.length<=seconds/30;
        const before=timedMusic?tag(nextPark++):performance.now();'''),
        ('        lastYield=performance.now();', '''        lastYield=timedMusic?tag(nextPark++):performance.now();''')]
    for old, new in (markers if music else markers[:3]):
        require(code.count(old) == 1, 'unexpected pump clock hook '+old)
        code = code.replace(old, new)
    routes[name] = mime, lambda: code.encode()


def engine_spans(record, frames):
    def overlap(marks, rows):
        summary = dict(fields=[], windows=[dict(rows=rows)])
        scan_worker.correlate(summary, dict(marks=marks, spans=record['spans']))
        return [r[3:] for r in rows]

    points = {row[0]: row[1:] for row in record['marks']}
    spans = overlap(record['marks'], [[i+1, 0, wall] for i, (wall, _) in enumerate(frames['frames'])])
    labels = [[i, *points[PARK+i]] for i in range(2*len(frames['parks']))]
    music = overlap(labels, [[2*i+1, 0, wall] for i, (wall, _) in enumerate(frames['parks'])])
    return dict(fields=['gcUs', 'wasmUs', 'jitUs', 'unionUs'], frames=spans, parks=music)


def trace_run(chrome, run):
    prefix = 'worker-v8-'+secrets.token_hex(16)+'-'
    with TemporaryDirectory(prefix='pump-clock-') as tmp:
        trace = Path(tmp)/'trace'
        launcher = Path(tmp)/'launch'
        command = shlex.join(['node', str(Path(worker_soak.__file__).with_suffix('.mjs')),
                              str(chrome.resolve()), str(trace), prefix])
        launcher.write_text('#!/bin/sh\nexec '+command+' "$@"\n')
        launcher.chmod(0o700)
        browser = accept_exterior.check_browser

        def launch(*args, on_launch, **kw):
            def started(index, pid):
                on_launch(index, pid)

                def arm():
                    os.kill(pid, signal.SIGUSR2)
                    deadline = time.monotonic()+10
                    while not Path(str(trace)+'.armed').exists():
                        require(time.monotonic() < deadline, 'trace start timed out')
                        time.sleep(.01)
                    return prefix.encode()

                kw['routes']['/clock-prefix'] = 'text/plain', arm
            return browser(*args, on_launch=started, **kw)

        with patch.object(accept_exterior, 'check_browser', launch):
            result = run(launcher, prefix)
        record = json.loads(trace.read_bytes())
        require('error' not in record, record.get('error', 'missing trace'))
    return result, record


def capture(image, chrome, key, build, direct, engine='cold', *, continuation=False):
    def run(launcher, prefix):
        with patch.object(outdoor_io, 'instrument_timer', lambda routes: instrument(
                routes, prefix, direct, continuation=continuation)):
            return outdoor_io.run(image, launcher, key, build, engine=engine, timer=True)

    result, record = trace_run(chrome, run)
    samples = result['reload']['soak']
    result['musicWake'] = music_wake.summarize(samples)
    if direct or continuation:
        result['directWake'] = audio_deadline.summarize(samples)
    result['pumpClock'] = compact(samples, record['marks'])
    result['engineSpans'] = engine_spans(record, result['pumpClock'])
    return result


def compact(samples, marks):
    """Retain durations only. Never write clock epochs or process identifiers."""
    points = {}
    worker = None
    for key, pid, tid, ts, cpu in marks:
        require(type(key) is int and key >= 0 and key not in points and
                all(type(n) is int and n > 0 for n in (pid, tid, ts, cpu)), 'invalid clock mark')
        worker = worker or (pid, tid)
        require(worker == (pid, tid), 'changed Worker')
        points[key] = (ts, cpu)
    frames = samples[-1]['frame']
    wakes = [row for sample in samples[1:] for row in sample['musicWakes']]
    require(0 < frames < PARK and len(points) == frames+1+2*len(wakes)
            and all(i in points for i in range(frames+1))
            and all(PARK+i in points for i in range(2*len(wakes))), 'incomplete clock trace')

    def elapsed(a, b):
        return [points[b][i]-points[a][i] for i in (0, 1)]

    parks = []
    for n, row in enumerate(wakes):
        key = PARK+n*2
        frame = row[0]
        require(1 <= frame <= frames and min(elapsed(frame-1, key)) >= 0 and
                min(elapsed(key+1, frame)) >= 0 and (not n or min(elapsed(key-1, key)) >= 0),
                'music park outside Present interval')
        parks.append(elapsed(key, key+1))
    return dict(fields=['wallUs', 'cpuUs'], frames=[elapsed(i, i+1) for i in range(frames)],
                parks=parks)


def validate_engine(engine, clock):
    require(engine['fields'] == ['gcUs', 'wasmUs', 'jitUs', 'unionUs'], 'wrong engine fields')
    for key in ('frames', 'parks'):
        require(len(engine[key]) == len(clock[key]), 'wrong event dimensions')
        for row, (wall, _) in zip(engine[key], clock[key]):
            require(len(row) == 4 and all(type(n) is int and n >= 0 for n in row)
                    and max(row[:3]) <= row[3] <= min(sum(row[:3]), wall), 'invalid engine span')


def summarize(samples, clock, direct, engine=None):
    """Match ordered trace intervals to separately measured browser intervals."""
    frames, parks = clock['frames'], clock['parks']
    require(clock['fields'] == ['wallUs', 'cpuUs'] and len(frames) == samples[-1]['frame']
            and len(parks) == sum(len(w['musicWakes']) for w in samples[1:]), 'wrong clock dimensions')
    for category, pairs in (('frames', frames), ('parks', parks)):
        require(all(len(p) == 2 and all(type(n) is int and n >= 0 for n in p)
                    for p in pairs), 'invalid thread clock')
        invalid = [(i, cpu-wall) for i, (wall, cpu) in enumerate(pairs, 1) if cpu > wall+1000]
        if invalid:
            raise ValueError(f'invalid thread clock in {len(invalid)} {category}, '
                             f'first (one-based, excess us) {invalid[:10]}')
    if engine is not None:
        validate_engine(engine, clock)
    rows, ordinary, music = [], [], []
    windows = []
    for prev, window in zip(samples, samples[1:]):
        base = prev['frame']
        demand = {entry[0]: sum(entry[4:]) for entry in window['demand']['rows']}
        flags = window['musicDirect'] if direct else [False]*len(window['musicWakes'])
        grouped = {}
        for wake, flag in zip(window['musicWakes'], flags, strict=True):
            frame = wake[0]
            wall, cpu = parks[len(music)]
            require(base < frame <= window['frame'] and abs(wall-wake[-1]) <= 1000,
                    'music clocks disagree')
            bucket = grouped.setdefault(frame, [0, 0, 0, 0, 0, 0])
            bucket[0] += wall
            bucket[1] += cpu
            span = dict(frame=frame, cause='direct' if flag else wake[5], wall=wall, cpu=cpu)
            if engine is not None:
                for i, (key, length) in enumerate(zip(worker_budget.ENGINE, engine['parks'][len(music)])):
                    bucket[i+2] += length
                    span[key] = length
            music.append(span)
        require(len(rows) == base and len(window['frameRows']) == window['frame']-base,
                'unaligned frame rows')
        for frame, (us, draws, wait, park) in enumerate(window['frameRows'], base+1):
            wall, cpu = frames[frame-1]
            pw, pc, *nested = grouped.get(frame, (0, 0))
            require(wall > 0 and abs(wall-us) <= 1000 and pw <= wall and pc <= cpu,
                    f'frame clocks disagree at {frame} ({wall}, {us}, {cpu}, {pw}, {pc})')
            row = dict(frame=frame, elapsed=us, trace=wall, cpu=cpu, wait=wait,
                       park=park, draws=draws, pages=demand.get(frame, 0))
            if engine is not None:
                outer = engine['frames'][frame-1]
                require(all(a <= b for a, b in zip(nested, outer)), 'music span exceeds frame')
                row.update(zip(worker_budget.ENGINE, outer))
            rows.append(row)
            # Independent of frame duration. Omit the checkpoint/setup frame
            # and gameplay with explicit reads, music yields or page receipts.
            if frame > base+1 and not wait and not row['pages'] and frame not in grouped:
                ordinary.append(row)
        windows.append(worker_budget.describe(rows[base:]))
    by_cause = {}
    for row in music:
        bucket = by_cause.setdefault(row['cause'], dict(count=0, wallUs=0, cpuUs=0, over20ms=0))
        bucket['count'] += 1
        bucket['wallUs'] += row['wall']
        bucket['cpuUs'] += row['cpu']
        bucket['over20ms'] += row['wall'] > 20000
        if engine is not None:
            bucket['engineUs'] = bucket.get('engineUs', 0)+row['engineUnion']
    return dict(all=worker_budget.describe(rows), ordinary=worker_budget.describe(ordinary),
                windows=windows, music=by_cause, longest=max(music, key=lambda row: row['wall']),
                maxClockDifferenceUs=max(abs(r['trace']-r['elapsed']) for r in rows))


def eligible(data):
    """Compare like-for-like first tasks only. Skip the lead rounding boundary."""
    direct = 'directWake' in data
    windows = data['reload']['soak'][1:]
    rows = [row for w in windows for row in w['musicWakes']]
    flags = [flag for w in windows for flag in w['musicDirect']] if direct else [False]*len(rows)
    events = []
    for wake, flag, (wall, cpu), spans in zip(rows, flags, data['pumpClock']['parks'],
                                             data['engineSpans']['parks'], strict=True):
        lead, streak = wake[2:4]
        if lead is None or lead <= 5000 or streak:
            continue
        require(flag is direct and wake[4] is not direct, 'unexpected first music policy')
        events.append((wall, cpu, spans[-1]))
    require(events, 'no first tasks with sufficient reserve')
    events.sort()
    n = len(events)
    return dict(count=n, p50Us=events[(n-1)//2][0], p95Us=events[ceil(.95*n)-1][0],
                maxUs=events[-1][0], over20ms=sum(t > 20000 for t, _, _ in events),
                totalUs=sum(t for t, _, _ in events), cpuUs=sum(c for _, c, _ in events),
                engineUs=sum(s for _, _, s in events))


def compare(timer, direct, engine='cold'):
    require('directWake' not in timer and 'directWake' in direct, 'wrong trial order')
    checks = [evidence(d, engine) for d in (timer, direct)]
    with path_resume.lighting(True), path_trial.configuration('1'):
        camera = camera_match.compare(timer, direct)
    return dict(camera=camera, trials=checks)


def busiest(data):
    """Locate the busiest lock frame without using its frame time to select it."""
    peak = data['pathTrial']['mostLocks']
    i = peak['frame']-1
    times = data['pumpClock']['frames']
    require(0 <= i < len(times), 'invalid peak frame')
    wall, cpu = times[i]
    return dict(frame=i+1, endUs=sum(w for w, _ in times[:i+1]), locks=peak['locks'],
                wallUs=wall, cpuUs=cpu, engineUs=data['engineSpans']['frames'][i][-1])


def wall_evidence(data, engine='cold'):
    """Check JS observations independently. Never impute or clip invalid trace intervals."""
    check = outdoor_io.evidence(data, engine)
    samples = data['reload']['soak']
    require(music_wake.summarize(samples) == data['musicWake'], 'mismatched music events')
    direct = 'directWake' in data
    require(all(('musicDirect' in w) == direct for w in samples[1:]), 'mixed music policy')
    if direct:
        require(audio_deadline.summarize(samples) == data['directWake'], 'mismatched direct events')
    continuation = samples[1].get('musicContinuation', False)
    require(type(continuation) is bool and (not continuation or direct) and
            all(w.get('musicContinuation', False) is continuation for w in samples[1:]),
            'mixed music continuation policy')
    return dict(timing=check['timing'], policy='yield' if continuation else 'direct' if direct else 'timer')


def evidence(data, engine='cold'):
    result = wall_evidence(data, engine)
    return dict(**result, cpu=summarize(data['reload']['soak'], data['pumpClock'],
                                        'directWake' in data, data['engineSpans']),
                first=eligible(data), busiest=busiest(data))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    policy = cli.add_mutually_exclusive_group()
    policy.add_argument('--direct', action='store_true')
    policy.add_argument('--continuation', action='store_true',
                        help='one scheduler.yield on the first buffered read boundary')
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES, default='cold')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = capture(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
                   args.direct, args.engine, continuation=args.continuation)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(evidence(data, args.engine)['cpu']['all'])
    print(data['musicWake']['longest'], data.get('directWake'))
