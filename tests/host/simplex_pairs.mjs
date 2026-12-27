// Exercise the guest's bounded simplex dispatch independently of the
// broad phase. Run the point case through its vector subtraction.
import assert from 'node:assert/strict';
import {dest as a,w,v,r,get,put} from './stream_fixture.mjs';

const b=a+0x400,point=b+64;
const modes=[
  [0x82fe80,0x82fc90,0x82f761,0x82f71c],
  [0x82fda1,0x82f66f,0x82f61e],
  [0x82f8c5,0x82f63d],
  [0x82f894]
];
for (let i=0;i<=5;i++) for (let j=0;j<=5;j++) {
  w.enter(0x82f5d2);
  r[6]=a;
  r[7]=b;
  r[3]=point;
  put(a,i);
  put(b,j);
  put(a+0x170,99);
  put(r[4]+0x1c,0x3f800000);
  put(r[4]+0x20,1);
  assert.equal(w.run(1),0);
  if (w.pc()===0x82f60b) {
    assert.equal(w.run(1),0);
    assert.equal(w.pc(),0x82f610);
    assert.equal(w.run(1),0);
  }
  assert.equal(w.pc(),modes[i-1]?.[j-1]??0x82f9ca);
  assert.equal(get(a+0x170),0);
  assert.equal(get(r[4]+0x14),i+j);
  if (i===1 && j===1) {
    for (let k=0;k<4;k++) {
      v.setFloat32(point+4*k,7-k,true);
      v.setFloat32(a+0xa0+4*k,k+1,true);
    }
    for (let k=0;k<3 && w.pc()!==0x82f9cf;k++) assert.equal(w.run(1),0);
    assert.equal(w.pc(),0x82f9cf);
    assert.equal(r[0],0);
    assert.equal(get(a+0x174),1);
    assert.deepEqual([0,1,2,3].map(k=>v.getFloat32(a+0x120+4*k,true)),[6,4,2,0]);
  }
}
console.log('simplex dispatcher, default and point separation passed');
