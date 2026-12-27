import assert from 'node:assert/strict';
import {bytes,get,put,obj,slot} from './stream_fixture.mjs';

// Dispatch through the actual task slot. Leave +1c null to exercise
// completion without binding a scene node or requiring GPU state.
const sky=obj,task=obj+0x400,texture=obj+0x800,layer=obj+0xc00,node=obj+0x1000;
bytes.fill(0,obj,node+0x200);
put(task,0xa132a0);
const finish=(callback,result)=>{
  put(task+0x20,result);
  put(task+0x24,callback);
  slot(task,2);
};
finish(0,texture);
for (const [callback,owner,child] of [
  [0x536400,0x30,0x10],[0x536430,0x34,0x10],
  [0x536460,0x30,0x14],[0x536490,0x34,0x14],
  [0x5364c0,0x28,4],[0x5364f0,0x28,0xc]
]) {
  bytes.fill(0,sky,sky+0x40);
  bytes.fill(0,layer,layer+0x20);
  put(0xadc8bc,0);
  put(node+0x100,0x11223385);
  finish(callback,texture);
  put(0xadc8bc,sky);
  finish(callback,texture);
  assert.equal(get(node+0x100),0x11223385);
  put(sky+owner,layer);
  put(layer+child,node);
  finish(callback,texture);
  assert.equal(get(node+0x100),0x112233a5);
  finish(callback,0);
  assert.equal(get(node+0x100),0x11223385);
}

for (const [callback,child] of [[0x536340,0x14],[0x5363a0,0x10]]) {
  bytes.fill(0,layer,layer+0x20);
  put(sky+0x2c,layer);
  put(texture+4,2);
  finish(callback,texture);
  assert.equal(get(layer+child),texture);
  assert.equal(get(texture+4),3);
  finish(callback,texture);
  assert.equal(get(texture+4),3);
  finish(callback,0);
  assert.equal(get(layer+child),0);
  assert.equal(get(texture+4),2);
}
console.log('sky texture task dispatch: 8 callbacks, null results, flags and reference counts');
