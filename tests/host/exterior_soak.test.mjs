import test from 'node:test';
import assert from 'node:assert/strict';
import {soakTiming,pairedFrames} from './exterior_soak.mjs';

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

test('soak only switches kernels between frames, resets timing deltas and restores the driver',()=>{
  const normal=()=>-1,driver={run:normal};
  const trial=pairedFrames(driver,{run_prefix:n=>n+1,run:n=>n+2});
  assert.throws(()=>trial.record(1,2,0,0),/incomplete/);
  const order=[];
  for (let i=0;i<10;i++) {
    order.push(driver.run(10));
    driver.run(2);
    trial.record(40+i,700,0.5*i,i);
  }
  assert.deepEqual(order,[11,12,12,11,12,11,11,12,11,12]);
  const {pattern,rows}=trial.take();
  assert.equal(pattern,'ABBABAAB');
  assert.equal(rows.length,10);
  assert.deepEqual(rows[9],[49000,2,700,500,1000]);
  assert.equal(driver.run(2),3);
  trial.record(35,675,1,0);
  assert.deepEqual(trial.take().rows,[[35000,1,675,1000,0]]);
  trial.restore();
  assert.equal(driver.run,normal);
  assert.throws(()=>pairedFrames(driver,{run:normal,run_prefix:normal}),/distinct/);
});
