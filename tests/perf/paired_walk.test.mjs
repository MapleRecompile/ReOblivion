import {test} from 'node:test';
import assert from 'node:assert/strict';
import {pairedDriver} from '../../tools/perf/paired_walk.mjs';
import {walkBlocks} from '../../tools/perf/walk_blocks.mjs';

for (const order of ['ABBA','BAAB']) test(order+' switches only after each complete Present',()=>{
  const runs=[];
  const {w,afterPresent}=pairedDriver({
    caller_count:i=>i+1,
    run_prefix(n) {runs.push('A');return n;},
    run(n) {runs.push('B');return n;}
  },order);
  const probe=walkBlocks(w,128,()=>0);
  function present(offset) {
    const sample=probe.present(offset,2,()=>({}));
    afterPresent(offset,sample);
    return sample;
  }
  present(NaN);
  assert.equal(probe.driver.run(700),700);
  present(0);
  let sample;
  for (let i=1;i<=44;i++) {
    assert.equal(probe.driver.run(i),i);
    assert.equal(probe.driver.run(888),888);
    sample=present(i);
  }
  assert.equal(probe.driver.run(222),222);
  assert.equal(runs.join(''),'B'.repeat(9)+[...order].map(c=>c+c).join('').repeat(10)+'B');
  assert.equal(sample.pattern,order);
  assert.equal(sample.entries,88);
  assert.deepEqual(sample.callerCounts,[1,2,3,4]);
});

test('reject missing driver and mismatched wrapper counts',()=>{
  assert.throws(()=>pairedDriver({},'ABBA'),/bad pairing/);
  const core={run(){},run_prefix(){}};
  assert.throws(()=>pairedDriver(core,'ABBB'),/bad pairing/);
  const {w,afterPresent}=pairedDriver(core,'ABBA');
  afterPresent(0);
  for (let i=1;i<44;i++) {w.run(1);afterPresent(i);}
  assert.throws(()=>afterPresent(44,{frames:Array(44).fill({entries:1})}),/unaccounted/);
});
