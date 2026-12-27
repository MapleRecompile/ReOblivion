import assert from 'node:assert/strict';
import {dest as accumulator,put,get,slot,cdecl,bytes} from './stream_fixture.mjs';

const camera=accumulator+0x2000,active=accumulator+0x1bb4;
bytes.fill(0,accumulator,camera);
put(accumulator,0xa585e0);
cdecl(0x9dcb10);
const type=slot(accumulator,1);
assert.deepEqual([type,get(type),get(type+4)],[0xb4f538,0xa58644,0xb4930c]);
// No active traversal. The end method must ignore a stale camera.
put(accumulator+8,0xdeadbeef);
slot(accumulator,20);
assert.equal(bytes[active],0);
assert.equal(get(accumulator+8),0xdeadbeef);
slot(accumulator,19,0);
assert.equal(bytes[active],1);
assert.equal(get(accumulator+8),0);
slot(accumulator,20);
assert.equal(bytes[active],1);
bytes[active]=0;
slot(accumulator,19,camera);
slot(accumulator,19,camera+64);
assert.equal(bytes[active],1);
assert.equal(get(accumulator+8),camera);
console.log('shader accumulator type, inactive and null exits, and nested begin passed');
