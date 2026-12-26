// Execute registration and the two-stage collision agent selector in guest code.
import assert from 'node:assert/strict';
import {w,r,get,put,bytes,dest} from './stream_fixture.mjs';

const dispatcher=dest,info=dest+0x2000,input=info+64,left=input+32,right=left+32;
const shapeA=right+32,shapeB=shapeA+128,contact=shapeB+128,entry=contact+256,data=entry+32;
w.enter(0x7c3500);
r[1]=dispatcher;
const sp=r[4];
assert.equal(w.run(50000),1,'registration stopped at '+w.pc().toString(16));
assert.equal(r[4],sp+4);
assert.equal(get(dispatcher+0xe90),2);
const records=dispatcher+0x1694;
assert.equal(get(records),0x7c34e0);
assert.deepEqual(Array.from({length:11},(_,i)=>get(records+52+4*i)),[
  0x81d2a0,0x81d1d0,0,0x81d240,0x81d260,0x81d280,0x81d1e0,0x81d200,0x81d220,0,0x81d1a0]);
for (const offset of [0xe94,0x1294]) {
  for (let a=0;a<32;a++) for (let b=0;b<32;b++) {
    assert.equal(bytes[dispatcher+offset+a*32+b],a && b?1:0);
  }
}
put(info,dispatcher);
[left,right,info,contact].forEach((x,i)=>put(input+4*i,x));
put(left,shapeA);
put(right,shapeB);
put(shapeA,0xa4b138); // TransformShape, type 25
put(shapeB,0xa45f80); // BoxShape, type 7
function enter(index) {
  bytes.fill(0xcd,entry-4,data+4);
  w.enter(get(records+52*index));
  put(r[4]+4,input);
  put(r[4]+8,entry);
  put(r[4]+12,data);
}
enter(0);
assert.equal(w.run(32),1);
assert.deepEqual([r[0],r[4],get(entry)],[data,sp+4,0xcdcdcd00]);
for (const mode of [0,1]) {
  bytes[info+12]=mode;
  const selector=dispatcher+(mode?0x590:0x190)+25*32+7;
  bytes[selector]=5;
  // Stop before calling the selected function and inspect the cdecl frame.
  put(dispatcher+0x990+5*20,0x7c8d00);
  put(dispatcher+0x990,0);
  enter(1);
  for (let i=0;i<32 && w.pc()!==0x7c8d00;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x7c8d00);
  assert.deepEqual(Array.from({length:5},(_,i)=>get(r[4]+i*4)),[0x81d309,left,right,info,contact]);
  assert.equal(w.run(32),1);
  assert.deepEqual([r[0],r[4],get(entry),get(entry+4)],[data,sp+4,0xcdcdcd06,0xad1610]);
  assert.deepEqual([get(entry-4),get(entry+8),get(data)],[0xcdcdcdcd,0xcdcdcdcd,0xcdcdcdcd]);
  bytes[selector]=0;
  put(dispatcher+0x990,0x7c8d00);
}
console.log('agent registration, fallback, both shape selectors and cdecl frames passed');
