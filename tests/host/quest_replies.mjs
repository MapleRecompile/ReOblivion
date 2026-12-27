import assert from 'node:assert/strict';
import {bytes,obj,put,get,cdecl} from './stream_fixture.mjs';

// Select a quest with no targets. Use the original getter, player
// setter, and their own calling conventions through the reply entry.
const quest=obj+0x1000,selected=obj+0x5f4;
put(0xad51d4,obj);
for (const [callback,button,payload,expected] of [
  [0x651d90,1,quest,0],[0x651d90,2,0,0],[0x651d90,2,quest,quest],
  [0x651db0,1,0,0],[0x651db0,1,quest,quest]
]) {
  bytes.fill(0,obj,quest+0x100);
  put(0xae29dc,button);
  put(0xae29d8,payload);
  cdecl(callback);
  assert.equal(get(selected),expected);
  assert.equal(get(0xae29dc),button);
  assert.equal(get(0xae29d8),payload);
}
console.log('quest replies preserve the selection conditions, payload and stack');
