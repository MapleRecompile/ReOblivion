import assert from 'node:assert/strict';
import {w,r,get,put,bytes,obj,slot,allocations,releases} from './stream_fixture.mjs';

// Empty receivers exercise the original destructor chain, including the
// caller-controlled scalar delete flag. Intercept only the CRT allocator.
const destructors=[
  0x9fbe1c,0x9fc19c,0x9fc17c,0xa019a8,0xa01a3c,0xa05998,0xa059a8,
  0xa25bdc,0xa2650c,0xa2651c,0xa26530,0xa266c4,0xa284ac,0xa284b4,
  0xa299e8,0xa29c4c,0xa29c5c,0xa29cac,0xa29cbc,0xa29ce0,
  0xa354c8,0xa354d8,0xa354e8,0xa354f8,0xa26674,0xa2993c,0xa29bcc
];
const methods=new Set();
function prepare(table,index) {
  bytes.fill(0,obj,obj+512);
  put(obj,table);
  methods.add(get(table+4*index));
}
for (const table of destructors) {
  const index=table===0x9fc17c?2:0;
  for (const flag of [0,1]) {
    prepare(table,index);
    if ([0xa019a8,0xa01a3c,0xa284ac,0xa284b4,0xa354f8].includes(table)) releases.push(0);
    if (flag) releases.push(obj);
    assert.equal(slot(obj,index,flag),obj,table.toString(16));
    assert.deepEqual(releases,[],table.toString(16));
  }
}
const item=obj+1024;
prepare(0x9fc17c,5);
put(obj+4,123);
put(obj+8,456);
allocations.push([item,12]);
assert.equal(slot(obj,5,0),item);
assert.deepEqual([get(item),get(item+4),get(item+8)],[0x9fc17c,123,456]);
assert.equal(slot(obj,5,item),item);
prepare(0x9fc17c,6);
slot(obj,6,0,0,0,0,0);
for (const table of [0xa2651c,0xa26530]) {
  prepare(table,1);
  allocations.push([item,16]);
  assert.equal(slot(obj,1),item);
}
assert.deepEqual(allocations,[]);
for (const table of [0xa354d8,0xa354e8]) {
  // Stop at the shared pool release, before accessing a global allocator.
  prepare(table,2);
  put(item+8,0);
  w.enter(get(table+8));
  r[1]=obj;
  put(r[4]+4,item);
  for (let n=0;n<10 && w.pc()!==0x444d40;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(r[4]+4)],[0x444d40,obj+12,item]);
}
assert.equal(methods.size,27);
console.log('27 RTTI methods, destructor flags, grass object clone and list operations passed');

for (const [table,offsets] of [
  [0xa38984,[8,24]],[0xa5a3b8,[12,16]],[0xa5b978,[8]],[0xa5f44c,[12,36,48]]
]) {
  for (const owned of [0,1]) for (const flag of [0,1]) {
    bytes.fill(0,obj,obj+128);
    put(obj,table);
    if (table===0xa5a3b8) bytes[obj+8]=owned;
    if (table===0xa5f44c) bytes[obj+52]=owned;
    for (const off of offsets) {
      const ptr=item+off*4;
      put(obj+off,ptr);
      if (owned || (table!==0xa5a3b8 && off!==48)) releases.push(ptr);
    }
    if (flag) releases.push(obj);
    assert.equal(slot(obj,0,flag),obj);
    assert.equal(get(obj),0x9fba10);
    if (table===0xa5a3b8) assert.deepEqual([get(obj+12),get(obj+16)],[0,0]);
    assert.deepEqual(releases,[]);
  }
}
console.log('four single-slot destructors, member ownership and conditional self release passed');

for (const flag of [0,1]) for (const refs of [0,2]) {
  const member=obj+512;
  bytes.fill(0,obj,member+8);
  put(obj,0xa58de8);
  if (refs) {
    put(obj+0xf8,member);
    put(member+4,refs);
  }
  if (flag) releases.push(obj);
  assert.equal(slot(obj,0,flag),obj);
  assert.equal(get(obj),0x9fba10);
  assert.equal(get(member+4),refs?refs-1:0);
  assert.deepEqual(releases,[]);
}
console.log('Exception-registered cleanup, shared member and conditional release passed');
