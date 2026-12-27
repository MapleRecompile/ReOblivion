import assert from 'node:assert/strict';
import {bytes,obj,put,get,cdecl} from './stream_fixture.mjs';

// Null parent path after Continue. The callback takes two cdecl arguments
// and must return without creating a reference or following a parent link.
put(0xad51d4,0);
put(obj+8,0);
put(0xb48788,0x4d9660);
for (const flag of [0,1]) {
  cdecl(get(0xb48788),obj,flag);
  assert.equal(get(obj+8),0);
}
// An already populated pointer takes the immediate rejection path and
// must restore the process allocation guard, even when it was already set.
put(0xaaeaa4,0x4056f0);
for (const old of [0,1]) {
  bytes[0xad8fa0]=old;
  assert.equal(cdecl(get(0xaaeaa4),obj,4096,0),0);
  assert.equal(bytes[0xad8fa0],old);
}
console.log('global callback cdecl cleanup, null parent and allocation guard passed');
