// Release through the original bhk wrapper. Intercept only the heap free.
import assert from 'node:assert/strict';
import {w,r,get,put,bytes,dest,invoke,releases,slot} from './stream_fixture.mjs';

const wrapper=dest, body=wrapper+64, motion=body+512, saved=motion+512;
const shape=saved+64, deactivator=shape+64, heap=deactivator+192;
put(wrapper+8,body);
put(0xb49468,heap);
put(heap,heap+16);
put(heap+16+20,0x401dd0);
for (const shared of [true,false]) for (const [table,secondary] of [
  [0xa4bd28,false],[0xa4bc00,true],[0xa4bb80,true]
]) {
  bytes.fill(0,body,body+256);
  put(body-4,0xabababab);
  put(body+256,0xcdcdcdcd);
  put(body,0xa407a0);
  put(body+4,0x10000);
  invoke(wrapper,0x72ad20,0);
  assert.equal(get(body+4),0x10000,'unmanaged body');
  put(body+4,0x10100);
  put(body+0x50,motion);
  put(motion,table);
  put(motion+0xf0,saved);
  put(body+0x14,shape);
  put(body+0x64,deactivator);
  for (const p of [motion,saved,shape,deactivator]) put(p+4,0x20010);
  invoke(deactivator,0x7b6750);
  put(deactivator+4,shared?0x20070:0x10070);
  assert.deepEqual([get(deactivator),get(deactivator+0x10),get(deactivator+0x50)],
    [0xa4b17c,0x7f7fffff,0xbf800000]);
  for (const offset of [0x40,0x4c,0x70,0x7c,0x88,0x9c,0xa8,0xb4,0xc0])
    put(body+offset,0x80000000);
  invoke(wrapper,0x72ad20,1);
  assert.equal(get(body+4),0x20100);
  invoke(wrapper,0x72ad20,0);
  assert.deepEqual([get(body),get(body+4),get(motion+4)],[0xa407a0,0x10100,0x20010]);
  w.enter(0x72ad20);
  const sp=r[4];
  r[1]=wrapper;
  put(sp+4,0);
  const frees=[[body,256,42,0x7511f2]];
  if (!shared) frees.unshift([deactivator,112,40,0x7d0a63]);
  for (const [ptr,size,category,ret] of frees) {
    for (let n=0;n<256 && w.pc()!==0x401dd0;n++)
      assert.equal(w.run(1),0,'stop '+w.pc().toString(16));
    assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
      [0x401dd0,heap,ret,ptr,size,category]);
    const regs=r.slice();
    w.enter(ret);
    r.set(regs);
    r[4]+=16;
  }
  assert.equal(w.run(16),1);
  assert.deepEqual([r[4],r[0],get(body),get(body+4)],[sp+8,body,0xa01ce4,256]);
  assert.deepEqual([get(deactivator),get(deactivator+4)],shared?[0xa4b17c,0x10070]:[0xa01ce4,112]);
  for (const p of [motion,shape]) assert.equal(get(p+4),0x10010);
  assert.equal(get(saved+4),secondary?0x10010:0x20010);
  assert.deepEqual([get(body-4),get(body+256)],[0xabababab,0xcdcdcdcd]);
}
console.log('rigid body retain, last release, saved motion and ordered deactivator/body frees passed');

// Last release of a wrapped hkConstraintInstance. Observe the two entity
// decrements and the constraint data decrement before its category-41 free.
const joint=heap+128,data=joint+64,left=data+64,right=left+64;
for (const refs of [0,1,2]) for (const alias of [false,true]) {
  bytes.fill(0,joint-4,right+64);
  put(wrapper+8,joint);
  put(joint-4,0x76543210);
  put(joint+40,0x12345678);
  put(joint,0xa4ac08);
  put(joint+4,refs===0?0x10000:refs*65536+40);
  put(joint+12,data);
  put(joint+16,left);
  put(joint+20,alias?left:right);
  for (const p of [data,left,right]) put(p+4,0x30010);
  if (refs!==1) {
    invoke(wrapper,0x72ad20,0);
    assert.deepEqual([get(joint),get(joint+4)],[0xa4ac08,refs===0?0x10000:0x10028]);
    for (const p of [data,left,right]) assert.equal(get(p+4),0x30010);
  } else {
    w.enter(0x72ad20);
    const sp=r[4];
    put(sp+4,0);
    r[1]=wrapper;
    for (let i=0;i<128 && w.pc()!==0x401dd0;i++) assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
      [0x401dd0,heap,0x7b5370,joint,40,41]);
    assert.deepEqual([get(data+4),get(left+4),get(right+4)],
      [0x20010,alias?0x10010:0x20010,alias?0x30010:0x20010]);
    const savedRegs=r.slice();
    w.enter(get(r[4]));
    r.set(savedRegs);
    r[4]+=16;
    assert.equal(w.run(8),1);
    assert.deepEqual([r[4],r[0],get(joint),get(joint+4)],[sp+8,joint,0xa01ce4,40]);
  }
  assert.deepEqual([get(joint-4),get(joint+40)],[0x76543210,0x12345678]);
}
console.log('constraint final release, shared entities and category-41 free passed');

// The entity listener array dispatches slot 3, distinct from the deleting
// destructor above. Enter the real caller and inspect both sides of its ABI.
const entity=right+128,list=entity+256,world=list+64;
for (const attached of [false,true]) {
  bytes.fill(0,joint,world+256);
  put(entity+0x68,list);
  put(entity+0x6c,1);
  put(entity+8,world);
  put(list,joint);
  put(joint,0xa4ac08);
  put(joint+8,attached?data:0);
  assert.equal(get(get(joint)+12),0x7b5410);
  w.enter(0x7bbfd0);
  const sp=r[4];
  r[6]=entity;
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4)],[0x7b5410,joint,0x7bbfdb,entity]);
  assert.equal(w.run(1),0);
  if (attached) {
    assert.equal(w.pc(),0x7b5417);
    assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
      [0x79c3d0,0x7b5427,world,joint,1]);
    // Stand in only for the nested world operation, which owns a full island.
    const saved=r.slice();
    w.enter(get(r[4]));
    r.set(saved);
    r[4]+=4;
    assert.equal(w.run(1),0);
  }
  assert.equal(w.pc(),0x7b542a);
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[4],r[6],get(joint+8)],[0x7bbfdb,sp,entity,attached?data:0]);
}
console.log('constraint listener caller, null owner, world arguments and stack balance passed');

// Scalar deletion with inherited cleanup. Check every reviewed vtable,
// including the common wrapper for NiLines and NiParticles.
const receiver=world+512;
for (const [table,entry,thunk,base] of [
  [0xa3dde8,0x780260,0x76c3a0,0x725190],
  [0xa3e1a8,0x72c3a0,0x7e5d90,0x741680],
  [0xa41e98,0x72c3a0,0x7e5d90,0x741680],
  [0xa48540,0x7a66c0,0x7a66e0,0x799890],
  [0xa4caf8,0x7e2330,0x7e2350,0x731a90]
]) {
  bytes.fill(0,receiver,receiver+256);
  put(receiver,table);
  assert.equal(get(table),entry);
  w.enter(0x72de7e);
  const sp=r[4];
  r[7]=receiver;
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4)],[entry,receiver,0x72de86,1]);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),thunk);
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],r[6],r[4],get(r[4])],[base,receiver,receiver,sp-16,entry+8]);
}
console.log('five inherited cleanup slots reach their checked parent destructors');

for (const dispose of [0,1]) {
  bytes.fill(0,receiver-4,receiver+32);
  put(receiver-4,0xcafeface);
  put(receiver,0xa48540);
  put(receiver+20,0xabcdabcd);
  put(0xb4bb00,8);
  put(0xb497c0,3);
  put(0xb497b4,5);
  // Three parent cleanup calls return through 79AC74, the last through
  // 72ABF2. Their payload pointers are all null on this empty wrapper.
  releases.push(0,0,0,0);
  if (dispose) releases.push(receiver);
  assert.equal(slot(receiver,0,dispose),receiver);
  assert.equal(releases.length,0);
  assert.deepEqual([get(0xb4bb00),get(0xb497c0),get(0xb497b4)],[7,2,4]);
  assert.deepEqual([get(receiver-4),get(receiver+20)],[0xcafeface,0xabcdabcd]);
}
console.log('controller shape cleanup balances all three base counts and honors the delete flag');
