import assert from 'node:assert/strict';
import {dest as shape,v,slot,put,get} from './stream_fixture.mjs';

const list=shape+64,info=shape+96,out=shape+128,axis=shape+256;
const vertex=(p,x,y,z)=>[x,y,z,0].forEach((n,i)=>v.setFloat32(p+4*i,n,true));
const read=p=>[0,4,8].map(i=>v.getFloat32(p+i,true));
put(shape,0xa4dc78);
put(shape+16,list);
put(shape+20,2);
const vertices=[[-4,0,0],[0,2,0],[0,0,3],[1,0,0],[5,1,0],[0,-3,0]];
for (let i=0;i<2;i++) {
  const t=shape+512+i*128;
  put(list+8*i,t);
  put(t,0xa45504);
  v.setFloat32(t+12,0.125*(i+1),true);
  for(let j=0;j<3;j++) vertex(t+16*(j+1),...vertices[3*i+j]);
}
slot(shape,11,out);
assert.deepEqual(read(out),vertices[0]);
put(info+4,0xabababab);
slot(shape,7,info); // Slot 7 writes the count and flag via its out argument.
assert.equal(get(info),6);
assert.equal(get(info+4),0xababab01);
put(out+96,100);
assert.equal(slot(shape,8,out),out);
for (let j=0;j<6;j++) {
  assert.deepEqual(read(out+16*j),vertices[j]);
  assert.equal(v.getFloat32(out+16*j+12,true),j<3?0.125:0.25);
}
assert.equal(get(out+96),100);
for (const [direction,index] of [[1,4],[-1,0]]) {
  vertex(axis,direction,0,0);
  slot(shape,9,axis,out);
  assert.deepEqual(read(out),vertices[index]);
  assert.equal(v.getUint16(out+12,true)>>8,index<3?0:1);
  slot(shape,10,out+12,1,out+32);
  assert.deepEqual(read(out+32),vertices[index]);
  assert.equal(get(out+44),get(out+12));
}
console.log('Compound first vertex, six spheres, support and child key round trips passed');
