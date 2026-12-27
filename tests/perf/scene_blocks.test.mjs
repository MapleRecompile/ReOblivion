import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sceneBlocks} from '../../tools/perf/scene_blocks.mjs';

function mock() {
  let pc=0x401000;
  const limit=0x402000;
  return {
    run(n) {
      if (pc+n>limit) {pc=limit;return 2;}
      pc+=n;
      return 0;
    },
    last:()=>pc-1,
    pc:()=>pc
  };
}

test('sampling never consumes the next import or skips the exact end of a budget',()=>{
  const actual=mock(),ref=mock(),profile=sceneBlocks(actual,7);
  for (const n of [1,8,17,2,256,16,3796,1,2048]) {
    assert.equal(profile.run(n),ref.run(n));
    assert.equal(actual.pc(),ref.pc());
  }
  const stats=profile.snapshot();
  assert.equal(stats.distinct,stats.samples);
  assert.ok(stats.samples>500 && stats.samples<700);
  assert.deepEqual(stats.pages,[{pc:'0x401000',count:stats.samples}]);
  assert.ok(stats.blocks.every(b=>b.count===1 && Number(b.pc)<0x402000));
  assert.equal(stats.blocks.length,32);
});

test('short calls and long calls both contribute to deterministic block counts',()=>{
  const profile=sceneBlocks({run:n=>n>1?2:0,last:()=>0x403460},128);
  for (let i=0;i<65536;i++) assert.equal(profile.run(65536),2);
  const stats=profile.snapshot();
  assert.ok(stats.samples>425 && stats.samples<600);
  assert.equal(stats.blocks[0].count,stats.samples);
  for (const bad of [1,2.5,0,65537]) assert.throws(()=>sceneBlocks(mock(),bad),RangeError);
});
