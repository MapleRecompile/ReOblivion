// Exercise NiParticleSystem's scene entry, not just the bound helper.
// Provide the identity and zero vectors normally set up during startup.
import assert from 'node:assert/strict';
import {v,src,bytes,get,put,slot,dest as obj} from './stream_fixture.mjs';

const identity=[1,0,0,0,1,0,0,0,1];
const write=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+i*4,x,true));
const read=(p,count)=>Array.from({length:count},(_,i)=>v.getFloat32(p+i*4,true));
write(0xad0b10,identity);
write(0xb482d0,[0,0,0]);
put(obj,0xa3e5b8);
put(obj+0x208,src);
write(src+12,[1,2,-3,4]);
const parent=src+128;
write(parent+0x14c,[...identity,1,3,-7,2]);
for (const linked of [false,true]) for (const world of [0,1]) for (const scale of [0.5,1,2,4]) {
  const local=[...identity,10,-2,3,scale];
  put(obj+0x104,linked?parent:0);
  write(obj+0x118,local);
  bytes[obj+0x280]=world;
  put(obj+0x180,0xabababab);
  slot(obj,24,0,0);
  const s=linked?scale*2:scale;
  const [x,y,z]=world?[0,0,0]:linked?[21,-1,-1]:[10,-2,3];
  const expected=[...identity,x,y,z,s];
  assert.deepEqual(read(obj+0x14c,13),expected);
  assert.deepEqual(read(obj+0x108,4),[s+x,2*s+y,-3*s+z,4*s]);
  assert.deepEqual(read(obj+0x118,13),local);
  assert.equal(get(obj+0x180),0xabababab);
}
console.log('local and world particle scene transforms and scaled bounds passed');
