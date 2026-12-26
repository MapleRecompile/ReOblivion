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

// The factory takes two collidables with signed relative owner offsets.
// Supply only the allocator return and run the real contact constructor.
const factory=types+0x2400,allocator=factory+32,manager=allocator+128;
put(world+0x7c,types);
assert.equal(invoke(factory,0x7c4df0,world),factory);
assert.deepEqual([get(factory),get(factory+8)],[0xa4b7c4,world]);
const prior=get(0xb49468);
put(0xb49468,allocator);
put(allocator,allocator+16);
put(allocator+32,0x401ea0);
put(a+16,64);
put(b+16,-64);
for (const [i,j,k,priority] of [[1,5,2,42],[5,1,3,61]]) {
  put(a+64+46,i);
  put(b-64+46,j);
  bytes[types+0x19d4+i*8+j]=k;
  put(types+0x1a4c+60*k,priority);
  bytes.fill(0xcd,manager-4,manager+160);
  w.enter(get(get(factory)+8));
  const sp=r[4];
  r[1]=factory;
  put(sp+4,a);
  put(sp+8,b);
  put(sp+12,info);
  for (let n=0;n<16 && w.pc()!==0x401ea0;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]+4),get(r[4]+8)],[0x401ea0,allocator,156,31]);
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=12;
  r[0]=manager;
  for (let n=0;n<128 && w.pc();n++) {
    if (w.run(1)!==0) break;
  }
  assert.deepEqual([r[0],r[4]],[manager,sp+16],'factory return '+w.pc().toString(16));
  assert.deepEqual([get(manager),get(manager+4),get(manager+8)],[0xa4b7f0,0x1009c,world]);
  const constraint=manager+0x74;
  assert.deepEqual([get(constraint+12),get(constraint+16),get(constraint+20),bytes[constraint+24]],
    [manager+16,a+64,b-64,priority]);
  // Use the original release wrapper and deleting destructor. Stop at
  // the allocator boundary and check the exact category, size and owner.
  put(allocator+36,0x401ec0);
  w.enter(get(get(manager)+24));
  const releaseSP=r[4];
  r[1]=manager;
  for (let n=0;n<256 && w.pc()!==0x401ec0;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]+4),get(r[4]+8),get(r[4]+12)],
    [0x401ec0,allocator,manager,156,31]);
  const snapshot=r.slice();
  w.enter(get(r[4]));
  r.set(snapshot);
  r[4]+=16;
  assert.equal(w.run(32),1);
  assert.deepEqual([r[4],get(manager)],[releaseSP+4,0xa01ce4]);
  assert.deepEqual([get(manager-4),get(manager+156)],[0xcdcdcdcd,0xcdcdcdcd]);
}
put(0xb49468,prior);
console.log('contact allocation, signed owners, pair priority and bounds passed');

// A type-2 broadphase handle identifies a phantom. Exercise both directions
// of the listener using the original pair dispatcher and overlap lists.
put(listener,0xa40288);
const left=manager+512,right=left+512;
for (const [owner,collidable] of [[left,a],[right,b]]) {
  put(collidable,1);
  put(collidable+16,owner-collidable);
  put(owner,0xa4bdd8);
  put(owner+0x120,owner+320);
  put(owner+0x128,0x80000002);
}
for (const i of [1,2]) for (const j of [1,2]) {
  const cell=obj+(8*i+j)*4;
  put(cell,listener);
  bytes[a+68]=i;
  bytes[b-60]=j;
  put(a+0x1a,i);
  put(b+0x1a,j);
  for (const blocked of [true,false]) {
    put(a+28,blocked?0x4001:0);
    invoke(obj,0x7c17f0,pair,1,filter+8);
    for (const [owner,other,type] of [[left,b,i],[right,a,j]]) {
      const added=!blocked && type===2;
      assert.equal(get(owner+0x124),Number(added));
      if (added) assert.equal(get(owner+320),other);
    }
    invoke(obj,0x7c1860,pair,1);
    assert.deepEqual([get(left+0x124),get(right+0x124)],[0,0]);
  }
  put(cell,0);
}
console.log('filtered and accepted phantom pairs, symmetric overlap addition and removal passed');

// Each 48-byte input record scatters two raw XMM vectors to a 32-byte
// contact slot. MOVNTPS lies between CMP and JB in this exact block.
const owner=manager+2048,map=owner+128,records=map+256,output=records+256;
put(owner+0x1c,map);
put(owner+0x30,output);
bytes.fill(0xcd,output-16,output+112);
const targets=[2,0,1];
for (const [i,index] of targets.entries()) {
  const item=records+i*48;
  bytes[map+11+i]=index;
  put(item+32,11+i);
  [0x7fc00001,0xff800000,0x80000000,0xffffffff,1,2,3,4].forEach((v,k)=>put(item+4*k,v+i));
}
w.enter(0x7c4db5);
r[6]=owner;
r[1]=records;
r[2]=records+3*48;
for (const [i,index] of targets.entries()) {
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),i<2?0x7c4db5:0x7c4ddd);
  const slot=output+index*32;
  assert.deepEqual(bytes.slice(slot,slot+32),bytes.slice(records+i*48,records+i*48+32));
}
assert.equal(get(output-4),0xcdcdcdcd);
assert.equal(get(output+96),0xcdcdcdcd);
console.log('contact scatter preserves all lane bits and conditional loop flags');
