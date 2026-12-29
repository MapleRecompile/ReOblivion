import json
import subprocess
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
from tools.perf import music_wake as trial


def modules():
    soak = trial.path_resume.SOAK
    result = {name: ('text/javascript', (ROOT/name[1:]).read_bytes) for name in (soak, trial.MEDIA)}
    # Only the two anchors supplied by lock_soak and opt_soak need a substitute.
    code = result[soak][1]().decode().replace('  const samples=[];', '  const samples=[];\n  const locks=[];')
    code = code.replace('yieldMs:parked', 'yieldMs:parked,frameRows,locks:locks.splice(0)')
    result[soak] = 'text/javascript', lambda: code.encode()
    return result


class MusicWake(unittest.TestCase):
    def test_instrumented_timer_ready_and_unpromoted_task(self):
        routes = modules()
        trial.instrument(routes)
        soak = routes[trial.path_resume.SOAK][1]()
        subprocess.run(['node', '--input-type=module', '--check'], input=soak, check=True)
        self.assertIn(b'rt.serviceMusic.park(before)', soak)
        self.assertIn(b'rt.serviceMusic.finishWake(frame+1,lastYield)', soak)
        graph = routes[trial.MEDIA][1]().decode()
        js = graph + """
import assert from 'node:assert/strict';
let now=10,alarm,dispatch,changes=0;
Object.defineProperty(globalThis,'performance',{value:{now:()=>now}});
globalThis.scheduler={postTask(fn) {
  return new Promise(resolve=>{dispatch=()=>{fn();resolve();};});
}};
globalThis.TaskController=class {
  setPriority(value){assert.equal(value,'user-visible');changes++;}
};
globalThis.setTimeout=(cb,ms)=>{assert.equal(ms,2);alarm=cb;return cb;};
globalThis.clearTimeout=cb=>{assert.equal(alarm,cb);alarm=undefined;};
const {service}=mediaGraph({define(){}},null,()=>now,()=>{});
const rows=[];
const timer=service.park(now);
now=12;alarm();
now=17;service.onRead();
now=230;dispatch();
now=234;await timer;
rows.push(service.finishWake(10,now));
const ready=service.park(now);
now=235;service.onRead();
now=236;alarm(); // stale timer cannot replace the reason
now=238;dispatch();
now=239;await ready;
rows.push(service.finishWake(11,now));
const plain=service.park(now);
now=240;dispatch();
await plain;
rows.push(service.finishWake(12,now));
assert.equal(changes,2);
assert.equal(service.takeTimers(),1);
assert.equal(service.boosts(),2);
console.log(JSON.stringify(rows));
"""
        # Add a test-only buffered source to the actual installed media graph.
        js = js.replace('  const playing=new Set();', '''  const playing=new Set();
  playing.add({buffered(){wakeLead=4.125;return true;}});''')
        rows = json.loads(subprocess.check_output(['node', '--input-type=module'], input=js.encode()))
        self.assertEqual(rows, [
            [10, 10000, 4125, 0, True, 'timer', 2000, 7000, 220000, 224000],
            [11, 234000, 4125, 0, True, 'ready', 1000, 1000, 4000, 5000],
            [12, 239000, 4125, 0, True, 'none', None, None, 1000, 1000]])
        sample = dict(musicWakes=rows, timedPromotions=1, parks=[[10, 224000, 1], [11, 5000, 1], [12, 1000, 0]])
        result = trial.summarize([{}, sample])
        self.assertEqual(result['causes'], dict(timer=1, ready=1, none=1))
        self.assertEqual(result['longest']['afterPromoteUs'], 222000)
        groups = trial.delays([{}, sample])
        self.assertEqual(groups['timer'], dict(count=1, over20ms=1, untilPriorityUs=2000,
                         dispatchUs=218000, continuationUs=4000, totalUs=224000, slowestUs=224000))
        self.assertEqual(groups['ready']['dispatchUs'], 3000)
        self.assertEqual(groups['unpromoted']['dispatchUs'], 1000)
        self.assertEqual(json.loads(json.dumps(result)), result)
        rows[-1][1] -= 5
        with self.assertRaisesRegex(ValueError, 'overlapping music'):
            trial.delays([{}, sample])

    def test_run_installs_only_temporary_routes(self):
        original = trial.outdoor_io.instrument_timer
        sample = dict(parks=[[1, 2000, 0]], timedPromotions=0,
                      musicWakes=[[1, 0, None, 0, False, 'none', None, None, 1700, 2000]])

        def launch(*args, engine, timer, packs):
            self.assertEqual((engine, timer, packs), ('cold', True, 'directory'))
            self.assertIs(trial.outdoor_io.instrument_timer, trial.instrument)
            return {'reload': {'soak': [{}, sample]}}

        with patch.object(trial.outdoor_io, 'run', launch):
            result = trial.run(None, None, None, None, 'directory')
        self.assertIs(trial.outdoor_io.instrument_timer, original)
        self.assertEqual(result['musicWake']['longest']['cause'], 'none')
        for i, invalid in [(0, 9), (3, 5), (4, True), (5, 'timer'), (6, 1), (8, 6000), (9, 5000)]:
            row = sample['musicWakes'][0].copy()
            row[i] = invalid
            with self.assertRaises(ValueError):
                trial.summarize([{}, dict(sample, musicWakes=[row])])
