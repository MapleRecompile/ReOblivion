import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {instrument,walkBlocks} from '../../tools/perf/walk_blocks.mjs';

test('sample only the 44 full outdoor intervals without changing a stop or budget',()=>{
  let pc=0x410000,stop=Infinity,observed=0;
  const driver={
    run(n) {
      if (pc+n>stop) {pc=stop;return 2;}
      pc+=n;
      return 0;
    },
    last:()=>pc-1,pc:()=>pc
  };
  const probe=walkBlocks(driver,4),calls=()=>({foo:observed++?100:12});
  assert.equal(probe.driver.run(900),0);
  probe.present(NaN,100,calls);
  probe.present(0,100,calls);
  const start=pc;
  let result;
  for (let i=1;i<=44;i++) {
    stop=pc+31;
    assert.equal(probe.driver.run(100),2);
    stop=Infinity;
    assert.equal(probe.driver.run(10),0);
    result=probe.present(i,5,calls);
  }
  assert.equal(pc,start+44*41);
  assert.equal(result.entries,88);
  assert.equal(result.frames.length,44);
  assert.equal(result.frames.reduce((sum,row)=>sum+row.samples,0),result.samples);
  for (const [i,{pc,hits}] of result.distribution.entries()) {
    assert.equal(hits.length,44);
    assert.equal(hits.reduce((a,b)=>a+b),result.blocks[i].count);
    assert.equal(hits[Math.floor((Number(pc)-start)/41)],1);
  }
  assert.equal(result.draws,220);
  assert.equal(result.calls.total,88);
  assert.equal(observed,2);
  assert.ok(result.samples>0);
  assert.equal(result.targets.reduce((sum,[src,dst,a,b])=>{
    assert.ok(src>=start && src<pc);
    assert.equal(dst,src+1);
    return sum+a+b;
  },0),result.samples);
  assert.equal(probe.present(45,5,calls),undefined);
  assert.equal(observed,2);
});

test('reject discontinuous intervals and missing or ambiguous hook locations',async()=>{
  const probe=walkBlocks({});
  assert.throws(()=>probe.present(1,0,()=>({})),/missing walk start/);
  probe.present(0,0,()=>({}));
  assert.throws(()=>probe.present(2,0,()=>({})),/non-consecutive/);
  const source=await readFile(new URL('../../tools/trace.mjs',import.meta.url),'utf8');
  assert.match(instrument(source),/createRuntime\(walkProbe.driver,/);
  assert.throws(()=>instrument(source+source),/unexpected trace/);
  assert.throws(()=>instrument(''),/unexpected trace/);
});

test('timing uses one clock reading per Present and never splits a driver entry',()=>{
  const runs=[];
  let time=1;
  const probe=walkBlocks({run(n){runs.push(n);return 0;}},128,()=>time);
  probe.present(0,1,()=>({}));
  let result;
  for (let i=1;i<=44;i++) {
    probe.driver.run(65536);
    time+=i;
    result=probe.present(i,2,()=>({}));
  }
  assert.deepEqual(runs,new Array(44).fill(65536));
  assert.equal(result.frames.length,44);
  assert.deepEqual(result.frames[43],{entries:1,draws:2,elapsedUs:44000});
  assert.equal(result.samples,undefined);
});

test('steady-state sampling discards the entire first outdoor interval',()=>{
  const driver={run:()=>0,last:()=>0x401000,pc:()=>0x401004};
  const probe=walkBlocks(driver,8,undefined,1);
  let n=0;
  const calls=()=>({a:n});
  probe.present(0,500,calls);
  probe.driver.run(65536);
  n=500;
  probe.present(1,500,calls);
  let result;
  for (let i=2;i<=44;i++) {
    probe.driver.run(100);
    n++;
    result=probe.present(i,2,calls);
  }
  assert.equal(result.entries,43);
  assert.equal(result.intervals,43);
  assert.equal(result.frames.length,43);
  assert.equal(result.draws,86);
  assert.equal(result.calls.total,43);
  assert.equal(result.distribution[0].hits.length,43);
  assert.equal(result.samples,result.frames.reduce((sum,row)=>sum+row.samples,0));
});
