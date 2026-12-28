import {test} from 'node:test';
import assert from 'node:assert/strict';
import {analyze} from '../../tools/perf/state_access.mjs';

function run(stream,guarded=false) {
  return analyze(stream,256,160,1024,4096,guarded);
}

test('partial replacements must cover the original store without a read',()=>{
  assert.equal(run([256,20,256,18,258,18]).gpr.overwritten,1);
  const row=run([256,20,257,1,256,18,258,18]).gpr;
  assert.equal(row.overwritten,0);
  assert.equal(row.repeatLoads,1);
  assert.equal(run([256,18,256,4]).gpr.repeatLoads,0);
});

test('unknown observers bound both models and guest operations bound strict only',()=>{
  for (const guarded of [true,false]) {
    assert.equal(run([292,20,0,0,292,20],guarded).flags.overwritten,0);
    assert.equal(run([288,20,1024,4,288,4],guarded).eip.repeatLoads,+guarded);
    assert.equal(run([160,20,160,20],guarded).previous.overwritten,1);
    assert.equal(run([288,20,286,8,288,4],guarded).eip.repeatLoads,0);
  }
});
