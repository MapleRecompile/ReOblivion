import assert from 'node:assert/strict';
import {w,r,bytes,get,put} from './stream_fixture.mjs';

const cases=new Set();
for (const selector of [...Array(416).keys(),0x80000000,0xffffffff]) {
  w.enter(0x87260b);
  const sp=r[4];
  put(sp+0x14,selector);
  assert.equal(w.run(1),0);
  if (selector>=415) {
    assert.equal(w.pc(),0x873c5d);
    assert.equal(r[0],selector);
    continue;
  }
  assert.equal(w.pc(),0x87261a);
  assert.equal(w.run(1),0);
  const index=bytes[0x873fb0+selector];
  assert.equal(r[0],index);
  assert.equal(w.pc(),get(0x873c74+4*index));
  assert.equal(r[4],sp);
  cases.add(w.pc());
  if (selector===96) {
    assert.equal(index,71);
    assert.equal(w.pc(),0x87302e);
    [r[3],r[5],r[6],r[7]]=[11,22,33,44];
    put(sp+0x70,55);
    assert.equal(w.run(1),0);
    assert.equal(w.pc(),0x8ed080);
    assert.equal(r[1],44);
    assert.equal(r[4],sp-20);
    assert.deepEqual([0,4,8,12,16].map(i=>get(r[4]+i)),[0x87303d,22,55,33,11]);
  }
}
assert.equal(cases.size,207);
assert(cases.has(0x873c5d));
console.log('415 scene selectors, unsigned default and original offscreen call arguments passed');
