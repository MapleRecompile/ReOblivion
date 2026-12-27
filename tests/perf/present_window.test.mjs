import test from 'node:test';
import assert from 'node:assert/strict';
import {presentWindow} from '../../tools/perf/metrics.mjs';

test('present windows exclude loading, include cross-boundary arrivals once and keep exact burst sizes',()=>{
  const times=[2,500,520,540,560,580,600,620];
  const transfers=[{at:10,kind:'arrival',bytes:1e6},{at:20,kind:'request',bytes:40},
    {at:500,kind:'arrival',bytes:40},{at:599,kind:'arrival',bytes:20},
    {at:600,kind:'arrival',bytes:100},{at:605,kind:'cancel',bytes:2}];
  const first=presentWindow(times,transfers,2,7);
  assert.equal(first.durationMs,100);
  assert.equal(first.cadence.fps,50);
  assert.equal(first.cadence.p95Ms,20);
  assert.equal(first.cadence.worst10sFps,null);
  assert.equal(first.arrived.bytes,60);
  assert.equal(first.arrived.windowsMs[100].peakBytes,60);
  assert.equal(presentWindow(times,transfers,7,8).arrived.bytes,100);
  assert.throws(()=>presentWindow(times,[],1,9),/bounds/);
  assert.throws(()=>presentWindow([1,4,3],[],1,3),/clock/);
  assert.throws(()=>presentWindow([1,1],[],1,2),/duration/);
});
