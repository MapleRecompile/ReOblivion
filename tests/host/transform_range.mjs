import assert from 'node:assert/strict';
import {w,r,v,bytes,get,put,obj,dest,invoke} from './stream_fixture.mjs';

const data=obj+0x100,keys=data+0x100;
const f=p=>v.getFloat32(p,true);
const set=(p,x)=>v.setFloat32(p,x,true);
put(obj,0xa423f8);
const slot=get(get(obj)+0x80);
assert.equal(slot,0x776190);
function track(i,n,stride,address,t0,t1) {
  v.setUint16(data+8+i*2,n,true);
  bytes[data+0x1c+i]=stride;
  put(data+0x20+i*4,address);
  set(address,t0);
  set(address+(n-1)*stride,t1);
}
function check(start,end) {
  set(dest-4,-10);
  set(dest,25);
  set(dest+4,50);
  set(dest+8,-20);
  invoke(obj,slot,dest,dest+4);
  assert.deepEqual([-4,0,4,8].map(i=>f(dest+i)),[-10,start,end,-20]);
}
check(0,0);
put(obj+0x2c,data);
check(0,0);
track(1,3,16,keys,-1,4);
check(-1,4);
track(0,4,20,keys+0x80,-3,7);
check(-3,7);
track(2,2,8,keys+0x100,-2,9);
check(-3,9);
// XYZ rotation uses independent counts, strides and key pointers.
const xyz=keys+0x80;
put(data+0x10,4);
for (const [axis,n,lo,hi] of [[0,3,-5,5],[1,0,0,0],[2,2,0,11]]) {
  put(xyz+0x14+4*axis,n);
  bytes[xyz+0x2c+axis]=12;
  const p=keys+0x180+axis*0x40;
  put(xyz+0x30+axis*4,n?p:0);
  if (n) {set(p,lo);set(p+12*(n-1),hi);}
}
check(-5,11);
w.enter(0x7283ee);
const sp=r[4];
r[3]=obj;
assert.equal(w.run(1),0);
assert.deepEqual([w.pc(),r[1],get(sp-12),get(sp-8),get(sp-4)],[slot,obj,0x728402,sp+20,sp+16]);
for (let i=0;i<128 && w.pc()!==0x728402;i++) assert.equal(w.run(1),0);
assert.deepEqual([w.pc(),r[4],f(sp+20),f(sp+16)],[0x728402,sp,-5,11]);

// Spline slot 32 returns zeroes for the paired FLT_MAX/-FLT_MAX
// sentinel and the stored interval for any other pair.
for (const table of [0xa437a0,0xa43920]) {
  put(obj,table);
  const spline=get(table+0x80);
  assert.equal(spline,0x7ded50);
  set(obj+12,-2.5);
  set(obj+16,6.75);
  for (const [lo,hi,start,end] of [[f(0xa3a9dc),-f(0xa3a9dc),0,0],
    [0,-f(0xa3a9dc),-2.5,6.75],[f(0xa3a9dc),1,-2.5,6.75],[1,2,-2.5,6.75]]) {
    set(dest,lo);
    set(dest+4,hi);
    invoke(obj,spline,dest,dest+4);
    assert.deepEqual([-4,0,4,8].map(i=>f(dest+i)),[-10,start,end,-20]);
  }
}
