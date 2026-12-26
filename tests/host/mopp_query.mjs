import assert from 'node:assert/strict';
import {bytes,dest,get,put,w,r,invoke} from './stream_fixture.mjs';

// Stop on entry to each arm before it interprets additional bytecode.
const program=dest+512,query=dest+128,segment=dest+256;
const targets=new Set();
for (let opcode=0;opcode<256;opcode++) {
  bytes[program]=opcode;
  w.enter(0x8329f0);
  r[1]=dest;
  put(r[4]+4,query);
  put(r[4]+8,program);
  put(r[4]+12,segment);
  for (let i=0;i<8 && w.pc()!==0x832a12;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x832a12);
  assert.equal(w.run(1),0);
  if (opcode<=107) {
    assert.equal(w.pc(),0x832a26);
    assert.equal(w.run(1),0);
    const pick=bytes[0x83382c+opcode];
    assert.equal(w.pc(),get(0x8337ac+4*pick));
    if (opcode===40) assert.equal(w.pc(),0x8331dc);
    targets.add(w.pc());
  } else assert.equal(w.pc(),0x833632);
}
assert.equal(targets.size,32);
for (const opcode of [0,38,39,40]) {
  bytes.set([opcode,1,2,0],program);
  invoke(dest,0x8329f0,query,program,segment);
  assert.deepEqual([...bytes.slice(program,program+4)],[opcode,1,2,0]);
}
console.log('MOPP 256 opcode routes, 32 destinations and three axis tests passed');
