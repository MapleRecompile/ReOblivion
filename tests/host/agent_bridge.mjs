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

// Registration routine, first ordered type pair, alternate-mode bit mask,
// then factories for the pair, its reverse and (when present) the equal pair.
const registrations=[
  [0x7e8f70,3,1,3,0x7e8f30,0x7e8570],
  [0x7e9000,3,13,3,0x7e8f30,0x7e8570],
  [0x7e9090,3,17,3,0x7e8f30,0x7e8570],
  [0x7e9d40,1,17,3,0x7e9d00,0x7e9a20],
  [0x7eaa70,6,11,0,0x7e9e70,0x7e9e10],
  [0x7ebe20,6,8,0,0x7eb1f0,0x7eb0a0],
  [0x7ec700,8,8,0,0x7ebef0],
  [0x7ed400,7,4,0,0x7ec7b0,0x7ec780],
  [0x7edf10,6,4,0,0x7ed4e0,0x7ed490],
  [0x7eec70,8,4,0,0x7edfd0,0x7edfa0],
  [0x7ef460,4,4,0,0x7eed30],
  [0x7f0010,7,7,0,0x7ef850],
  [0x7f1a00,1,1,1,0x7f1990],
  [0x7f3860,18,21,3,0x7f3820,0x7f3510],
  [0x7f4790,13,1,3,0x7f4720,0x7f3ef0],
  [0x7f5a80,-1,12,3,0x7f5a40,0x7f5890],
  [0x7f5cc0,26,-1,0,0x7f5c00,0x7f5c00],
  [0x7f6b80,-1,25,3,0x7f6a90,0x7f5e20],
  [0x7f7bc0,-1,2,3,0x7f7b80,0x7f7a70],
  [0x7f7d80,24,1,7,0x7e8f30,0x7e8570,0x7f8180],
  [0x7f81f0,24,-1,4,0x7f8720,0x7f8570,0x7f8180],
  [0x7fb310,3,-1,7,0x7f8720,0x7f8570,0x7f8780],
  [0x7fc540,-1,11,3,0x7fc500,0x7fc350],
  [0x7fd710,-1,22,0,0x7fd6d0,0x7fc780],
];
let submissions=0;
for (const [routine,a,b,mask,...factories] of registrations) {
  bytes.fill(0,dispatcher+0x190,dispatcher+0x990);
  put(dispatcher+0x18c,1);
  w.enter(routine);
  put(r[4]+4,dispatcher);
  assert.equal(w.run(25000),1);
  assert.equal(r[4],sp+4);
  assert.equal(get(dispatcher+0x18c),factories.length+1);
  const maps=[new Uint8Array(1024),new Uint8Array(1024)];
  for (const [i,factory] of factories.entries()) {
    const slot=dispatcher+0x990+(i+1)*20;
    assert.equal(get(slot),factory);
    const alternate=(mask>>i)&1;
    assert.equal(bytes[slot+17],alternate);
    const [first,second]=[[a,b],[b,a],[a,a]][i];
    for (let x=1;x<32;x++) for (let y=1;y<32;y++) {
      if ((first===-1 || first===x) && (second===-1 || second===y)) {
        maps[0][32*x+y]=i+1;
        if (alternate) maps[1][32*x+y]=i+1;
      }
    }
    submissions++;
  }
  for (const [index,expected] of maps.entries()) {
    const start=dispatcher+0x190+1024*index;
    const mismatch=expected.findIndex((value,i)=>bytes[start+i]!==value);
    assert.equal(mismatch,-1,'registration '+routine.toString(16)+' map '+index);
  }
}
assert.equal(submissions,47);
console.log('47 collision registrations, ordered pairs, wildcards and alternate flags passed');

// Transform versus box resolves a second time with a MOPP child. Supply
// the requested Havok memory blocks, leaving both factory bodies intact.
w.enter(0x7c3500);
r[1]=dispatcher;
assert.equal(w.run(50000),1);
for (const routine of [0x7f81f0,0x7f6b80]) {
  w.enter(routine);
  put(r[4]+4,dispatcher);
  assert.equal(w.run(25000),1);
}
const child=data+128,motion=child+128,allocator=motion+256,wrapper=allocator+128,agent=wrapper+64;
put(shapeA+12,child);
put(child,0xa4523c);
put(left+8,motion);
for (const p of [motion,shapeA+32]) for (const i of [0,5,10]) put(p+4*i,0x3f800000);
const previous=get(0xb49468);
put(0xb49468,allocator);
put(allocator,allocator+16);
put(allocator+32,0x401ea0);
bytes[info+12]=0;
enter(1);
for (const [block,size,ret] of [[wrapper,16,0x7f5e3e],[agent,64,0x7f8738]]) {
  bytes.fill(0xcd,block-4,block+size+4);
  for (let n=0;n<128 && w.pc()!==0x401ea0;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8)],[0x401ea0,allocator,ret,size,28]);
  const saved=r.slice();
  w.enter(ret);
  r.set(saved);
  r[4]+=12;
  r[0]=block;
}
assert.equal(w.run(128),1);
put(0xb49468,previous);
assert.deepEqual([r[0],r[4],get(entry),get(entry+4)],[data,sp+4,0xcdcdcd06,wrapper]);
assert.deepEqual([get(wrapper),get(wrapper+4),get(wrapper+8),get(wrapper+12)],
  [0xa4de30,0x10010,contact,agent]);
assert.deepEqual([get(agent),get(agent+4),get(agent+8),get(agent+20)],
  [0xa4df90,0x10040,contact,0x80000000]);
for (let i=32;i<64;i+=4) assert.equal(get(agent+i),0x7f7fffff);
for (const p of [wrapper-4,wrapper+16,agent-4,agent+64]) assert.equal(get(p),0xcdcdcdcd);
console.log('nested transform and MOPP collision agent creation passed');

// Adapter cleanup forwards to the wrapper, which releases the child first.
put(0xb49468,allocator);
put(allocator+36,0x401dd0);
w.enter(get(records+52+4));
put(r[4]+4,entry);
for (const [block,size,ret] of [[agent,64,0x7f8712],[wrapper,16,0x7edf03]]) {
  for (let n=0;n<128 && w.pc()!==0x401dd0;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
    [0x401dd0,allocator,ret,block,size,28]);
  const saved=r.slice();
  w.enter(ret);
  r.set(saved);
  r[4]+=16;
}
assert.equal(w.run(64),1);
assert.equal(r[4],sp+4);
put(0xb49468,previous);
console.log('streamed collision cleanup releases the child before the wrapper passed');
