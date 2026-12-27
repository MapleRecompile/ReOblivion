import assert from 'node:assert/strict';
import {dest as shape,v,slot,put,get} from './stream_fixture.mjs';

const sections=shape+128,xf=shape+192,out=shape+288;
const floats=(p,list)=>list.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
const part=i=>shape+1024+i*512;
put(shape,0xa4f0dc);
put(shape+0x28,sections);
put(shape+0x30,2);
floats(shape+16,[1,2,0.5,0,0.125]);
floats(xf,[0,1,0,0,-1,0,0,0,0,0,1,0,10,-3,2,0]);
const points=[[1,2,3],[2,-1,-4],[-3,5,6],[-1,0,2],[2,6,1],[4,1,-2]];
for (const i of [0,1]) {
  const p=part(i);
  put(sections+8*i,p);
  put(sections+8*i+4,0x123450+i);
  put(p+8,3);
  put(p+0x1c,p+128);
  put(p+0x40,1);
  put(p+0x44,0);
  put(p+0x4c,p+256);
  floats(p+128,points.slice(i*3,i*3+3).flat());
  assert.equal(slot(shape,11,(i<<20)|9),0x123450+i);
}
put(out-4,100);
put(out+32,200);
slot(shape,3,xf,0x3e800000,out);
const f=v.getFloat32(0x9f4c34,true);
assert.ok(Math.abs(f-0.14287673)<1e-7);
const transformed=points.map(([x,y,z])=>[10-2*y*f,-3+x*f,2+0.5*z*f]);
for (let j=0;j<3;j++) {
  const axis=transformed.map(row=>row[j]);
  assert.ok(Math.abs(v.getFloat32(out+j*4,true)-(Math.min(...axis)-0.375))<1e-5);
  assert.ok(Math.abs(v.getFloat32(out+16+j*4,true)-(Math.max(...axis)+0.375))<1e-5);
}
assert.equal(get(out-4),100);
assert.equal(get(out+32),200);
// Skip the second section's repeated indices and return the end sentinel.
put(part(1)+256,0);
assert.equal(slot(shape,10,1<<20,out),0);
assert.equal(slot(shape,9,0),0xffffffff);
// Distinct strip indices must expose the first key of section 1 and
// construct its scaled child in the exact caller-provided buffer.
const indices=part(1)+256;
[0,1,2].forEach((i,j)=>v.setUint16(indices+j*2,i,true));
put(out+80,101);
assert.equal(slot(shape,9,0),1<<20);
assert.equal(slot(shape,10,1<<20,out),out);
assert.equal(get(out),0xa45504);
assert.equal(v.getFloat32(out+12,true),0.125);
for (let i=0;i<3;i++)
  for (let j=0;j<3;j++) {
    const value=v.getFloat32(out+16*(i+1)+4*j,true);
    assert.ok(Math.abs(value-points[3+i][j]*f*[1,2,0.5][j])<1e-5);
  }
assert.equal(get(out+80),101);
console.log('Mesh bounds, section keys, triangle vertices, filter and degenerate strip passed');
