import assert from 'node:assert/strict';
import {bytes,cdecl,get,obj,v} from './stream_fixture.mjs';

const src=obj,dst=obj+64,matrix=obj+128;
const floats=(at,n)=>new Float32Array(v.buffer,v.byteOffset+at,n);
floats(src,6).set([1,2,3,-2,0,4]);
// Quarter turn around Z, translation (8,10,12), uniform scale 2.
floats(matrix,13).set([0,-1,0,1,0,0,0,0,1,8,10,12,2]);
for (const pc of [0x72a5b0,0x72a840]) {
  cdecl(0x72a520,pc);
  assert.equal(get(0xad0bd8),pc);
  floats(dst,7).fill(-1);
  cdecl(get(0xad0bd8),0,src,dst,matrix);
  assert.deepEqual([...floats(dst,7)],Array(7).fill(-1));
  cdecl(get(0xad0bd8),2,src,dst,matrix);
  assert.deepEqual([...floats(dst,7)],[4,12,18,8,6,20,-1]);
}
cdecl(0x705fc0,0x78b810,0x78bd20);
assert.equal(get(0xb4852c),0x78b810);
assert.equal(get(0xb48530),0x78bd20);
// The subsystem was never started, so its shutdown guard must return.
assert.equal(bytes[0xb4b9d4],0);
cdecl(get(0xb48530));
assert.equal(bytes[0xb4b9d4],0);
console.log('both registered vertex transforms and the inactive shutdown guard passed');
