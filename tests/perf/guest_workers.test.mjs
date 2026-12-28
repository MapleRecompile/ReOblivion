import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {guestWindows,requiredWork} from '../../tools/perf/guest_workers.mjs';

const row=(i,switches)=>({frame:i*2,threads:3,switches,elapsedMs:100*i,
  io:2,waits:0,waitMs:1,yieldMs:2,received:i*65536,
  timing:{intervals:2,ms:100,overMs:{'16.67':2}}});

test('work is bounded by changed windows, not by total thread count or initial switches',()=>{
  const stats=guestWindows([row(0,1000),row(1,1000),row(2,2000),row(3,2000)]);
  assert.deepEqual(stats.threadsSeen,[3]);
  assert.equal(stats.all.switches,1000);
  assert.equal(stats.all.fps,20);
  assert.equal(stats.noSwitch.intervals,4);
  assert.equal(stats.noSwitch.received,131072);
  assert.equal(stats.someSwitch.windows,1);
  assert.equal(stats.fpsWithoutSwitchedWindowsCost,30);
  assert.equal(stats.fpsWithoutExplicitIOWait,20.202);
  const switching=guestWindows([row(0,0),row(1,1)]);
  assert.equal(switching.fpsWithoutSwitchedWindowsCost,null);
  const quiet=guestWindows([row(0,10),row(1,10)]);
  assert.equal(quiet.fpsWithoutSwitchedWindowsCost,quiet.all.fps);
});

test('do not interpret resets or missing elapsed time as idle guest threads',()=>{
  assert.throws(()=>guestWindows([row(0,2),row(1,1)]),/inconsistent/);
  assert.throws(()=>guestWindows([row(0,2),row(2,2)]),/inconsistent/);
  assert.throws(()=>guestWindows([row(0,0),{...row(1,0),elapsedMs:0}]),/inconsistent/);
  assert.throws(()=>guestWindows([row(0,0)]),/missing/);
});

test('required parallel share counts the original CPU lane, with no clipping of infeasible values',()=>{
  const r=requiredWork(50);
  assert.equal(r.requiredReductionPct,66.667);
  assert.equal(r.requiredParallelPct[2],133.333);
  assert.equal(r.requiredParallelPct[3],100);
  assert.equal(r.requiredParallelPct[4],88.889);
  assert.equal(requiredWork(15).requiredReductionPct,0);
  assert.throws(()=>requiredWork(NaN),/wall time/);
});

test('recorded soak cross-checks raw frames, time, switch deltas and explicit waits',async()=>{
  const load=async name=>JSON.parse(await readFile(new URL(
    '../../reports/tes4-1.0.228-cb6aa2fb/'+name+'.json',import.meta.url),'utf8'));
  const {reload}=await load('exterior-chrome-soak-1800-local');
  const summary=await load('guest-workers');
  assert.equal(summary.wasmSha256,reload.wasmSha256);
  assert.deepEqual(guestWindows(reload.soak),summary.soak);
  assert.equal(summary.soak.all.intervals,31192);
  assert.equal(summary.soak.noSwitch.intervals,30549);
});
