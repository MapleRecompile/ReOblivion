// The tag belongs to the embedded constraint, not the outer NIF class.
import assert from 'node:assert/strict';
import {allocations,bytes,cdecl,dest,get} from './stream_fixture.mjs';

const tables=[0xa4517c,0xa450c4,0xa127a0,0xa4ad60,0xa4ad78,0,
  0xa44ea4,0xa44d6c,0xa44cb4,0xa44bfc,0xa44ff4,0,0xa44b24,0xa44a14];
for (const tag of [...tables.keys(),14,255,0xffffffff]) {
  const vt=tables[tag];
  bytes.fill(0xee,dest-4,dest+24);
  if (vt) allocations.push([dest,20]);
  const result=cdecl(0x7b5570,tag);
  assert.equal(allocations.length,0);
  if (vt) {
    assert.equal(result,dest);
    assert.deepEqual(Array.from({length:7},(_,i)=>get(dest-4+4*i)),
      [0xcdcdcdcd,vt,0,1,0,0,0xcdcdcdcd]);
  } else {
    assert.equal(result,0);
    assert.ok(bytes.subarray(dest-4,dest+24).every(x=>x===0xee));
  }
}
console.log('twelve constraint factories, two empty tags and out-of-range defaults passed');
