// Construct and delete the derived interpolator. The base owns 24-byte
// inputs with a count prefix. The derived array has no prefix.
import assert from 'node:assert/strict';
import {bytes,get,obj,dest,invoke,slot,allocations,releases} from './stream_fixture.mjs';
const inputs=dest,accum=dest+8192;
const invalid=0xff7fffff;
for (const count of [0,1,2,7,255]) {
  bytes.fill(0xab,obj-4,obj+92);
  const blocks=count?[[inputs,4+24*count],[accum,104*count]]:[];
  allocations.push(...blocks);
  assert.equal(invoke(obj,0x6ff3c0,0,0,count),obj);
  assert.equal(allocations.length,0);
  assert.deepEqual([get(obj),slot(obj,1),bytes[obj+13],get(obj+20),get(obj+80),bytes[obj+84]],
    [0xa3ac88,0xb48b1c,count,count?inputs+4:0,count?accum:0,0]);
  if (count) assert.equal(get(inputs),count);
  for (let i=0;i<count;i++) {
    const p=accum+104*i;
    assert.equal(get(inputs+4+24*i+20),invalid);
    for (const offset of [0,4,20,32,36,52,64]) assert.equal(get(p+offset),invalid);
    assert.deepEqual(bytes.subarray(p+68,p+104),bytes.subarray(0xad0b10,0xad0b34));
  }
  releases.push(...(count?[accum,inputs]:[0]));
  assert.equal(slot(obj,0,0),obj);
  assert.equal(releases.length,0);
  for (const [p,size] of blocks)
    assert.deepEqual([get(p-4),get(p+size)],[0xcdcdcdcd,0xcdcdcdcd]);
  assert.deepEqual([get(obj-4),get(obj+88)],[0xabababab,0xabababab]);
}
console.log('accumulated blend defaults, input and transform arrays and reverse release passed');
