// Build the actual pose interpolators from the current local transform.
import assert from 'node:assert/strict';
import {dest as base,put,get,v,slot,allocations} from './stream_fixture.mjs';
const ctrl=base,node=base+512,pose=base+1024,targets=base+1280;
const f=(p,x)=>v.setFloat32(p,x,true);
const floats=(p,n)=>Array.from({length:n},(_,i)=>v.getFloat32(p+4*i,true));
for (const [multi,table] of [[false,0xa3ad38],[true,0xa3c828]]) {
  put(ctrl,table);
  put(ctrl+0x30,multi?0:node);
  put(ctrl+0x40,targets);
  put(targets+4,node);
  for (const rotated of [false,true]) {
    const mat=rotated?[-1,0,0,0,-1,0,0,0,1]:[1,0,0,0,1,0,0,0,1];
    [...mat,3,-5,7,1.5].forEach((x,i)=>f(node+0x118+4*i,x));
    allocations.push([pose,56]);
    assert.equal(slot(ctrl,36,+multi),pose);
    assert.equal(get(pose),0xa423f8);
    assert.deepEqual(floats(pose+12,3),[3,-5,7]);
    assert.deepEqual(floats(pose+24,4).map(Math.abs),rotated?[0,0,0,1]:[1,0,0,0]);
    assert.equal(v.getFloat32(pose+40,true),1.5);
    assert.equal(get(pose+44),0);
    assert.deepEqual([get(pose-4),get(pose+56)],[0xcdcdcdcd,0xcdcdcdcd]);
  }
}
console.log('single and multi-target transform poses passed');
