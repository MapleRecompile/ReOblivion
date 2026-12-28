import assert from 'node:assert/strict';
import test from 'node:test';
import {assess} from '../../tools/perf/worker_time_trace.mjs';

function trial() {
  const marks=[],elapsed=[];
  let ts=1000000,cpu=5000;
  function mark(key,tid,ts,tts) {marks.push({key,pid:12,tid,ts,tts});}
  for (let i=0;i<6;i++) {
    const sleep=i%2;
    mark('w'+i+'a',81,ts,cpu);
    if (sleep) {
      mark('m'+i+'a',90,ts+1000,ts);
      mark('m'+i+'b',90,ts+23000,ts+21000);
    }
    const ms=sleep?56:43;
    elapsed.push(ms);
    cpu+=sleep?200:40000;
    ts+=ms*1000;
    mark('w'+i+'b',81,ts,cpu);
  }
  return {marks,elapsed};
}

test('CPU deltas belong to one Worker even with simultaneous page activity',()=>{
  const {marks,elapsed}=trial();
  const result=assess(marks.reverse(),elapsed);
  assert.equal(result.trusted,true);
  assert.equal(result.withThreadTime,18);
  assert.deepEqual(result.frames.map(f=>f.cpuUs),[40000,200,40000,200,40000,200]);
  assert.equal(result.frames[1].mainUs,21000);
});

test('missing marks, thread changes, wall drift or process CPU do not pass',()=>{
  for (const bad of [
    m=>m.pop(),m=>{m[0]=m[1];},m=>{delete m[0].tts;},
    m=>{m[1].tid=77;},m=>{m[4].pid=88;},m=>{m[0].ts-=4000;},
    m=>{m[5].tts=m[2].tts+20000;},m=>{m[4].tts=m[3].tts;},
    m=>{for (const row of m) row.tts=0;},
    m=>{for (const row of m) row.tid=81;},
    m=>{m[2].tts=m[1].tts-1;}
  ]) {
    const {marks,elapsed}=trial();
    bad(marks);
    const result=assess(marks,elapsed);
    assert.equal(result.trusted,false);
    assert.ok(result.reason);
  }
});
