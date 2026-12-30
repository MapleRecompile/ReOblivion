import json
import subprocess
import unittest

from tests.test_music_wake import modules
from tools.perf import music_port as trial, music_wake


class MusicPort(unittest.TestCase):
    def test_bounded_messages_and_background(self):
        routes = modules()
        trial.instrument(routes)
        soak = routes[music_wake.path_resume.SOAK][1]()
        self.assertLess(soak.index(b'musicPort.push('), soak.index(b'musicWakes.push('))
        subprocess.run(['node', '--input-type=module', '--check'], input=soak, check=True)
        graph = routes[music_wake.MEDIA][1]().decode()
        graph = graph.replace('  const playing=new Set();', '''  const playing=new Set();
  for (const i of [0,1]) playing.add({buffered(){
    wakeLead=Math.min(wakeLead,leads[i]);
    return leads[i]>=3;
  }});''')
        js = graph + """
import assert from 'node:assert/strict';
let now=1,leads=[6,3],send,dispatch,closed=0;
Object.defineProperty(globalThis,'performance',{value:{now:()=>now}});
globalThis.MessageChannel=class {
  port1={close(){closed++;}};
  port2={postMessage:value=>{
    assert.equal(value,null);
    assert.equal(send,undefined);
    send=()=>{send=undefined;this.port1.onmessage();};
  },close(){closed++;}};
};
globalThis.scheduler={postTask(fn,opts){
  assert.equal(opts.signal.priority,'background');
  return new Promise(resolve=>{dispatch=()=>{dispatch=undefined;fn();resolve();};});
}};
globalThis.TaskController=class {
  constructor(options){this.signal=options;}
  setPriority(value){assert.equal(value,'user-visible');this.signal.priority=value;}
};
globalThis.setTimeout=()=>assert.fail('unexpected timer');
const {service}=mediaGraph({define(){}},null,()=>now,()=>{});
const musicWakes=[],musicPort=[],parks=[];
async function check(streak,port,progress) {
  const start=now,prior=service.boosts();
  let done=false;
  const turn=service.park(now).then(()=>done=true);
  assert.equal(!!send,port);
  assert.equal(!!dispatch,!port);
  if (progress) service.onRead();
  await Promise.resolve();
  assert.equal(done,false);
  now++;
  (port?send:dispatch)();
  await turn;
  const frame=parks.length+1;
  assert.equal(service.isPort(),port);
  musicPort.push(service.isPort());
  const row=service.finishWake(frame,now);
  assert.equal(row[3],streak);
  musicWakes.push(row);
  parks.push([frame,1000,service.boosts()-prior]);
}
for(let i=0;i<4;i++) await check(i,true,false);
await check(4,false,false);
await check(4,false,true);
await check(0,true,true);
leads[1]=2.9999;
await check(0,false,true);
leads[1]=6;
await check(0,true,false);
assert.equal(closed,12);
assert.equal(service.boosts(),2);
console.log(JSON.stringify({parks,musicPort,musicWakes,timedPromotions:service.takeTimers()}));
"""
        sample = json.loads(subprocess.check_output(['node', '--input-type=module'], input=js.encode()))
        result = trial.summarize([{}, sample])
        self.assertEqual(result['port'], dict(count=6, totalUs=6000, over20ms=0, longestUs=1000))
        self.assertEqual(result['background']['count'], 3)
        sample['musicPort'][4] = True
        with self.assertRaisesRegex(ValueError, 'ineligible message'):
            trial.summarize([{}, sample])
        sample['musicPort'].pop()
        with self.assertRaisesRegex(ValueError, 'missing message policy'):
            trial.summarize([{}, sample])

    def test_real_channel_and_error_close(self):
        code = """
import assert from 'node:assert/strict';
import {musicPortTurn} from './tools/perf/music_port.mjs';
let entered=false,closed=0;
const turn=musicPortTurn(MessageChannel,()=>entered=true);
assert.equal(entered,false);
await turn;
assert.equal(entered,true);
class Failed {
  port1={close(){closed++;}};
  port2={postMessage:()=>this.port1.onmessageerror(),close(){closed++;}};
}
await assert.rejects(musicPortTurn(Failed,()=>assert.fail()),/message failed/);
assert.equal(closed,2);
"""
        subprocess.run(['node', '--input-type=module'], input=code.encode(), check=True, timeout=8)

    def test_packed_turn(self):
        from tools.analyze.pe import REPORT
        from tools.perf import camera_match, outdoor_io, path_resume, path_trial, sound_reads
        a, b = (json.loads((REPORT/name).read_bytes()) for name in (
            'outdoor-list-miss-compact-sound-io3-120s-1920x1080-7059923b76d0-local.json',
            'outdoor-list-miss-compact-port-io3-120s-1920x1080-7059923b76d0-local.json'))
        checks = [outdoor_io.evidence(d, 'list-miss') for d in (a, b)]
        with path_resume.lighting(True), path_trial.configuration('1'):
            camera = camera_match.compare(a, b)
        self.assertTrue(camera['comparable'])
        self.assertEqual(a['reload']['assets']['release'], b['reload']['assets']['release'])
        self.assertEqual(sound_reads.summarize(b)['reads'], 92)
        self.assertEqual(b['reload']['music']['underruns'], 0)
        self.assertEqual(b['musicResume']['totalUs'], 609900)
        self.assertEqual(a['musicResume']['totalUs'] - b['musicResume']['totalUs'], 5200)
        result = trial.summarize(b['reload']['soak'])
        self.assertEqual(result['port'], dict(count=79, totalUs=594200, over20ms=3, longestUs=165600))
        self.assertEqual(result['background']['count'], 2)
        self.assertEqual(result['wakes']['longest']['frame'], 5845)
        self.assertEqual(checks[1]['budget']['intervals'], 7076)
        self.assertEqual(set(checks[1]['timing']['status'].values()), {'fail'})
