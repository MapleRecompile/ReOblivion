"""Trace music priority changes on the cold 120-second outdoor timer trial.

Temporary browser routes only. musicWakes is aligned with parks per window.
startUs is relative to the Worker's time origin. All other event timestamps
are offsets from that park start, in microseconds. leadMs is the minimum
guest-clock reserve seen by the existing buffer gate (null if not playing).
"""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import outdoor_io, path_resume

MEDIA = '/web/host/media_graph.mjs'
FIELDS = ('frame', 'startUs', 'leadMs', 'streak', 'armed', 'cause', 'promoteUs',
          'readyUs', 'taskUs', 'resumeUs')
LIMIT = 1024


def instrument(routes, install=outdoor_io.instrument_timer):
    install(routes)

    def replace(name, changes):
        mime, read = routes[name]
        code = read().decode()
        for marker, text in changes:
            require(code.count(marker) == 1, 'unexpected music wake hook '+marker)
            code = code.replace(marker, text)
        routes[name] = mime, lambda: code.encode()

    replace(MEDIA, [
        ('  const noop=()=>{};', '''  let wake;
  const noop=()=>{if (wake) wake.task=performance.now();};
  function begin(start,lead,eligible) {
    wake={start,lead,streak:consecutive,armed:eligible && consecutive<4,cause:'none'};
  }
  function finish(frame,end) {
    const at=t=>t===undefined?null:Math.round((t-wake.start)*1000);
    const row=[frame,Math.round(wake.start*1000),Number.isFinite(wake.lead)?Math.round(wake.lead*1000):null,
      wake.streak,wake.armed,wake.cause,at(wake.promoted),at(wake.ready),at(wake.task),at(end)];
    wake=undefined;
    return row;
  }'''),
        ('        promote(task);', "        promote(task,'timer');"),
        ('    if (waiting) promote(waiting);', '''    if (wake && wake.ready===undefined) wake.ready=performance.now();
    if (waiting) promote(waiting,'ready');'''),
        ('  function promote(task) {', '  function promote(task,cause) {'),
        ('    boosts++;', '    if (wake) {wake.cause=cause;wake.promoted=performance.now();}\n    boosts++;'),
        ('  return {park,ready,boosts:', '  return {park,ready,begin,finish,boosts:'),
        ('  service.park=()=>resume.park(service.buffered()?globalThis:undefined);', '''  let wakeLead;
  service.finishWake=resume.finish;
  service.park=start=>{
    wakeLead=Infinity;
    const eligible=service.buffered();
    resume.begin(start,wakeLead,eligible);
    return resume.park(eligible?globalThis:undefined);
  };'''),
        ('    refill.buffered=()=>status===2 && file && !file.failed && file.samples/rate-position()>=3;',
         '''    refill.buffered=()=>{
      if (status!==2 || !file || file.failed) {wakeLead=null;return false;}
      const seconds=file.samples/rate-position();
      wakeLead=Math.min(wakeLead,seconds);
      return seconds>=3;
    };''')])
    replace(path_resume.SOAK, [
        ('  const parks=[];', '  const parks=[],musicWakes=[];\n  let wakeCount=0;'),
        ('parks:parks.splice(0),', 'parks:parks.splice(0),musicWakes:musicWakes.splice(0),'),
        ('if (reading) await rt.serviceMusic.park();', 'if (reading) await rt.serviceMusic.park(before);'),
        ('        if (reading) parks.push(', '''        if (reading) {
          if (++wakeCount>'''+str(LIMIT)+''') throw Error('music wake limit');
          musicWakes.push(rt.serviceMusic.finishWake(frame+1,lastYield));
        }
        if (reading) parks.push(''')])


def summarize(samples):
    causes = Counter()
    longest = None
    for sample in samples[1:]:
        rows = sample['musicWakes']
        require(len(rows) == len(sample['parks']), 'missing music wake')
        timers = 0
        for row, (frame, elapsed, boost) in zip(rows, sample['parks']):
            require(len(row) == len(FIELDS), 'invalid music wake width')
            n, start, lead, streak, armed, cause, promoted, ready, task, end = row
            require((n, end) == (frame, elapsed) and type(start) is int and start >= 0 and
                    (lead is None or type(lead) is int) and type(streak) is int and 0 <= streak <= 4 and
                    type(armed) is bool and cause in ('none', 'timer', 'ready') and
                    type(task) is int and 0 <= task <= end, 'invalid music wake')
            require(boost == int(cause != 'none') and
                    (promoted is None if not boost else type(promoted) is int and 0 <= promoted <= task) and
                    (ready is None or type(ready) is int and 0 <= ready <= end) and
                    (cause != 'ready' or ready is not None and ready <= promoted) and
                    (cause != 'timer' or armed) and
                    (not armed or streak < 4 and lead is not None and lead >= 3000), 'invalid promotion')
            timers += cause == 'timer'
            causes[cause] += 1
            if not longest or end > longest['resumeUs']:
                longest = dict(zip(FIELDS, row), afterPromoteUs=None if promoted is None else end-promoted)
        require(timers == sample['timedPromotions'], 'timer count mismatch')
    require(0 < sum(causes.values()) <= LIMIT, 'unexpected wake count')
    return dict(fields=list(FIELDS), causes=dict(causes), longest=longest)


def delays(samples):
    """Split measured parks at promotion and dispatch, without inferring CPU time."""
    summarize(samples)
    groups = {}
    previous = None
    for sample in samples[1:]:
        for frame, start, lead, streak, armed, cause, promote, ready, task, end in sample['musicWakes']:
            require(previous is None or start + 1 >= previous, 'overlapping music parks')
            previous = start + end
            bucket = cause if cause != 'none' else (
                'unpromoted' if armed else 'streakLimit' if streak == 4 else 'ineligible')
            group = groups.setdefault(bucket, dict(count=0, over20ms=0, untilPriorityUs=0,
                dispatchUs=0, continuationUs=0, totalUs=0, slowestUs=0))
            group['count'] += 1
            group['over20ms'] += end > 20000
            # Unpromoted tasks spend the entire pre-dispatch span at background priority.
            group['untilPriorityUs'] += promote or 0
            group['dispatchUs'] += task - (promote or 0)
            group['continuationUs'] += end - task
            group['totalUs'] += end
            group['slowestUs'] = max(group['slowestUs'], end)
    return groups


def run(image, chrome, key, build, packs=None):
    with patch.object(outdoor_io, 'instrument_timer', instrument):
        data = outdoor_io.run(image, chrome, key, build, engine='cold', timer=True, packs=packs)
    data['musicWake'] = summarize(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--packs', type=Path)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.packs)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    outdoor_io.evidence(data, 'cold')
    print(data['musicWake'])
