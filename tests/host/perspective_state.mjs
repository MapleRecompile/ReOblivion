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

// Default action 14 consumes R, including the released edge. F is a
// different action. Test this through the original binding resolver.
const input=cull+1024;
bytes.fill(0,input,input+0x2000);
invoke(input,0x403630,3);
assert.equal(bytes[input+0x1b7e+14],0x13);
for (const [key,previous,current,expected] of [
  [0x21,0,128,[0,0,0]],[0x13,0,128,[1,1,0]],
  [0x13,128,128,[1,0,0]],[0x13,128,0,[0,0,1]]
]) {
  bytes[input+0x18f4+key]=current;
  bytes[input+0x19f4+key]=previous;
  assert.deepEqual([0,1,2].map(edge=>invoke(input,0x4034d0,14,edge)),expected);
}
// A tap toggles immediately on release. The threshold itself and longer
// holds must not toggle the saved perspective.
v.setFloat32(0xadd000,0.5,true);
for (const seconds of [0.03,0.49,0.5,0.51]) {
  for (const start of [0,1]) {
    bytes[player+0x588]=start;
    v.setFloat32(0xae4c18,seconds,true);
    w.enter(0x65d6c6);
    r[3]=player;
    assert.equal(w.run(1),0);
    assert.equal(w.pc(),seconds<0.5?0x65d6d9:0x65d6f5);
    if (seconds<0.5) {
      assert.equal(w.run(1),0);
      assert.equal(w.pc(),0x65d713);
      assert.equal(bytes[player+0x588],1-start);
    }
  }
}
console.log('default R binding, key edges and short tap threshold passed');
