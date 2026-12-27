import assert from 'node:assert/strict';
import {w,r,bytes,get,put} from './stream_fixture.mjs';

const targets=new Set();
for (const pass of [...Array(400).keys(),0x7fffffff,0x80000000,0xffffffff]) {
  w.enter(0x8a6b3f);
  const sp=r[4];
  put(sp+24,pass);
  const low=pass>=78 && pass<=141,high=pass>=154 && pass<=398;
  const goal=low?0x8a6b60:high?0x8a6cea:pass===148?0x8a6cbe:0x8a6fdf;
  for (let i=0;i<4 && w.pc()!==goal;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),goal);
  assert.equal(r[4],sp);
  if (!low && !high) continue;
  const index=bytes[(low?0x8a70a0-78:0x8a7110-154)+pass];
  assert.equal(w.run(1),0);
  assert.equal(r[low?0:2],index);
  assert.equal(w.pc(),get((low?0x8a706c:0x8a70e0)+4*index));
  targets.add(w.pc());
  if (pass!==100) continue;
  assert.equal(w.pc(),0x8a6ba6);
  [r[3],r[5],r[6],r[7]]=[11,22,33,44];
  put(sp+0x58,55);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x927690);
  assert.equal(r[1],11);
  assert.equal(r[4],sp-20);
  assert.deepEqual([0,4,8,12,16].map(i=>get(r[4]+i)),[0x8a6bb5,33,55,22,44]);
}
assert.equal(targets.size,24);
assert(targets.has(0x8a6fdf));
console.log('403 secondary pass selectors, 24 table targets and original call arguments passed');
