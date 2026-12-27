import assert from 'node:assert/strict';
import {dest,bytes,put,get,slot,v} from './stream_fixture.mjs';

// Empty broad-phase handles return the collector's current closest
// fraction directly. Exercise both signs of the handle-relative offset.
const visitor=dest+16,handle=visitor+256,output=handle+256;
put(visitor,0xa402b8);
put(visitor+12,output);
v.setFloat32(output+20,.625,true);
for (const delta of [-16,16]) {
  bytes[handle+5]=delta;
  put(handle+delta,0);
  const before=bytes.slice(visitor,output+64);
  slot(visitor,1,handle,3);
  assert.deepEqual(bytes.slice(visitor,output+64),before);
}
const shape=visitor,child=visitor+128,ray=handle,flag=output+128;
function vec(p,items) {items.forEach((x,i)=>v.setFloat32(p+4*i,x,true));}
put(shape,0xa4b138);
put(shape+12,child);
vec(shape+32,[1,0,0,0,0,1,0,0,0,0,1,0,10,0,0,0]);
vec(ray,[12,0,0,0,8,0,0,0]);
put(child,0xa4dc78);
for (const obj of [child,shape]) {
  bytes.fill(0xcc,flag-1,flag+2);
  assert.equal(slot(obj,5,flag,ray,output),flag);
  assert.deepEqual([...bytes.slice(flag-1,flag+2)],[204,0,204]);
  assert.equal(v.getFloat32(output+20,true),.625);
}
put(child,0xa45f80);
vec(child+16,[1,1,1,0]);
assert.equal(slot(shape,5,flag,ray,output),flag);
assert.equal(bytes[flag],1);
assert.equal(v.getFloat32(output+20,true),.25);
assert.equal(v.getFloat32(output,true),1);
assert.equal(get(output+16),0xffffffff);
console.log('Two empty handles, direct and transformed misses, and translated box hit passed');
