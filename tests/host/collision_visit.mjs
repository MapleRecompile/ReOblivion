// Original recursive visitor with two collision objects and an empty child slot.
// Set up only the descriptor ancestry normally populated by CRT initializers.
import assert from 'node:assert/strict';
import {w,r,v,bytes,get,put,rt,cdecl,obj as root} from './stream_fixture.mjs';
const child=root+1024,children=root+2048,state=root+2112,collision=root+2176;
put(0xb48dc8+4,0xb48880);
put(0xacf7a4,0x4d30d0);
bytes[0xadb4fc]=0;
for (const [node,object] of [[root,collision],[child,collision+64]]) {
  put(node,0xa3af90);
  put(node+0x190,object);
  put(object,0xa120c4);
  put(object+8,node);
  put(object+16,0);
}
put(root+0x204,children);
v.setUint16(root+0x20a,2,true);
put(children,0);
put(children+4,child);
for (const recurse of [0,1]) for (const disabled of [0,1]) {
  bytes[0xadb514]=disabled;
  put(state+4,recurse);
  put(state+8,0);
  put(state+12,0x13);
  put(state+20,7);
  put(root+0x100,0xbdab0001);
  put(child+0x100,0x12340010);
  w.enter(0x6f69d0);
  const sp=r[4];
  put(sp+4,root);
  put(sp+8,state);
  const result=w.run(2000);
  assert.deepEqual([result,r[4]],[1,sp+4],'cdecl stop '+w.pc().toString(16));
  assert.equal(get(state+20),disabled?7:8+recurse);
  assert.equal(get(state+12),disabled?0x13:0x12);
  assert.equal(get(state+4),disabled?0:recurse);
  assert.equal(get(root+0x100),disabled?0xbdab0011:0xbdab0007);
  assert.equal(get(child+0x100),recurse && !disabled?0x12340006:0x12340010);
}
console.log('collision visitor recursion, null child, early termination and flags passed');

// Slot 4 detaches the collision object and drops exactly one reference.
// Retain another reference to distinguish detaching from destruction.
w.enter(get(0x9eb064)); // Initialize the root's extra-data lock.
r[4]-=8;
put(r[4],0x818730);
put(r[4]+4,root+0x80);
assert.equal(rt.run().reason,'returned');
assert.equal(get(0xacf7b4),0x6f5890);
for (const recurse of [0,1]) {
  for (const [node,object] of [[root,collision],[child,collision+64]]) {
    put(node+0x190,object);
    put(object+4,2);
    put(object+12,0);
  }
  assert.equal(cdecl(0x6f7d40,root,recurse,0)&255,0);
  assert.equal(get(root+0x190),collision);
  assert.equal(cdecl(0x6f7d40,root,recurse,1)&255,1);
  assert.equal(get(root+0x190),0);
  assert.equal(get(child+0x190),recurse?0:collision+64);
  assert.equal(get(collision+4),1);
  assert.equal(get(collision+68),2-recurse);
}
console.log('collision removal respects forced traversal, recursion and shared references');

// The save traversal distinguishes the root, non-root Arrow nodes, and
// two body counters. Use real NiNode, bhkCollisionObject and rigid body
// vtables with a TESObjectREFR receiver for the owner query.
const summary=root+2500,ref=summary+32,body=ref+32,physics=body+64,info=physics+128;
put(ref,0xa02bfc);
put(body,0xa12154);
put(body+8,physics);
put(physics+0x54,info);
put(state+4,1);
put(state+8,15);
put(state+12,summary);
put(summary+8,ref);
put(summary+16,collision);
for (const [node,object] of [[root,collision],[child,collision+64]]) {
  put(node+0x190,object);
  put(object+16,body);
}
put(root+8,0x9f931c);
for (const [name,active,expected] of [[0x9f931c,0,1],[0,0,2],[0,1,2],[0x9f931c,1,1]]) {
  put(child+8,name);
  bytes[info+0x28]=active;
  put(summary,0);
  put(summary+4,0);
  cdecl(0x6f5680,root,state,0x4d0850);
  assert.equal(bytes[summary],2);
  assert.equal(v.getUint16(summary+2,true),active?expected:0);
  assert.equal(v.getUint16(summary+4,true),active?0:expected);
}
console.log('save collision counters preserve the root and skip non-root Arrow nodes');
