import assert from 'node:assert/strict';
import {dest as proxy,put,get,slot,bytes} from './stream_fixture.mjs';

const scratch=proxy+256,arena=scratch+128,first=arena+128,second=first+128;
const body=second+128,phantom=body+256,connections=phantom+256;
bytes.fill(0,proxy,connections+128);
put(proxy,0xa41cc8);
put(proxy+8,0xa41cb4);
put(proxy+12,0xa41ca0);
put(0xb4946c,arena);
put(arena+0x20,scratch);
put(arena+0x2c,scratch+128);
// No new contacts. Drop old entity and phantom listeners via their
// distinct subobject pointers while leaving another listener intact.
for (const [object,offset,listener,subobject,index] of [
  [body,0xac,0x8c,8,0],[phantom,0x5c,0x98,12,1]
]) {
  const owners=connections+16*index,observers=owners+32;
  put(proxy+listener,owners);
  put(proxy+listener+4,1);
  put(owners,object);
  put(object+offset,observers);
  put(object+offset+4,2);
  put(observers,proxy+subobject);
  put(observers+4,first);
}
for (let i=0;i<2;i++) {
  slot(proxy,2,first,second);
  assert.deepEqual([get(proxy+0x78),get(proxy+0x90),get(proxy+0x9c)],[0,0,0]);
  assert.equal(get(arena+0x20),scratch);
  // 73FC19 leaves a hole. 7C6AE1 compacts the phantom listener array.
  assert.deepEqual([get(body+0xb0),get(phantom+0x60)],[2,1]);
  assert.deepEqual([get(connections+32),get(connections+36),get(connections+48)],[0,first,first]);
}
console.log('empty collectors detach both proxy listeners and restore the scratch cursor');
