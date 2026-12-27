import assert from 'node:assert/strict';
import {bytes,cdecl,dest,get,put,v} from './stream_fixture.mjs';

// Exercise the guest registration helpers before calling through the
// resulting position-key table. Two different key types share the zero vector.
const first=dest,second=first+80,out=second+80;
for (const [key,register,handler,offset] of [
  [1,0x6ed010,0x6e9610,0],[2,0x6ea7c0,0x6e9f00,40],
  [3,0x6edf60,0x6ed700,52],[5,0x6f00c0,0x6e9610,0]
]) {
  cdecl(register,1,key);
  const entry=get(0xb4a570+4*key);
  assert.equal(entry,handler);
  for (const time of [0,0.25,0.5,1]) {
    bytes.fill(0,first,out+16);
    const a=[4,-1,0.25],b=[-1,2,3];
    if (offset) for (let i=0;i<3;i++) {
      v.setFloat32(first+offset+4*i,a[i],true);
      v.setFloat32(first+offset+12+4*i,b[i],true);
    }
    put(out-4,0x1234);
    bytes.fill(0xcd,out,out+16);
    v.setFloat32(out+16,time,true);
    cdecl(entry,get(out+16),first,second,out);
    assert.equal(get(out-4),0x1234);
    assert.equal(get(out+12),0xcdcdcdcd);
    assert.deepEqual(a.map((_,i)=>v.getFloat32(out+4*i,true)),offset?a.map((x,i)=>2*x+6*time*b[i]):[0,0,0]);
  }
}
console.log('Position-key second derivatives passed all four registrations and segment samples');
