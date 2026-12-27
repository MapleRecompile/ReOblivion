import assert from 'node:assert/strict';
import {allocations,bytes,dest,invoke,get} from './stream_fixture.mjs';

// Exercise the guest CRT dispatch, including the 163 elements seen on Continue.
for (const count of [0,1,163]) {
  const end=dest+count*12;
  bytes.fill(0xcd,dest-4,end+4);
  invoke(0,0x962f5b,dest,12,count,0x768db0,0x76ac10);
  assert.equal(get(dest-4),0xcdcdcdcd);
  assert.equal(get(end),0xcdcdcdcd);
  assert.ok(bytes.subarray(dest,end).every(x=>x===0));
}
for (const [ctor,dtor,size] of [[0x55f410,0x55f440,16],[0x7b3ed0,0x7b3f00,20]]) {
  bytes.fill(0xcd,dest,dest+size+4);
  invoke(0,0x962f5b,dest,size,1,ctor,dtor);
  assert.equal(get(dest+size),0xcdcdcdcd);
  assert.equal(get(dest+8),0);
  invoke(dest,dtor);
  assert.equal(get(dest),0x9fba10);
}
const heap=dest+1024;
for (const [ctor,size] of [[0x4bc5e0,16],[0x596700,28],[0x797940,8],[0x9475e0,68]]) {
  bytes.fill(0xcd,dest,dest+size+4);
  if (ctor===0x4bc5e0) allocations.push([heap,37*4]);
  if (ctor===0x596700) allocations.push([heap,24],[heap+64,24]);
  invoke(0,0x962f5b,dest,size,1,ctor,0);
  assert.equal(get(dest+size),0xcdcdcdcd);
  assert.equal(allocations.length,0);
  if (ctor===0x4bc5e0) {
    assert.deepEqual([get(dest),get(dest+4),get(dest+8)],[0xa01e9c,37,heap]);
    assert.ok(bytes.subarray(heap,heap+37*4).every(x=>x===0));
  } else if (ctor===0x596700) {
    assert.deepEqual([get(dest+16),get(dest+20)],[heap,heap+64]);
    assert.deepEqual([get(heap+8),get(heap+72)],[dest,dest]);
  } else if (ctor===0x797940) {
    assert.deepEqual([get(dest),get(dest+4)],[0,0]);
  } else {
    assert.deepEqual([get(dest+4),get(dest+8),bytes[dest+60],get(dest+64)],
                     [0xbf800000,0xffffffff,0,0]);
  }
}
console.log('Seven CRT vector constructors, stride bounds and two paired destructors passed');
