import test from 'node:test';
import assert from 'node:assert/strict';
import {soakTiming} from './exterior_soak.mjs';

test('outdoor soak retains the interval between successive windows',()=>{
  const times=Array.from({length:601},(_,i)=>i*50+987);
  const first=soakTiming(times),next=soakTiming([times.at(-1),times.at(-1)+100,times.at(-1)+150]);
  assert.equal(first.intervals,600);
  assert.equal(first.ms,30000);
  assert.equal(first.worst10sFps,20);
  assert.equal(first.fps,20);
  assert.equal(first.low1Fps,20);
  assert.equal(next.longestMs,100);
  assert.equal(next.intervals,2);
  assert.equal(next.p95Ms,100);
  assert.equal(next.low1Fps,10);
  assert.ok(!('frame_ms' in first));
  for (const bad of [[1,2],[3,4,4],[1,NaN,3],[1,3,2]])
    assert.throws(()=>soakTiming(bad),/interval/);
});
