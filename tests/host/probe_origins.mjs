// Run all six guest origin calculations up to the shared physics conversion.
import assert from 'node:assert/strict';
import {dest,w,r,v,put} from './stream_fixture.mjs';

const vec=(p,xyz)=>xyz.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
const read=p=>[0,4,8].map(i=>v.getFloat32(p+i,true));
const position=dest+64;
put(dest+12,position);
vec(position,[5,-10,100]);
const origins=[[5,-10,112],[5,-10,104],[7,-6,118],[1,-8,108],[7,-6,114],[1,-8,104]];
for (const index of [0,1,2,3,4,5,6,0xffffffff]) {
  w.enter(0x670f35);
  r[5]=dest;
  r[7]=index;
  const sp=r[4]-=0x400;
  vec(sp+0x18,[2]);
  vec(sp+0x30,[12,0,8]);
  vec(sp+0x3c,[1,2,3]);
  vec(sp+0x48,[-2,1,-2]);
  for (let i=0;i<6 && w.pc()!==0x671144;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x671144);
  assert.deepEqual(read(sp+0x1c),origins[index]??[5,-10,100]);
  assert.deepEqual(read(position),[5,-10,100]);
  assert.equal(r[4],sp);
}
console.log('six query origins, unsigned guards and unchanged source passed');
