import assert from 'node:assert/strict';
import {cdecl,v,bytes,rt} from './stream_fixture.mjs';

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
