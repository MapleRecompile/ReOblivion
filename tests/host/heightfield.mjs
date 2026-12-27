import assert from 'node:assert/strict';
import {dest as shape,bytes,put,get,slot,v} from './stream_fixture.mjs';

const field=shape+128,vertices=shape+256,xf=shape+512,out=shape+640;
function vector(p,values) {
  values.forEach((n,i)=>v.setFloat32(p+4*i,n,true));
}
const read=p=>[0,4,8].map(i=>v.getFloat32(p+i,true));
put(shape,0xa4bf84);
put(shape+16,field);
vector(shape+20,[0.25]);
put(field,0xa40af4);
put(field+12,3);
put(field+16,3);
put(field+96,vertices);
vector(field+32,[2,3,4,0]);
vector(field+80,[4,-1,8,0]);
// A reversed row index selects heights at vertex offset +8.
for (let i=0;i<9;i++) vector(vertices+12*i,[0,0,i+1]);
let key=0;
for (const expected of [1,2,3,0x10000,0x10001,0x10002,0x10003,0xffffffff]) {
  key=slot(shape,9,key);
  assert.equal(key,expected);
}
for (const k of [0,1,0x10002,0x10003]) {
  bytes.fill(0xcc,out-4,out+68);
  assert.equal(slot(shape,10,k,out),out);
  assert.equal(get(out),0xa452d0);
  assert.equal(v.getFloat32(out+12,true),0.25);
  assert.equal(get(out-4),0xcccccccc);
  assert.equal(get(out+64),0xcccccccc);
  const x=k>>1&0x7fff,z=k>>>16;
  const point=(a,b)=>[2*a,3*(7+a-3*b),4*b];
  const a=point(x,z),b=point(x+1,z),c=point(x,z+1),d=point(x+1,z+1);
  assert.deepEqual([16,32,48].map(i=>read(out+i)),k&1?[d,b,c]:[a,c,b]);
}
vector(xf,[1,0,0,0,0,1,0,0,0,0,1,0,10,-5,2,0]);
bytes.fill(0xcc,out-4,out+36);
slot(shape,3,xf,0x3e000000,out);
// Heights 1..9 scaled by 3, with 0.125 tolerance plus 0.25 radius.
assert.deepEqual(read(field+80),[4,24,8]);
assert.deepEqual(read(out),[9.625,-2.375,1.625]);
assert.deepEqual(read(out+16),[14.375,22.375,10.375]);
assert.equal(get(out-4),0xcccccccc);
assert.equal(get(out+32),0xcccccccc);
// Repeat with the cached extent and no caller tolerance.
slot(shape,3,xf,0,out);
assert.deepEqual(read(out),[9.75,-2.25,1.75]);
assert.deepEqual(read(out+16),[14.25,22.25,10.25]);
