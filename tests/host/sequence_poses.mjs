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

function scalar(table,index=0,bool=false) {
  put(ctrl,table);
  allocations.push([pose,24]);
  assert.equal(slot(ctrl,36,index),pose);
  assert.equal(get(pose),bool?0xa43d00:0xa40d68);
  assert.equal(get(pose+16),0);
  return bool?v.getUint8(pose+12):v.getFloat32(pose+12,true);
}
put(ctrl+48,node);
for (const hidden of [0,1,2,3]) {
  put(node+256,hidden);
  assert.equal(scalar(0xa42230,0,true),1-(hidden&1));
}
put(ctrl+68,node);
f(node+44,-1.25);
assert.equal(scalar(0xa48e08),-1.25);
put(ctrl+80,9);
assert.equal(scalar(0xa3f128),9);
put(node+12,targets);
const values=[.25,-.5,1,3,4];
values.forEach((x,i)=>f(targets+4*i,x));
for (let i=0;i<5;i++) {
  put(ctrl+80,i);
  assert.equal(scalar(0xa42518),values[i]);
}
put(node+12,0);
assert.equal(scalar(0xa42518),0);
assert.equal(scalar(0xa41608),0);
assert.equal(scalar(0xa41608,1,true),0);
assert.equal(slot(ctrl,36,2),0);
assert.deepEqual(allocations,[]);
console.log('visibility, gravity, flip, UV transforms and emitter pose values passed');

for (const table of [0xa3ad38,0xa42230,0xa42518,0xa3f128,0xa48e08,0xa41608]) {
  put(ctrl,table);
  assert.equal(slot(ctrl,29)&65535,table===0xa41608?2:1);
}
put(ctrl,0xa3c828);
put(ctrl+0x3c,targets);
for (const count of [0,1,2,257,65535]) {
  put(ctrl+0x44,0x77770000+count);
  assert.equal(slot(ctrl,29)&65535,count);
}
for (const i of [0,1,2,257]) assert.equal(slot(ctrl,32,i),targets+i*48);
console.log('controller channel counts and multi-target blend strides passed');
