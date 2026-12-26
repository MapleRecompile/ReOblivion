// Exercise add/remove through the original dispatcher and filter. For accepted
// pairs verify the exact arguments up to the collision agent creation boundary.
import assert from 'node:assert/strict';
import {w,r,obj,put,get,bytes,invoke} from './stream_fixture.mjs';

const listener=obj+256,world=obj+512,info=obj+768,filter=obj+896;
const pair=obj+1024,a=pair+256,b=a+256,types=b+256;
assert.equal(invoke(listener,0x7c8d40,world),listener);
assert.deepEqual([get(listener),get(listener+8)],[0xa4b9d8,world]);
invoke(filter,0x6f5450);
put(world+0x74,info);
put(info,types);
put(pair,a+64);
put(pair+4,b-64);
bytes[a+69]=0xc0; // signed displacement back to a
bytes[b-59]=64;
bytes[types+0x1a24+3*60]=0x5e;
for (let i=0;i<8;i++) for (let j=0;j<8;j++) {
  const index=8*i+j;
  bytes[a+68]=i;
  bytes[b-60]=j;
  put(obj+index*4,listener);
  put(a+0x1a,i);
  put(b+0x1a,j);
  put(info+12,0xabababab);
  bytes[types+0x19d4+index]=3;
  put(a+28,0x4001);
  invoke(obj,0x7c17f0,pair,1,filter+8);
  assert.equal(get(info+12),0xabababab);
  put(a+28,0);
  bytes[types+0x19d4+index]=0;
  invoke(obj,0x7c17f0,pair,1,filter+8);
  assert.equal(get(info+12),0xabababab);
  bytes[types+0x19d4+index]=3;
  w.enter(0x7c17f0);
  r[1]=obj;
  put(r[4]+4,pair);
  put(r[4]+8,1);
  put(r[4]+12,filter+8);
  for (let n=0;n<100 && w.pc()!==0x7cfbf0;n++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x7cfbf0);
  assert.deepEqual([get(r[4]+4),get(r[4]+8),get(r[4]+12)],[a,b,info]);
  assert.equal(get(info+12),0xababab5e);
  invoke(obj,0x7c1860,pair,1); // no prior agent in either object's list
  put(obj+index*4,0);
}
console.log('64 pair routes, signed offsets, filtered additions and empty removals passed');
