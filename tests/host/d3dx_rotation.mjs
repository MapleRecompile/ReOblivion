import assert from 'node:assert/strict';
import {cdecl,v,bytes,rt,w,r,put} from './stream_fixture.mjs';

// 00895820 constructs a yaw/pitch rotation, transposes it in-place,
// then copies all 16 words into the indexed guest matrix array.
const base=0xb52af8;
bytes.fill(0xcd,base,base+256);
const q=0x3fc90fdb;
for (const [index,yaw,pitch,expected] of [
  [0,q,0,[0,0,1,0, 0,1,0,0, -1,0,0,0, 0,0,0,1]],
  [3,0,q,[1,0,0,0, 0,0,-1,0, 0,1,0,0, 0,0,0,1]]
]) {
  assert.equal(cdecl(0x895820,index,yaw,pitch)&255,1);
  expected.forEach((x,i)=>assert.ok(Math.abs(v.getFloat32(base+64*index+4*i,true)-x)<1e-6));
}
assert.equal(cdecl(0x895820,4,q,q)&255,0);
assert.ok(bytes.subarray(base+64,base+192).every(x=>x===0xcd));
for (const name of ['D3DXMatrixRotationYawPitchRoll','D3DXMatrixTranspose'])
  assert.equal(rt.stats().calls['d3dx9_27.dll!'+name],2);
console.log('original rotation and in-place transpose calls populate the selected guest matrices');

// Two directions are negated, transformed, normalized and stored with w=0.
w.enter(0x871a60);
r[6]=0;
r[4]-=0x200;
const sp=r[4];
const write=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
write(sp+0xc0,[0,1,0,0, -1,0,0,0, 0,0,1,0, 10,20,30,1]);
write(0xb523a0,[3,4,0,1, 0,0,2,1]);
for (let i=0;i<32 && w.pc()!==0x871ada;i++) rt.step(1);
assert.equal(w.pc(),0x871ada);
assert.equal(r[4],sp);
[0.8,-0.6,0,0, 0,0,-1,0].forEach((x,i)=>
  assert.ok(Math.abs(v.getFloat32(0xb51428+i*4,true)-x)<1e-6));
for (const name of ['D3DXVec3TransformNormal','D3DXVec3Normalize'])
  assert.equal(rt.stats().calls['d3dx9_27.dll!'+name],2);
console.log('original scene direction loop handles both transforms with balanced stdcall arguments');

// The active scene position branch passes a stack vector and the caller's matrix.
w.enter(0x8713d3);
r[4]=sp;
r[6]=16;
write(0xb52330,[2,3,4]);
write(sp+0xc0,[0,1,0,0, -1,0,0,0, 0,0,1,1, 13,18,26,1]);
put(sp+0x2c,sp+0xc0);
for (let i=0;i<10 && w.pc()!==0x871405;i++) rt.step(1);
assert.equal(w.pc(),0x871405);
assert.equal(r[4],sp);
assert.equal(r[0],sp+0x10);
assert.deepEqual([0,4,8].map(i=>v.getFloat32(sp+0x10+i,true)),[2,4,6]);
assert.equal(rt.stats().calls['d3dx9_27.dll!D3DXVec3TransformCoord'],1);
console.log('original scene position call applies translation and perspective division');

// Original exterior import thunk, then in-place normalization at 006C7658.
w.enter(0x974c14);
r[4]=sp-16;
[0x6c7658,sp+0x48,sp+0x58,sp+0xc0].forEach((x,i)=>put(sp-16+4*i,x));
write(sp+0x58,[3,4,0,0]);
write(sp+0xc0,[0,1,0,0, -1,0,0,0, 0,0,1,0, 10,20,30,1]);
for (let i=0;i<8 && w.pc()!==0x6c7658;i++) rt.step(1);
assert.equal(w.pc(),0x6c7658);
assert.equal(r[4],sp);
assert.equal(r[0],sp+0x48);
assert.deepEqual([0,4,8,12].map(i=>v.getFloat32(sp+0x48+i,true)),[-4,3,0,0]);
assert.equal(rt.stats().calls['d3dx9_27.dll!D3DXVec4Transform'],1);
for (let i=0;i<8 && w.pc()!==0x6c7665;i++) rt.step(1);
assert.equal(w.pc(),0x6c7665);
assert.equal(r[4],sp);
assert.ok(Math.abs(v.getFloat32(sp+0x48,true)+0.8)<1e-6);
