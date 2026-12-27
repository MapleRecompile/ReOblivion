import assert from 'node:assert/strict';
import {bytes,put,get,slot,dest} from './stream_fixture.mjs';

const controller=dest+16;
for (const [flags,target] of [[0,0],[0,0xffffffff],[8,0]]) {
  bytes.fill(0,controller,controller+96);
  put(controller,0xa41a58);
  put(controller+8,flags);
  put(controller+0x30,target);
  assert.equal(slot(controller,1),0xb49d60);
  const expected=bytes.slice(controller,controller+96);
  new DataView(expected.buffer).setFloat32(0x50,.016,true);
  slot(controller,21,0x4265c28e);
  assert.deepEqual(bytes.slice(controller,controller+96),expected);
}
assert.equal(slot(controller,0,0),controller);
assert.notEqual(get(controller),0xa41a58);
console.log('Force controller type, disabled and unbound updates, and non-freeing destructor passed');
