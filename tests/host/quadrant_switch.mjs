import assert from 'node:assert/strict';
import {w,r,v,bytes,dest} from './stream_fixture.mjs';

// Start at the computed jump so each case runs with its caller's stack scratch.
for (const [site,base,join,targets] of [
  [0x8efb8a,0xb521e8,0x8efcb8,[0x8efb91,0x8efbd7,0x8efc1d,0x8efc60]],
  [0x8effea,0xb521f8,0x8f0118,[0x8efff1,0x8f0037,0x8f007d,0x8f00c0]],
  [0x909b84,0xb52fe8,0x909cb2,[0x909b8b,0x909bd1,0x909c17,0x909c5a]]
]) {
  for (const [index,target] of targets.entries()) {
    w.enter(site);
    r[0]=index;
    r[4]-=128;
    r[5]=dest-base;
    bytes.fill(0xcd,dest-1,dest+17);
    w.run(1);
    assert.equal(w.pc(),target);
    w.run(1);
    assert.equal(w.pc(),join);
    assert.deepEqual([0,4,8,12].map(offset=>v.getFloat32(dest+offset,true)),
      [(index&1)*.5,.5,(index>>1)*.5,.5]);
    assert.equal(bytes[dest-1],0xcd);
    assert.equal(bytes[dest+16],0xcd);
  }
}
console.log('All twelve quadrant switch entries and output bounds passed');
