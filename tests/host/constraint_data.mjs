// Query the original Havok objects, separately from the bhk stream wrappers.
import assert from 'node:assert/strict';
import {get,put,bytes,dest,invoke,slot} from './stream_fixture.mjs';

const info=dest+512;
for (const [ctor,table,type,size,schema,count,runtime,optional] of [
  [0x759b70,0xa40bb4,2,272,68,7,60,false], // limited hinge
  [0x802bb0,0xa4ed4c,8,48,28,1,8,true],   // stiff spring
  [0x802db0,0xa4ed98,7,336,108,9,72,false], // ragdoll
  [0x803560,0xa4eddc,6,288,84,7,60,false], // prismatic
  [0x805690,0xa4ee88,1,208,44,5,40,true], // hinge
]) {
  bytes.fill(0xcd,dest-4,info+20);
  assert.equal(invoke(dest,ctor),dest);
  assert.deepEqual([get(dest-4),get(dest),slot(dest,3)],[0xcdcdcdcd,table,type]);
  slot(dest,8,info);
  assert.deepEqual(Array.from({length:6},(_,i)=>get(info-4+4*i)),
    [0xcdcdcdcd,0,size,schema,count,0xcdcdcdcd]);
  for (const enabled of [1,0]) {
    put(info-4,77);
    put(info+8,88);
    const used=enabled || !optional;
    slot(dest,4,enabled,info);
    assert.deepEqual([get(info-4),get(info),get(info+4),get(info+8)],
      [77,used?runtime:0,used?count:0,88]);
  }
}
console.log('five native constraint types, solver layouts and optional runtime buffers passed');
