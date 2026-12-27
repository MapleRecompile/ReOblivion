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

// Slots 2 and 3 on the controller's listener receive one contact record.
// The upper bits of the collision filter must not affect the layer check.
const controller=connections+128,listener=controller+0x1f0;
const record=controller+1024,collidable=record+64,count=listener+0x64;
bytes.fill(0,controller,collidable+64);
put(listener,0xa3d0fc);
put(record+0x28,collidable);
put(count+4,0x12345678);
for (const [method,layer,expected] of [
  [2,0x15,0], [2,0x14,1], [2,0xffffffd4,2], [3,0x13,2],
  [3,0x54,1], [3,0x14,0], [3,0x14,0]
]) {
  put(collidable+0x1c,layer);
  slot(listener,method,record);
  assert.equal(get(count),expected);
  assert.equal(get(count+4),0x12345678);
}
// With the flag set the add path adjusts ECX back to the controller.
// The null backing object at controller+8 returns without updating motion.
bytes[listener+0x61]=1;
slot(listener,2,record);
assert.equal(get(count),1);
console.log('character contact listener masks layer bits and guards against underflow');
