import { test } from 'node:test';
import assert from 'node:assert/strict';
import { createTelemetry } from '../../web/telemetry.mjs';
import { frameMetrics, ioMetrics, transferTimeline } from '../../tools/perf/metrics.mjs';

test('60 Hz content on 120 Hz display, including exact window endpoints', () => {
  let now = 0;
  const run = createTelemetry({ clock: () => now });
  for (let i = 0; i <= 14400; i++) {
    now = i * 1000 / 120;
    run.frame(i, Math.floor(i / 2));
  }
  const stats = frameMetrics(run.snapshot());
  assert.equal(stats.newFrames, 7201);
  assert.equal(stats.fps, 60);
  assert.equal(stats.worst10sFps, 60);
  assert.ok(Math.abs(stats.low1Fps - 60) < 1e-8);
  assert.equal(stats.overMs[16.67], 0);
});

test('empty, stale and repeated frames do not mask stalls', () => {
  let now = 0;
  const run = createTelemetry({ clock: () => now });
  for (const [i, id] of [0, 1, 1, null, 0, 2, 3].entries()) {
    now = i * 25;
    run.frame(i, id);
  }
  const stats = frameMetrics(run.snapshot());
  assert.deepEqual(stats.frame_ms, [25,100,25]);
  assert.equal(stats.p99Ms, 100);
  assert.equal(stats.maxConsecutiveMissedRefreshes, 5);
  assert.equal(stats.low1Fps, 10);
  assert.equal(stats.worst10sFps, null);
  assert.deepEqual(stats.overMs, {16.67:3,25:1,33.3:1,50:1,100:0});
  now = 10150;
  assert.equal(frameMetrics(run.snapshot()).worst10sFps, 0);
});

test('worst 10 seconds may fall strictly between grid points', () => {
  let now = 0;
  const run = createTelemetry({ clock: () => now });
  now = 43;
  run.frame(1, 1);
  now = 10044;
  run.frame(2, 2);
  now = 10100;
  assert.equal(frameMetrics(run.snapshot()).worst10sFps, 0);
});

test('network bursts, retries, partial arrivals, local hits and cancellations', () => {
  let now = 0;
  const run = createTelemetry({ clock: () => now });
  run.io(0, 'read', 999, {cache:'hit'});
  now = 98;
  run.io(1, 'request', 100);
  now = 102;
  run.io(2, 'request', 200);
  now = 110;
  run.io(1, 'arrival', 10);
  run.io(1, 'cancel', 90);
  now = 1098;
  run.io(1, 'request', 90);
  now = 1200;
  run.io(2, 'arrival', 200);
  now = 30000;
  const stats = ioMetrics(run.snapshot());
  assert.equal(stats.peakInFlightBytes, 300);
  assert.equal(stats.inFlightBytes, 90);
  assert.equal(stats.requested.bytes, 390);
  assert.equal(stats.arrived.bytes, 210);
  assert.equal(stats.requested.windowsMs[100].peakBytes, 300);
  assert.equal(stats.requested.windowsMs[1000].peakBytes, 300);
  assert.equal(stats.arrived.windowsMs[1000].peakBytes, 200);
  assert.equal(stats.arrived.windowsMs[5000].p95Bytes, 200);
  assert.deepEqual(stats.requested.windowsMs[30000], {peakBytes:390,p95Bytes:390,samples:1});
});

test('bounded snapshots preserve chronology, reject partial reports and clear old fields', () => {
  const run = createTelemetry({ clock: () => 0, trace:true, frameCapacity:2, ioCapacity:1 });
  run.frame(1, 1, {submit:0});
  run.io(1, 'read', 1, {asset:'a', cache:'hit'});
  const first = run.snapshot();
  run.frame(2, 2);
  run.frame(3, 3);
  run.io(3, 'read', 1);
  const last = run.snapshot();
  assert.equal(first.frames.events[0].submit, 0);
  assert.equal(first.io.events[0].cache, 'hit');
  assert.equal(last.frames.events[1].submit, undefined);
  assert.equal(last.io.events[0].asset, undefined);
  assert.deepEqual(last.frames.events.map(f => f.frameId), [2,3]);
  assert.equal(last.frames.dropped, 1);
  assert.throws(() => frameMetrics(last), /incomplete/);
  assert.throws(() => ioMetrics(last), /incomplete/);
});

test('monotonic clock, strict observation IDs and counter validation', () => {
  let now = 1;
  const run = createTelemetry({clock: () => now});
  run.frame(0, null, {submit:1});
  assert.equal('submit' in run.snapshot().frames.events[0], false);
  assert.throws(() => run.frame(0, 1), /order/);
  assert.throws(() => run.io(0, 'arrival', -1), /bytes/);
  now = 0;
  assert.throws(() => run.snapshot(), /monotonic/);
});

test('align reads, requests and outstanding bytes across empty 100 ms buckets', () => {
  const log=transferTimeline(10);
  log.read(10);
  log.transfer({at:109.9,kind:'request',bytes:120});
  log.transfer({at:110,kind:'arrival',bytes:20});
  log.read(112);
  log.transfer({at:310,kind:'request',bytes:50});
  log.transfer({at:310,kind:'cancel',bytes:30});
  log.transfer({at:312,kind:'arrival',bytes:120});
  const {bins,loadingUs,elapsedUs}=log.finish(145.25,515);
  assert.deepEqual(bins,[[120,0,120,1,0],[0,20,120,1,0],[0,0,100,0,0],
    [50,120,150,0,30],[0,0,0,0,0],[0,0,0,0,0]]);
  assert.equal(loadingUs,135250);
  assert.equal(elapsedUs,505000);
});

test('reject incomplete or non-monotonic network timelines', () => {
  const log=transferTimeline(10);
  log.transfer({at:12,kind:'request',bytes:10});
  assert.throws(()=>log.read(11),/clock/);
  assert.throws(()=>log.finish(11,20),/incomplete/);
  assert.throws(()=>log.transfer({at:20,kind:'arrival',bytes:11}),/missing/);
});
