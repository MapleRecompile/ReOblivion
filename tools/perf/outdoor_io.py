"""Time a seeded 1080p walk with the play page's three-wide balanced audio reader."""
import argparse
from functools import partial
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT, require
from tools.perf import frame_budget, outdoor_engine, path_clock, path_resume, path_trial, quick_soak, stability


def traffic(game, *, warm=False):
    """Check final, drained counters and separate preparation from turn checkpoints."""
    last = game['assets']
    packed = 'packed' in last['pace']
    require(not warm or packed, 'warm check needs packed assets')
    if packed:
        exterior.check_worker(last, True)
        pace = last['pace']
        engine = pace['engine']
        allowed = [json.loads((REPORT/name).read_bytes()) for name in
                   ('packs.json', 'packs-sound.json', 'packs-sound-compact.json', 'packs-sound-rice.json')]
        require(any(last['release'] == {k: row[k] for k in ('catalog', 'catalogBytes')}
                    for row in allowed), 'unexpected asset release')
        ranges = last['ranges']
        disk = pace['packed']['disk']
        require(all(type(ranges[k]) is int and ranges[k] >= 0
                    for k in ('engine', 'pages', 'index', 'payload', 'catalog')) and
                ranges['pages'] <= ranges['payload'] <= 65536 * ranges['pages'],
                'invalid packed ranges')
        exterior.check_asset_catalog(dict(catalog=ranges['catalog'],
                                          catalogBytes=last['release']['catalogBytes']), disk, warm)
        if warm:
            require(engine['cached'] == engine['encoded'] and not ranges['engine'] and
                    disk['restoredPages'] > 0 and disk['restoredIndexes'] > 0, 'missing warm cache')
        else:
            require(engine['cached'] == 0 and ranges['engine'] > 0 and disk['written'] > 0,
                    'missing cold requests')
        require(engine['raw'] > engine['encoded'] > 0 and
                pace['requested'] == pace['arrived'] == engine['requested'] + ranges['catalog'] +
                ranges['index'] + ranges['payload'] and not pace['cancelled'] and not pace['flight'] and
                disk['used'] <= 320 << 20 and not disk['queued'] and
                not pace['packed']['inFlight'] and pace['rate'] == 2097152, 'invalid packed totals')
    else:
        exterior.check_balanced_worker(game, 'balanced-audio', persistent=True)
    exterior.check_resident(game, True)
    samples = game['soak']
    require(len(samples) == 5 and samples[0]['frame'] == 0, 'missing receipt checkpoints')

    def counters(s):
        pace = s['pace']
        worker = s['ioWorker']
        row = dict(received=s['received'], requested=pace['requested'], arrived=pace['arrived'],
                   browser=pace['cachedBytes'], disk=pace['packed']['disk']['restoredBytes'] if packed
                   else pace['disk']['bytes'],
                   overlapped=s['readWindow']['overlapped'], reads=s['resident']['reads'])
        if packed:
            row['diskIndexes'] = pace['packed']['disk']['restoredIndexBytes']
        require(all(type(n) is int and n >= 0 for n in row.values()) and
                worker['transferred'] == row['received'] and worker['errors'] == 0 and
                s['readWindow']['width'] == 3 and pace['profile'] == 'balanced-audio' and
                pace['requestPeak100ms'] <= 262144 and pace['requestPeak1s'] <= 2097152,
                'invalid page checkpoint')
        return row

    rows = []
    for sample in samples:
        row = counters(sample['pageIO'])
        require(row['received'] == sample['received'], 'checkpoint receipt mismatch')
        rows.append(row)
    rows.append(counters(last))
    deltas = []
    for i, (a, b) in enumerate(zip(rows, rows[1:])):
        diff = {k: b[k]-a[k] for k in b}
        require(min(diff.values()) >= 0, 'counters reversed')
        if i < 4:
            require(diff['received'] == samples[i+1]['demand']['received'], 'frame receipts disagree')
        deltas.append(diff)
    # The page Worker only publishes its network snapshot on each response.
    # A request already in flight at a checkpoint may finish in a later window.
    if packed:
        require(rows[0]['requested'] >= engine['requested'] and
                all(s['pageIO']['pace']['engine'] == engine for s in samples), 'engine changed during turn')
    return dict(start=rows[0], windows=deltas[:4], drain=deltas[4], total=rows[-1],
                peaks={k: v for k, v in last['pace'].items() if 'Peak' in k})


def timer_counts(samples):
    counts = []
    for sample in samples[1:]:
        count = sample['timedPromotions']
        require(type(count) is int and 0 <= count <= sum(p[2] for p in sample['parks']),
                'invalid timed promotion count')
        counts.append(count)
    return counts


def instrument_timer(routes, install=path_resume.instrument):
    install(routes)
    for name, changes in (
        ('/web/host/media_graph.mjs', [
            ('        consecutive++;', '        consecutive++;\n        timedPromotions++;'),
            ('  service.park=resume.park;', '''  service.park=()=>resume.park(service.buffered()?globalThis:undefined);
  service.takeTimers=()=>{const count=timedPromotions;timedPromotions=0;return count;};'''),
            ('export function musicResume(', 'let timedPromotions=0;\nexport function musicResume(')]),
        (path_resume.SOAK, [('parks:parks.splice(0),',
                             'parks:parks.splice(0),timedPromotions:rt.serviceMusic.takeTimers(),')])):
        mime, read = routes[name]
        code = read().decode()
        for marker, replacement in changes:
            require(code.count(marker) == 1, 'unexpected music timer hook')
            code = code.replace(marker, replacement)
        routes[name] = mime, lambda raw=code.encode(): raw


def evidence(data, engine=None):
    if engine:
        result = dict(**outdoor_engine.verify(data, engine), io=traffic(data['reload']),
                      tail=frame_budget.tail_budget(data['reload']['soak']))
        if any('timedPromotions' in s for s in data['reload']['soak']):
            result['timers'] = timer_counts(data['reload']['soak'])
        return result
    clock = path_clock.evidence(data)
    with path_resume.lighting(True), path_trial.configuration('1'):
        timing = stability.analyze(data)
    return dict(clock=clock, timing=timing, io=traffic(data['reload']),
                budget=frame_budget.budget(data['reload']['soak']))


def run(image, chrome, key, build, engine=None, timer=False, packs=None):
    paced = partial(quick_soak.check, audio_window=True, packs=packs)
    require(not timer or engine, 'timer needs an engine')
    if engine:
        with patch.object(quick_soak, 'check', paced):
            if timer:
                with patch.object(path_resume, 'instrument', instrument_timer):
                    return outdoor_engine.run(image, chrome, key, build, engine)
            return outdoor_engine.run(image, chrome, key, build, engine)
    browser = exterior.check_browser
    scripts = []

    def launch(*args, **kwargs):
        scripts.append(outdoor_engine.freeze(kwargs['routes']))
        return browser(*args, **kwargs)

    with patch.object(quick_soak, 'check', paced), patch.object(exterior, 'check_browser', launch):
        data = path_clock.run(image, chrome, key, build, combined=True)
    data['hostDigest'], = scripts
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES,
                     help='measure the specified engine without the game-hour probe')
    cli.add_argument('--music-timer', action='store_true', help='try bounded priority boosts for buffered music')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.engine, args.music_timer)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(evidence(data, args.engine))
