// Exercise the actual model selection and visibility writes in the post build.
// Stop before animation and equipment updates, which require the whole scene.
import assert from 'node:assert/strict';
import {bytes,get,put,invoke,w,r,v,dest as player} from './stream_fixture.mjs';

const arms=player+2048,body=arms+1024;
put(0xad51d4,player);
put(player+0x3c,body);
put(player+0x5d0,arms);
for (const first of [1,0,1]) {
  const third=1-first;
  assert.equal(invoke(player,0x64cca0,first),first?arms:body);
  w.enter(0x6557c0);
  r[1]=player;
  put(r[4]+4,first);
  assert.equal(w.run(1),0);
  assert.equal(bytes[player+0x588],third);
  assert.equal(w.pc(),first?0x6557fa:0x6557e0);
  put(body+0x100,0x12345678|third);
  put(arms+0x100,0xabcdef00|first);
  w.enter(0x651b7b);
  r[5]=player;
  r[3]=first;
  const end=first?0x5ff130:0x651c4f;
  for (let n=0;n<24;n++) {
    assert.equal(w.run(1),0);
    if (n>0 && w.pc()===end) break;
  }
  assert.equal(w.pc(),end);
  assert.equal(get(body+0x100),0x12345678+first);
  assert.equal(get(arms+0x100),0xabcdef00+third);
}
// The world graph's camera is passed to the culling process. Exercise
// the same world translation fields that the guest distance test consumes.
const graph=body+1024,camera=graph+1024,cull=camera+1024;
put(0xad52dc,graph);
put(graph+0x280,camera);
put(graph+0x288,cull);
w.enter(0x40661f);
assert.equal(w.run(1),0);
assert.equal(w.pc(),0x43c8e0);
assert.equal(get(cull+12),camera);
w.enter(0x4990b4);
r[0]=get(cull+12);
r[6]=body;
for (const [i,value] of [10,20,30].entries()) {
  v.setFloat32(body+0x170+4*i,value,true);
  v.setFloat32(camera+0x170+4*i,1,true);
}
assert.equal(w.run(1),0);
assert.deepEqual([0x14,0xc,0x10].map(offset=>v.getFloat32(r[4]+offset,true)),[9,19,29]);
console.log('player models, perspective flag, reciprocal culling and world camera translation passed');
