import assert from 'node:assert/strict';
import {w,r,bytes,get,put} from './stream_fixture.mjs';

const targets=new Set();
for (const pass of [0,75,...Array.from({length:222},(_,i)=>76+i),0x80000000,0xffffffff]) {
  w.enter(0x8a3a25);
  const sp=r[4];
  put(sp+20,pass);
  assert.equal(w.run(1),0);
  if (pass<76 || pass>296) {
    assert.equal(w.pc(),0x8a4247);
    assert.equal(r[0],(pass-76)>>>0);
    continue;
  }
  assert.equal(w.pc(),0x8a3a37);
  assert.equal(w.run(1),0);
  const index=bytes[0x8a4374+pass-76];
  assert.equal(r[0],index);
  assert.equal(w.pc(),get(0x8a4280+4*index));
  assert.equal(r[4],sp);
  targets.add(w.pc());
  if (pass!==98) continue;
  assert.equal(w.pc(),0x8a3b0a);
  [r[3],r[5],r[6],r[7]]=[11,22,33,44];
  put(sp+0x50,55);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x91bef0);
  assert.equal(r[1],22);
  assert.equal(r[4],sp-20);
  assert.deepEqual([0,4,8,12,16].map(i=>get(r[4]+i)),[0x8a3b19,33,55,11,44]);
}
assert.equal(targets.size,61);
assert(targets.has(0x8a4247));
console.log('221 scene pass IDs, unsigned guards, 61 targets and original call arguments passed');
