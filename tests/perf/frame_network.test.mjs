import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {summarize} from '../../tools/perf/frame_network.mjs';

const dir=new URL('../../reports/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const load=async file=>JSON.parse(await readFile(new URL(file,dir),'utf8'));

test('reproduce 100 ms timeline and align the load clock to Present timestamps',async()=>{
  const run=await load('scene-batched-60-streamed.json');
  const report=summarize(run);
  assert.deepEqual(report,await load('bandwidth.json'));
  const {scene,timeline}=report;
  assert.equal(scene.frame_ms.length,59);
  assert.equal(scene.frames[0].atUs,timeline.loadingUs+run.menuFrame.scene.present.atUs);
  assert.equal(scene.fps,59e6/(scene.frames.at(-1).atUs-scene.frames[0].atUs));
  assert.equal(scene.worst10sFps,null);
  assert.equal(scene.changedIntervals,59);
  assert.ok(report.reads>0);
  assert.ok(report.requested.windowsMs[1000].peakBytes<=2.25*1024**2);
  assert.ok(report.requested.windowsMs[5000].peakBytes<=10.25*1024**2);
  assert.equal(report.cache.warmReadBytes,0);
});

test('reject lost transfers, backwards clocks and missing bins',async()=>{
  const run=await load('scene-batched-60-streamed.json');
  const {timeline}=run.io;
  run.io.arrived.bytes++;
  assert.throws(()=>summarize(run),/totals/);
  run.io.arrived.bytes--;
  run.menuFrame.scene.sequence.rows[1].atUs=0;
  assert.throws(()=>summarize(run),/timestamp/);
  timeline.bins.pop();
  assert.throws(()=>summarize(run),/duration/);
});

test('exclude the first copy, preserve all timed swaps and withhold unobserved frame changes',async()=>{
  const run=await load('scene-timing-120-streamed.json');
  const report=summarize(run);
  assert.deepEqual(report,await load('timing-120-bandwidth.json'));
  const {scene}=report,rows=run.menuFrame.scene.sequence.rows;
  assert.equal(scene.firstSwap,2);
  assert.equal(scene.frame_ms.length,118);
  assert.equal(scene.fps,118e6/(rows.at(-1).atUs-rows[1].atUs));
  assert.equal(scene.endpointChanged,rows.at(-1).changed);
  assert.equal(scene.changedIntervals,null);
  assert.equal(scene.runUs,rows.at(-1).runUs-rows[1].runUs);
  assert.equal(scene.arrivedBytes,rows.at(-1).bytes-rows[1].bytes);
  rows[2].changed=0;
  assert.throws(()=>summarize(run),/endpoint/);
});

test('continuous clock accounting stops at the first guest Present and preserves I/O alignment',async()=>{
  const run=await load('scene-timing-119-streamed.json');
  const report=summarize(run);
  assert.deepEqual(report,await load('timing-119-bandwidth.json'));
  const {frames,frame_ms}=report.scene;
  assert.equal(frame_ms.length,117);
  for (const [i,dt] of frame_ms.entries()) {
    const elapsed=frames[i+1].runUs+frames[i+1].waitUs-frames[i].runUs-frames[i].waitUs;
    // All three clocks are sampled in rounded microseconds.
    assert.ok(elapsed>=0 && elapsed<=dt*1000+3.001);
  }
});
