"""Replay the same seeded walk in two Chrome processes sharing only a private site."""
import argparse
from functools import partial
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior, accept_probe
from tools.analyze.pe import require
from tools.perf import (camera_match, music_wake, outdoor_engine, outdoor_io, path_resume,
                        path_trial, quick_soak, sound_reads)


def verify(cold, warm):
    require(cold['hostDigest'] == warm['hostDigest'] and cold['gate'] == warm['gate'],
            'different host or save')
    first, second = [d['reload']['assets'] for d in (cold, warm)]
    a, b = [s['pace']['engine'] for s in (first, second)]
    require(first['release'] == second['release'] and a['encoded'] == b['encoded'] and
            a['requested'] - b['requested'] == a['encoded'] and b['requested'] > 512,
            'engine or asset release changed')
    results = []
    for data, revisit in ((cold, False), (warm, True)):
        game = data['reload']
        require(game['soak'][1].get('musicWakes') is not None and
                music_wake.summarize(game['soak']) == data['musicWake'], 'wrong music wake report')
        groups = music_wake.delays(game['soak'])
        require(sum(g['totalUs'] for g in groups.values()) == data['musicResume']['totalUs'],
                'missing music delay')
        check = outdoor_engine.verify(data, 'cold')
        io = outdoor_io.traffic(game, warm=revisit)
        results.append(dict(timing=check['timing'], delays=groups, network=io['total']['requested'],
                            turn=sum(s['requested'] for s in io['windows']),
                            timers=outdoor_io.timer_counts(game['soak']), sound=sound_reads.summarize(data)))
    return results


def camera(cold, warm):
    """Only normalize the restart label, preserving movement, save and position checks."""
    require(cold['reload']['mode'].endswith('no browser restart') and
            warm['reload']['mode'].endswith('after packed cache restart'), 'incorrect launch order')
    replay = dict(warm, reload=dict(warm['reload'], mode=cold['reload']['mode']))
    with path_resume.lighting(True), path_trial.configuration('1'):
        return camera_match.compare(cold, replay)


def run(image, chrome, key, build, packs, output):
    paths = [output.with_name(output.name+'-'+name+'.json') for name in ('cold', 'warm')]
    require(output.parent.is_dir() and not any(p.exists() for p in paths), 'fresh outputs required')
    pair = []
    scripts, freeze = {}, outdoor_engine.freeze

    def pin(routes, pinned=None):
        require(pinned is None, 'unexpected second script cache')
        return freeze(routes, scripts)

    with accept_probe.private_origin() as site:
        browser = partial(accept_exterior.check_browser, site=site)
        for warm, path in zip((False, True), paths):
            print('Start', path.name, flush=True)
            with patch.object(outdoor_engine, 'freeze', pin), \
                    patch.object(accept_exterior, 'check_browser', browser), \
                    patch.object(outdoor_io, 'instrument_timer', music_wake.instrument), \
                    patch.object(quick_soak, 'check', partial(quick_soak.check, warm=warm)):
                data = sound_reads.run(image, chrome, key, build, timer=True, packs=packs)
            data['musicWake'] = music_wake.summarize(data['reload']['soak'])
            with path.open('x') as out:
                json.dump(data, out, separators=(',', ':'), allow_nan=False)
            pair.append(data)
    print('Camera', camera(*pair)['reasons'])
    return verify(*pair)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'packs', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    for entry in run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
                     args.build, args.packs, args.output):
        print(entry['network'], entry['turn'], entry['sound'])
