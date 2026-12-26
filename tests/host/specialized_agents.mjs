import assert from 'node:assert/strict';
import {w,r,v,bytes,get,put,dest} from './stream_fixture.mjs';
const dispatcher=dest,records=dispatcher+0x1694;
function call(pc,callee,...args) {
  w.enter(pc);
  const sp=r[4];
  r[1]=dispatcher;
  args.forEach((x,i)=>put(sp+4+i*4,x));
  assert.equal(w.run(50000),1,'stopped at '+w.pc().toString(16));
  assert.equal(r[4],sp+4+callee*4);
  return r[0];
}
call(0x7c3500,0);
// Exercise the three fixed shape pairs and a caller-supplied ordered pair.
for (const fn of [0x7eb030,0x7ef7a0,0x7f0db0,0x7f1910]) call(fn,0,dispatcher,7,8);
assert.equal(get(dispatcher+0xe90),9);
const capsule=[0x7eab50,0x7eabd0,0x7eab90,0x7eab00,0x7eab30,0x463110,0,0,0,0x7eabe0,0x7ead30];
const boxes=[0x7ef520,0x7ef5a0,0x7ef540,0x7ef4b0,0x7ef4f0,0x463110,0,0,0,0,0x7ef5b0];
const common=[0x7f0ee0,0x7f0f60,0x7f0e40,0x7f0e80,0x7f0eb0,0,0,0,0x7f0fa0];
const fixed=[0x7f0060,...common,0x7f00b0],pair=[0x7f0f00,...common,0x7f10a0];
const expected=[capsule,capsule,boxes,fixed,fixed,pair,pair];
const record=i=>records+52*i;
expected.forEach((slots,i)=>{
  const p=record(i+2);
  assert.deepEqual(slots.map((_,j)=>get(p+4*j)),slots);
  assert.equal(get(p+48),[2,1,0,0,0,2,1][i]);
});
assert.equal(call(get(record(4)),0,0,0,0),80);
console.log('seven specialized records, reversed shapes and box pair sizing passed');
const input=(dispatcher+0x2020)&~15,left=input+96,right=left+32,entry=right+32,data=entry+32;
put(input,left);
put(input+4,right);
for (const body of [left,right]) {
  put(body,body+256);
  put(body+256,0xa45f80);
  [0.25,1,2,3,0].forEach((val,i)=>v.setFloat32(body+268+i*4,val,true));
}
for (let mask=0;mask<8;mask++) {
  const xyz=[1,2,4].map(bit=>mask&bit?-10:10);
  [1,0,0,0,0,1,0,0,0,0,1,0,...xyz,1].forEach((val,i)=>v.setFloat32(input+16+i*4,val,true));
  bytes.fill(0xcd,entry-4,data+32);
  assert.equal(call(get(record(7)),0,input,entry,data),data+16);
  assert.equal(get(entry),0xcd00cdcd);
  assert.deepEqual([get(data),get(data+4),get(data+8),get(data+12)],
    [mask|((mask^7)<<16),0xffffffff,0xffff0101,0]);
  assert.deepEqual([get(data-4),get(data+16)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('convex pair creation caches opposite box vertices in all eight octants');
