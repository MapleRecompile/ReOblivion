import assert from 'node:assert/strict';
import {w,r,rt,put,get,v,dest} from './stream_fixture.mjs';

const parameter=dest+128,renderer=dest+512;
const write=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
put(dest+0x2c,renderer);
write(renderer+0x940,[1,0,0,0, 0,1,0,0, 0,0,1,0, 2,3,4,1]);
write(renderer+0x980,[2,0,0,0, 0,3,0,0, 0,0,4,0, 0,0,0,1]);
write(renderer+0x9c0,[0,1,0,0, -1,0,0,0, 0,0,1,0, 0,0,0,1]);
const product=[0,2,0,0, -3,0,0,0, 0,0,4,0, -9,4,16,1];
const inverse=[0,-1/3,0,0, .5,0,0,0, 0,0,.25,0, -2,-3,-4,1];
const targets=new Set();
for (const selector of [...Array(90).keys(),0xffffffff]) {
  w.enter(0x8b2bc0);
  r[1]=dest;
  put(r[4]+8,parameter);
  put(parameter+16,selector);
  assert.equal(w.run(1),0);
  if (selector===0 || selector>88) {
    assert.equal(w.pc(),0x8b36d8);
    continue;
  }
  assert.equal(w.pc(),0x8b2beb);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),get(0x8b36e8+r[1]*4));
  targets.add(w.pc());
  if (![11,12,23,24].includes(selector)) continue;
  assert.equal(w.pc(),0x8b2e7e);
  const sp=r[4],transpose=selector>=23,expected=selector%2?product:inverse;
  const end=transpose?0x8b2f76:0x8b3114;
  for (let i=0;i<64 && w.pc()!==end;i++) rt.step(1);
  assert.equal(w.pc(),end);
  assert.equal(r[4],sp);
  for (let i=0;i<16;i++) {
    const value=v.getFloat32(sp+64+4*i,true);
    assert.ok(Math.abs(value-expected[transpose?(i%4)*4+(i>>2):i])<1e-6,`${selector}[${i}]=${value}`);
  }
}
assert.equal(targets.size,26);
const {calls}=rt.stats();
for (const [name,n] of [['Multiply',8],['Inverse',2],['Transpose',2]])
  assert.equal(calls['d3dx9_27.dll!D3DXMatrix'+name],n);
console.log('88 parameter selectors and four original world/view/projection matrix variants passed');
