// Verify all entry sizes, then follow the four-point test to its return
// or to the original three-point path for a degenerate tetrahedron.
import assert from 'node:assert/strict';
import {dest as solver,w,r,put,get,v,invoke,bytes} from './stream_fixture.mjs';

const count=solver+128,vertices=solver+160,out=solver+240,status=solver+320;
put(solver+0x68,vertices);
put(solver+0x6c,count);
const paths=[0x84556e,0x84552c,0x8454e2,0x845457,0x845399];
function enter(n) {
  w.enter(0x845370);
  r[1]=solver;
  put(r[4]+4,out);
  put(r[4]+8,status);
  put(count,n);
  for (let i=0;i<2;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),paths[n]);
  assert.equal(r[3],out);
}
for (const n of [0,1,2,3,4]) enter(n);
for (const n of [5,0x80000000,0xffffffff]) {
  put(count,n);
  put(status,99);
  assert.equal(invoke(solver,0x845370,out,status),1);
  assert.equal(get(status),3);
  assert.equal(get(count),n);
}

v.setFloat32(solver+0x50,0.25,true);
for (const scale of [1,4]) for (const z of [-1,-.5,0,.25,.5,1]) {
  [0,0,0,0, scale,0,0,0, 0,scale,0,0, 1,1,z,0].forEach((x,i)=>v.setFloat32(vertices+4*i,x,true));
  put(status,99);
  bytes.fill(0xcc,out-4,out+48);
  if (Math.abs(z)>.5) {
    put(count,4);
    assert.equal(invoke(solver,0x845370,out,status),0);
    assert.equal(get(status),0);
    assert.equal(get(count),4);
  } else {
    enter(4);
    for (let i=0;i<6 && w.pc()!==paths[3];i++) assert.equal(w.run(1),0);
    assert.equal(w.pc(),paths[3]);
    assert.equal(get(count),3);
    assert.equal(get(status),99);
  }
  assert.ok(bytes.subarray(out-4,out+48).every(b=>b===0xcc));
}
console.log('simplex size dispatch, invalid counts and scale-independent plane threshold passed');
