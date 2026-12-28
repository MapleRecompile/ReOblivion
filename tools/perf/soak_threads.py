"""Instrument only the disposable Chrome server, never the playable worker."""
from tools.analyze.pe import ROOT, require


def instrument(routes):
    def edit(path, patches):
        mime, read = routes[path]
        code = read().decode()
        for marker, replacement in patches:
            require(code.count(marker) == 1, 'unexpected thread timing source at ' + marker)
            code = code.replace(marker, replacement)
        routes[path] = (mime, lambda: code.encode())

    routes['/tools/perf/thread_timeline.mjs'] = (
        'text/javascript', (ROOT / 'tools/perf/thread_timeline.mjs').read_bytes)
    edit('/web/host/scheduler.mjs', [
        ('current=task;', 'current=task; globalThis.soakClock?.select(task.id);')])
    edit('/tests/host/exterior_soak.mjs', [
        ('export async function soak(', """import {threadClock} from '/tools/perf/thread_timeline.mjs';
export async function soak("""),
        ('const start=performance.now(),times=[start];', """const active=rt.stats().threads.active;
  const clock=globalThis.soakClock=threadClock();
  const start=performance.now(),times=[start];
  clock.start(start,active);"""),
        ('await checkpoint(sample());', """clock.pause('probe');
    await checkpoint({...sample(),threadNames:rt.locals.names()});
    clock.resume();"""),
        ('await stop.ready;', "clock.pause('io'); await stop.ready; clock.resume();"),
        ('const {rows}=await measure.finish();', """const split=clock.take(at);
          clock.pause('probe');
          const {rows}=await measure.finish();"""),
        ('yieldMs:parked});', 'yieldMs:parked,split}); clock.resume();'),
        ('if (reading) await', "clock.pause('yield'); if (reading) await"),
        ('lastYield=performance.now();', 'lastYield=performance.now(); clock.resume();'),
        ('measure?.close();', 'delete globalThis.soakClock; measure?.close();')
    ])


def validate(rows):
    require(rows[0]['threadNames'].get('1') == 'Main', 'missing main thread')
    for prev, row in zip(rows, rows[1:]):
        split = row['split']
        times = split['ms']
        require(times.get('1', 0) > 0 and all(v >= 0 for v in times.values())
                and abs(sum(times.values()) - row['timing']['ms']) < .001
                and split['switches'] == row['switches'] - prev['switches']
                and split['yield'] >= row['frame'] - prev['frame'] - 1,
                'inconsistent Chrome thread timing')
