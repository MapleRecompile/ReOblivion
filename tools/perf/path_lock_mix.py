"""Attribute individual background-pathing frames to extra-data acquisition sites."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import sys
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import lock_cache, lock_sites, outdoor_io, plane_soak
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = '4096c37b9a03eaaa41b3c7cb44dd025568cf432dbd6c054985821bcce0541df5'
FIELDS = ('enters', 'extra', 'filter', 'count', 'site41e513', 'lookup', 'empty', 'firstMatch', 'firstMismatch')


def extend(source):
    marker = 'static inline U lock_fast('
    committed = '    lock_enters+=!exiting;'
    require(source.count(marker) == source.count(committed) == 1, 'unexpected lock helper')
    return source.replace(marker, Path(__file__).with_suffix('.inc').read_text()+marker).replace(
        committed, committed+'\n    if (!exiting && addr==guest+0xad5b00u) observe_mix(target,sp);')


def prepare(host):
    base = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected lock mix helper '+sha256(raw).hexdigest())
    change(host, 'runtime', [
        (base64.b64encode(base).decode(), base64.b64encode(raw).decode()),
        ('lockBatch,lockCount,', '''lockBatch,lockCount,
    lockMix:()=>[candidate.lockCount(0),...[0,1,2,3,4,5,6,7].map(i=>candidate.lockMix(i))].map(Number),''')])
    return raw


def instrument(routes):
    mime, read = routes[SOAK]
    code = read().decode()
    for marker, replacement in [
        ('  const locks=[];', '''  const locks=[],mixRows=[];
  let priorMix=rt.lockMix();'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const mix=rt.lockMix();
        mixRows.push(mix.map((n,i)=>n-priorMix[i]));
        priorMix=mix;'''),
        ('lockHits:rt.lockCount(),', 'lockHits:rt.lockCount(),mixTotals:priorMix,mixRows:mixRows.splice(0),')]:
        require(code.count(marker) == 1, 'unexpected mix hook '+marker)
        code = code.replace(marker, replacement)
    routes[SOAK] = mime, lambda: code.encode()


def decode(row, hits):
    require(len(row) == len(FIELDS) and all(type(n) is int and 0 <= n < 2**53 for n in (*row, hits)),
            'invalid lock mix counters')
    enters, extra, filtered, count, third, lookup, empty, match, mismatch = row
    require(empty+match+mismatch <= lookup and lookup+filtered+count+third <= extra <= enters <= hits,
            'invalid lock mix partition')
    return dict(zip(FIELDS, row), locks=hits, leaves=hits-enters, otherLocks=enters-extra,
                otherExtra=extra-filtered-count-third-lookup, unknown=lookup-empty-match-mismatch)


def summarize(samples):
    first = samples[0]
    require(first['frame'] == 0 and not first['mixRows'], 'unexpected mix preroll')
    totals = first['mixTotals']
    decode(totals, first['lockHits'])
    frames = []
    end = 0
    for prev, cur in zip(samples, samples[1:]):
        rows = cur['mixRows']
        require(len(rows) == len(cur['locks']) == len(cur['frameRows']) == cur['frame']-prev['frame'] > 0,
                'missing mix rows')
        decode(cur['mixTotals'], cur['lockHits'])
        for row, hits, timing in zip(rows, cur['locks'], cur['frameRows']):
            counts = decode(row, hits)
            totals = [a+b for a, b in zip(totals, row)]
            us, _, wait, park = timing
            end += us
            frames.append(dict(frame=len(frames)+1, endMs=end/1000, ms=us/1000, waitMs=wait/1000,
                               yieldMs=park/1000, **counts))
        require(totals == cur['mixTotals'] and sum(cur['locks']) == cur['lockHits']-prev['lockHits'],
                'lock mix totals disagree')
    def peak(group, key):
        return max(group, key=lambda frame: frame[key], default=None)
    turn = [f for f in frames if 95000 <= f['endMs'] <= 110000]
    return dict(fields=list(FIELDS), mostLocks=peak(frames, 'locks'), mostLookup=peak(frames, 'lookup'),
                near102s=peak(turn, 'locks'), near102sSlowest=peak(turn, 'ms'),
                totals=decode([a-b for a, b in zip(totals, first['mixTotals'])],
                              samples[-1]['lockHits']-first['lockHits']))


def evidence(data):
    game = data['reload']
    samples = game['soak']
    accept_exterior.check_soak(game, {i: {} for i in range(len(samples))}, 120, 1920*1080)
    io3, timer = data['mixIO3'], data['mixTimer']
    require(type(io3) is bool and type(timer) is bool and
            all(('pageIO' in s) == io3 for s in samples) and
            all(('timedPromotions' in s) == timer for s in samples[1:]), 'different mix settings')
    with patch.object(lock_cache, 'DIGEST', DIGEST):
        result = outdoor_io.evidence(data, 'cold') if io3 else outdoor_io.outdoor_engine.verify(data, 'cold')
    if timer and not io3:
        result['timers'] = outdoor_io.timer_counts(samples)
    mix = summarize(samples)
    require(mix == data['lockMix'] and mix['near102s'] and mix['mostLocks']['frame'] ==
            data['pathTrial']['mostLocks']['frame'], 'changed lock mix')
    return dict(lockMix=mix, **result)


def run(image, chrome, key, build, *, io3, timer):
    launch = plane_soak.inline_run

    def trial(image, browser, key, build, digest, mode, setup, *, module, seconds):
        require(module is lock_cache and mode == 'lock', 'expected ordinary lock helper')

        def install(routes, host):
            setup(routes, host)
            instrument(routes)

        return launch(image, browser, key, build, digest, mode, install,
                      module=sys.modules[__name__], seconds=seconds)

    with patch.object(plane_soak, 'inline_run', trial):
        if io3:
            data = outdoor_io.run(image, chrome, key, build, 'cold', timer=timer)
        elif timer:
            with patch.object(outdoor_io.path_resume, 'instrument', outdoor_io.instrument_timer):
                data = outdoor_io.outdoor_engine.run(image, chrome, key, build, 'cold')
        else:
            data = outdoor_io.outdoor_engine.run(image, chrome, key, build, 'cold')
    data.update(mixIO3=io3, mixTimer=timer, lockMix=summarize(data['reload']['soak']))
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output', 'replay'):
        cli.add_argument('--'+name, type=Path)
    cli.add_argument('--from-wasm')
    cli.add_argument('--io3', action='store_true')
    cli.add_argument('--music-timer', action='store_true')
    args = cli.parse_args()
    options = (args.chrome, args.build, args.output, args.from_wasm)
    if args.replay:
        require(not any(options) and not args.io3 and not args.music_timer, 'replay takes no options')
        data = json.loads(args.replay.read_bytes())
    else:
        require(all(options) and not args.output.exists() and args.output.parent.is_dir(),
                'provide Chrome, build, seed and fresh output')
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
                   io3=args.io3, timer=args.music_timer)
    result = evidence(data)
    if not args.replay:
        with args.output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps(result['lockMix']))
