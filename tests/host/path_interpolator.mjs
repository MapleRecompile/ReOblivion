import assert from 'node:assert/strict';
import {v,bytes,put,dest,slot} from './stream_fixture.mjs';

const obj=dest,out=obj+128;
const sample=time=>slot(obj,19,time,0,out)&255;
const read=()=>Array.from({length:8},(_,i)=>v.getFloat32(out+4*i,true));
bytes.fill(0,obj,out+32);
put(obj,0xa429e0);
put(obj+8,0x3f800000);
const xyz=[1,-2,3],rotation=[0,0,0,1];
xyz.forEach((x,i)=>v.setFloat32(obj+0x4c+4*i,x,true));
rotation.forEach((x,i)=>v.setFloat32(obj+0x3c+4*i,x,true));
for (const follow of [false,true]) {
  put(obj+12,follow?32:0);
  for (let i=0;i<8;i++) v.setFloat32(out+i*4,9,true);
  assert.equal(sample(0x3f800000),1);
  assert.deepEqual(read(),[...xyz,...(follow?rotation:[9,9,9,9]),9]);
  const before=read();
  assert.equal(sample(0x40000000),0);
  assert.deepEqual(read(),before);
}
console.log('NiPathInterpolator cached translation, optional rotation and missing path passed');
