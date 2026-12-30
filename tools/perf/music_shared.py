"""Compare isolated message delivery and bounded shared music page polling."""
import argparse
from functools import partial
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import music_wake, outdoor_engine, outdoor_io, sound_reads

WORKER = '/tests/host/exterior_worker.mjs'


def instrument(routes):
    music_wake.instrument(routes)

    def replace(name, changes):
        mime, read = routes[name]
        code = read().decode()
        for key, value in changes:
            require(code.count(key) == 1, 'unexpected shared music hook '+key)
            code = code.replace(key, value)
        routes[name] = mime, lambda: code.encode()

    replace(WORKER, [
        ('!!config.packed,config.packed):', '!!config.packed,config.packed,config.sharedMusic):'),
        ('fallback:graphics.fallback', '''isolated:globalThis.crossOriginIsolated,
    musicMailbox:source.sharedMusicStats?.()??null,fallback:graphics.fallback''')])
    replace(music_wake.MEDIA, [
        ('  return {park,ready,begin,finish,', '''  function frameTurn() {
    wake.armed=false;
    wake.shared=true;
    return scheduler.yield().then(noop);
  }
  return {park,ready,begin,finish,frameTurn,shared:()=>!!wake.shared,'''),
        ('  service.onRead=resume.ready;', '''  const turns=musicFrameTurns();
  service.onRead=()=>{turns.reset();resume.ready();};
  service.shared=resume.shared;'''),
        ('  service.park=start=>{', '  service.park=(start,source)=>{'),
        ('    return resume.park(eligible?globalThis:undefined);',
         '''    if (turns.take(source,eligible,start)) return resume.frameTurn();
    return resume.park(eligible?globalThis:undefined);''')])
    replace(music_wake.path_resume.SOAK, [
        ('  let wakeCount=0;', '  const sharedTurns=[];\n  let wakeCount=0;'),
        ('musicWakes:musicWakes.splice(0),',
         'musicWakes:musicWakes.splice(0),sharedTurns:sharedTurns.splice(0),mailbox:source.sharedMusicStats?.()??null,'),
        ('rt.serviceMusic.park(before)', 'rt.serviceMusic.park(before,source)'),
        ('          musicWakes.push(', '''          sharedTurns.push(rt.serviceMusic.shared());
          musicWakes.push(''')])


def summarize(game):
    samples = game['soak']
    wakes = music_wake.summarize(samples)
    require(game['isolated'] is True, 'shared trial needs isolated origin')
    enabled = game['musicMailbox'] is not None
    elapsed, fallback = [], []
    issued = early = 0
    for sample in [*samples[1:], dict(mailbox=game['musicMailbox'], sharedTurns=[], musicWakes=[])]:
        flags = sample['sharedTurns']
        require(len(flags) == len(sample['musicWakes']), 'missing shared turn')
        for flag, event in zip(flags, sample['musicWakes']):
            require(type(flag) is bool, 'invalid shared turn')
            if flag:
                require(enabled and event[2] is not None and event[2] >= 3000 and
                        not event[4] and event[5] == 'none', 'ineligible shared turn')
            (elapsed if flag else fallback).append(event[-1])
        box = sample['mailbox']
        if enabled:
            require(isinstance(box, dict) and all(type(box[k]) is int for k in ('issued','early','pending'))
                    and 0 <= box['pending'] <= 2 and issued <= box['issued']
                    and early <= box['early'] <= box['issued'], 'invalid shared counters')
            issued, early = box['issued'], box['early']
        else:
            require(box is None, 'unexpected mailbox')
    if enabled:
        require(issued and elapsed and not game['musicMailbox']['pending'], 'inactive or undrained shared pages')
    def stats(rows):
        return dict(turns=len(rows), totalUs=sum(rows), over20ms=sum(n>20000 for n in rows),
                    longestUs=max(rows,default=0))
    return dict(issued=issued, early=early, shared=stats(elapsed), normal=stats(fallback), wakes=wakes)


def compare(control, shared, engine='object-list'):
    """Use only recordings with the same code, pacing, inputs and display options."""
    from tools.perf import camera_match, path_resume, path_trial, turn_delays
    a, b = (data['reload'] for data in (control, shared))
    require(control['hostDigest'] == shared['hostDigest'] and
            a['assets']['release'] == b['assets']['release'], 'different scripts or packs')
    require(a['musicMailbox'] is None and b['musicMailbox'] is not None, 'expected control then shared')
    result = {}
    for key, data in [('control',control), ('shared',shared)]:
        game = data['reload']
        stats = summarize(game)
        evidence = outdoor_io.evidence(data, engine)
        traffic = evidence['io']
        stalls = turn_delays.stalls(game['soak'])
        result[key] = dict(music=stats, timing=evidence['timing'], sound=sound_reads.summarize(data),
                           over100={label:len(rows) for label,rows in stalls.items()},
                           startup=traffic['start']['requested'],
                           turn=traffic['total']['requested']-traffic['start']['requested'])
    with path_resume.lighting(True), path_trial.configuration('1'):
        result['camera'] = camera_match.compare(control, shared)
    return result


def run(image, chrome, key, build, packs, engine, enabled):
    browser = accept_exterior.check_browser
    freeze = outdoor_engine.freeze

    def configure(routes, pinned=None):
        mime, read = routes['/profile']
        config = json.loads(read())
        config['sharedMusic'] = enabled
        routes['/profile'] = mime, lambda: json.dumps(config).encode()
        return freeze(routes, pinned)

    with patch.object(accept_exterior, 'check_browser', partial(browser, isolated=True)), \
            patch.object(outdoor_engine, 'freeze', configure), patch.object(outdoor_io, 'instrument_timer', instrument):
        return sound_reads.run(image, chrome, key, build, engine, True, packs)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome','build','packs','output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES, default='object-list')
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
               args.build, args.packs, args.engine, not args.control)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(summarize(data['reload']))
    print(sound_reads.summarize(data))
    outdoor_io.evidence(data, args.engine)
