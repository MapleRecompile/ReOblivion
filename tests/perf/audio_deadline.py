"""Exercise the actual disposable routes using a deterministic Worker queue."""
import json
import subprocess
import unittest

from tests.test_music_wake import modules
from tools.perf import audio_deadline as trial


class AudioDeadline(unittest.TestCase):
    def test_first_task_then_timers_and_background(self):
        for continuation in (False, True):
            with self.subTest(continuation=continuation):
                self.check_policy(continuation)

    def check_policy(self, continuation):
        routes = modules()
        trial.instrument(routes, continuation=continuation)
        soak = routes[trial.music_wake.path_resume.SOAK][1]()
        subprocess.run(['node', '--input-type=module', '--check'], input=soak, check=True)
        self.assertIn(b'musicDirect:musicDirect.splice(0)', soak)
        self.assertLess(soak.index(b'musicDirect.push('), soak.index(b'musicWakes.push('))
        self.assertEqual(b'musicContinuation:true' in soak, continuation)
        graph = routes[trial.music_wake.MEDIA][1]().decode()
        graph = graph.replace('  const playing=new Set();', '''  const playing=new Set();
  for (const i of [0,1]) playing.add({buffered(){
    wakeLead=Math.min(wakeLead,leads[i]);
    return leads[i]>=3;
  }});''')
        js = graph + '\nconst continuation='+json.dumps(continuation)+';\n' + """
import assert from 'node:assert/strict';
let now=0,alarm,dispatch,priority,leads=[6,5];
Object.defineProperty(globalThis,'performance',{value:{now:()=>now}});
globalThis.scheduler={yield() {
  assert.equal(continuation,true);
  assert.equal(dispatch,undefined);
  priority='continuation';
  return new Promise(resolve=>{dispatch=()=>{dispatch=undefined;resolve();};});
},postTask(fn,opts) {
  assert.equal(dispatch,undefined);
  priority=opts.priority??opts.signal.priority;
  return new Promise(resolve=>{dispatch=()=>{dispatch=undefined;fn();resolve();};});
}};
globalThis.TaskController=class {
  constructor(options){this.signal=options;}
  setPriority(value){assert.equal(priority,'background');priority=value;}
};
globalThis.setTimeout=(cb,ms)=>{assert.equal(ms,2);alarm=cb;return cb;};
globalThis.clearTimeout=cb=>{assert.equal(cb,alarm);alarm=undefined;};
const {service}=mediaGraph({define(){}},null,()=>now,()=>{});
const musicWakes=[],musicDirect=[],parks=[];
async function check(streak,direct,timed,action) {
  const start=now,prior=service.boosts(),pending=service.park(start);
  const initial=direct?(continuation?'continuation':'user-visible'):'background';
  assert.equal(priority,initial);
  assert.equal(!!alarm,timed);
  now+=3;
  if (action==='timer') alarm();
  if (action==='read') service.onRead();
  assert.equal(priority,action && !direct?'user-visible':initial);
  now++;
  dispatch();
  await pending;
  assert.equal(alarm,undefined);
  const frame=parks.length+1;
  musicDirect.push(service.directWake());
  const row=service.finishWake(frame,now);
  assert.equal(musicDirect.at(-1),direct);
  assert.equal(row[3],streak);
  assert.equal(row[4],timed);
  musicWakes.push(row);
  parks.push([frame,(now-start)*1000,service.boosts()-prior]);
}
await check(0,true,false);
for (let i=1;i<4;i++) await check(i,false,true,'timer');
await check(4,false,false);
await check(4,false,false,'read');
await check(0,true,false,'read');
leads[1]=4.9999;
await check(0,false,true,'read');
leads[1]=2.999;
await check(0,false,false);
leads[1]=6;
await check(0,true,false);
assert.equal(service.boosts(),5);
console.log(JSON.stringify({musicWakes,musicDirect,parks,timedPromotions:service.takeTimers()}));
"""
        sample = json.loads(subprocess.check_output(['node', '--input-type=module'], input=js.encode()))
        self.assertEqual(trial.summarize([{}, sample]),
                         dict(count=3, totalUs=12000, slowestUs=4000, over20ms=0))
        sample['musicDirect'][1] = True
        with self.assertRaisesRegex(ValueError, 'invalid direct'):
            trial.summarize([{}, sample])
        sample['musicDirect'].pop()
        with self.assertRaisesRegex(ValueError, 'missing direct'):
            trial.summarize([{}, sample])
