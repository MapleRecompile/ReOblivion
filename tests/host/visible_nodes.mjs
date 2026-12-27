import assert from 'node:assert/strict';
import {dest as node,put,get,bytes,slot,cdecl,invoke,w,r,rt} from './stream_fixture.mjs';

const cull=node+1024,children=cull+256,list=children+32,items=list+32;
const shape=items+64,strips=shape+768,hidden=strips+768,clipped=hidden+768;
const alpha=clipped+768,camera=alpha+128;
bytes.fill(0,node,camera+512);
for (const init of [0x9ca5f0,0x9dcc00,0x9cbe20]) cdecl(init);
put(node,0xa3af90);
put(node+0x114,0x40000000);
put(node+0x204,children);
put(node+0x20a,5);
put(cull,0xa3b66c);
put(cull+8,list);
put(list,items);
put(list+8,8);
// A null child, one hidden by its flags, one outside the active plane,
// and two visible triangles. Check sibling order and mask restoration.
for (const [i,ptr] of [shape,0,hidden,clipped,strips].entries()) {
  put(children+4*i,ptr);
  if (!ptr) continue;
  put(ptr,ptr===strips?0xa3e830:0xa3e100);
  put(ptr+0x114,0x3f800000);
}
bytes[hidden+0x100]=1;
put(clipped+0x108,0xc0000000);
put(cull+0x2c,0x3f800000);
put(cull+0x8c,1);
slot(node,31,cull);
assert.deepEqual([get(list+4),get(items),get(items+4),get(cull+0x8c)],[2,shape,strips,1]);
put(cull+0x8c,0);
slot(node,31,cull);
assert.deepEqual([get(list+4),get(items+8),get(items+12),get(items+16)],[5,shape,clipped,strips]);
put(node+0x114,0);
slot(node,31,cull);
assert.equal(get(list+4),5);

invoke(alpha,0x738740);
assert.equal(slot(alpha,1),0xb4930c);
slot(alpha,19,camera);
assert.equal(get(alpha+8),camera);
put(0xae8000,0);
slot(alpha,20);

// Enter the actual shadow method through the culling dispatcher. Stop
// before its global rendering setup, after publishing the scene state.
put(node,0xa58cc0);
assert.equal(get(slot(node,1)+4),0xb48418);
bytes[node+0x2d0]=1;
bytes[node+0x2c0]=37;
put(cull+12,camera);
put(0xb4f428,0);
put(camera+4,3);
w.enter(0x7088c0);
r[1]=cull;
put(r[4]+4,node);
let entered=false;
for (let i=0;i<60 && w.pc()!==0x86685d;i++) {
  if (w.pc()===0x866700) entered=true;
  const event=rt.step(1);
  assert.ok(event.handled || event.reason==='budget',event.reason);
}
assert.ok(entered);
assert.deepEqual([w.pc(),get(0xb4f428),get(camera+4),bytes[0xb4f224]],[0x86685d,camera,4,37]);
console.log('scene children, culling, triangle collection and shadow camera handoff passed');
