"""Trace priority restoration during a full two-minute exterior path replay."""
import argparse
from contextlib import nullcontext
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, camera_match, music_pages, path_phases, path_trial, scan_worker, view_trial
from tools.perf.scalar_soak import SOAK


def instrument(routes):
    scan_worker.music_resume(routes)
    def replace(path, changes):
        mime, read = routes[path]
        source = read().decode()
        for marker, text in changes:
            require(source.count(marker) == 1, 'missing music resume hook '+marker)
            source = source.replace(marker, text)
        routes[path] = mime, lambda: source.encode()

    replace('/web/host/media_graph.mjs', [
        ('  let waiting;', '  let waiting,boosts=0;'),
        ('  return {park,ready};','  return {park,ready,boosts:()=>boosts};'),
        ('  service.park=resume.park;', '''  service.boosts=resume.boosts;
  if (!globalThis.TaskController) throw Error('missing TaskController');
  service.park=resume.park;'''),
        ("    task.setPriority('user-visible');",
         "    task.setPriority('user-visible');\n    boosts++;")])
    replace(SOAK, [
        ('  const locks=[];', '  const locks=[];\n  const parks=[];'),
        ('yieldMs:parked,frameRows,locks:', 'yieldMs:parked,frameRows,parks:parks.splice(0),locks:'),
        ('        if (reading) await rt.serviceMusic.park();', '''        const priorBoosts=reading?rt.serviceMusic.boosts():0;
        if (reading) await rt.serviceMusic.park();'''),
        ('        parked+=lastYield-before;', '''        parked+=lastYield-before;
        if (reading) parks.push([frame+1,Math.round((lastYield-before)*1000),
          rt.serviceMusic.boosts()-priorBoosts]);''')])


def summarize(samples):
    # The initial sample carries counters only, before the first timed yield.
    require(samples[0]['frame'] == 0 and samples[0].get('parks', []) == [], 'unexpected music preroll')
    events = []
    for prev, cur in zip(samples, samples[1:]):
        frame = prev['frame']
        total = count = 0
        for n, us, boost in cur['parks']:
            require(all(type(i) is int for i in (n, us, boost)) and
                    max(frame, prev['frame']+1) <= n <= cur['frame'] and us >= 0 and
                    boost in (0, 1), 'invalid music park')
            if n != frame:
                frame, total, count = n, 0, 0
            total += us
            count += 1
            require(total <= cur['frameRows'][n-prev['frame']-1][3]+count+1, 'park exceeds yielded time')
            events.append((n, us, boost))
    require(events, 'no music parks')
    return dict(parks=len(events), boosts=sum(row[2] for row in events),
                over20ms=sum(us > 20000 for _, us, _ in events),
                totalUs=sum(row[1] for row in events), longestUs=max(row[1] for row in events))


def lighting(enabled):
    return view_trial.configuration(view_trial.LIGHTING) if enabled else nullcontext()


def compare(baseline, trial, *, reduced_lighting=False):
    with lighting(reduced_lighting):
        return _compare(baseline, trial, reduced_lighting)


def _compare(baseline, trial, reduced_lighting):
    for data in (baseline, trial):
        view_trial.verify(data, True)
        if reduced_lighting:
            view_trial.check_effects(data, view_trial.LIGHTING)
    require('musicResume' not in baseline and
            all('parks' not in row for row in baseline['reload']['soak']), 'unexpected control')
    summary = summarize(trial['reload']['soak'])
    require(summary == trial.get('musicResume'), 'inconsistent boost counters')
    with path_trial.configuration('1'):
        camera = camera_match.compare(baseline, trial)
    return dict(camera=camera, before=music_pages.analyze(baseline),
                after=music_pages.analyze(trial), counters=summary)


def run(image, chrome, key, build):
    setup = approach.install
    def install(routes):
        setup(routes)
        instrument(routes)
    with patch.object(approach, 'install', install):
        data = path_phases.run(image, chrome, key, build, '1')
    data['musicResume'] = summarize(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--reduced-lighting', action='store_true')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    with lighting(args.reduced_lighting):
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
    with args.output.open('x') as output:
        json.dump(data, output, separators=(',', ':'), allow_nan=False)
    print(data['musicResume'])
