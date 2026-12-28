import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {timeline,captureSource,summarize} from '../../tools/perf/walk_threads.mjs';

test('split guest wall time on switches, awaits and consecutive Presents',()=>{
  let clock=0;
  const watch=timeline(()=>clock);
  watch.present(NaN);
  watch.select(2);
  watch.present(0);
  clock=1;
  watch.select(1);
  clock=4;
  watch.pause('io');
  clock=8;
  watch.resume();
  clock=10;
  watch.pause('yield');
  clock=11;
  watch.resume();
  clock=12;
  watch.present(1);
  let result;
  for (let i=2;i<=44;i++) {
    clock+=25;
    result=watch.present(i);
  }
  assert.equal(result.length,44);
  assert.deepEqual(result[0],{ms:{1:6,2:1,io:4,yield:1},switches:1,io:1,yield:1});
  assert.deepEqual(result[43],{ms:{1:25},switches:0,io:0,yield:0});
  assert.equal(watch.present(45),undefined);
  const record={names:{1:'Main'},frames:result};
  const motion={sample:{frames:result.map((_,i)=>({elapsedUs:i?25000:12000}))}};
  const summary=summarize(record,motion);
  assert.equal(summary.walk.guest,1);
  assert.equal(summary.walk.mainOverBudget,43);
  assert.equal(summary.afterFirst.main,1075);
  assert.equal(summary.afterFirst.switches,0);
  motion.sample.frames[3].elapsedUs+=1050;
  assert.throws(()=>summarize(record,motion),/interval 3/);
});

test('reject inconsistent traces and unexpected changes in instrumented sources',()=>{
  const watch=timeline();
  assert.throws(()=>watch.present(1),/sequence/);
  watch.present(0);
  assert.throws(()=>watch.select(1),/switch/);
  assert.throws(()=>watch.resume(),/resume/);
  watch.pause('io');
  assert.throws(()=>watch.select(2),/switch/);
  for (const [which,path] of [['scheduler','web/host/scheduler'],['trace','tools/trace'],['walk','tools/perf/walk_blocks']]) {
    const source=readFileSync(new URL('../../'+path+'.mjs',import.meta.url),'utf8');
    assert.match(captureSource(source,which),/globalThis.walkTime/);
    assert.throws(()=>captureSource(source+source,which),/unexpected/);
  }
});
