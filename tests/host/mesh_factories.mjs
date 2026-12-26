// The last nine previously missing class names in the 1.0.228 mesh archive.
// Keep live objects apart, including all embedded critical sections.
import assert from 'node:assert/strict';
import {bytes,w,r,get,put,allocations,slot,invoke,dest} from './stream_fixture.mjs';

const types=[
  [0x7ade80,28,0xa49910,0xb4c9f4], // NiPSysColliderManager
  [0x7a9d60,256,0xa48970,0xb4c094], // NiPSysPlanarCollider
  [0x7b0d90,132,0xa49e18,0xb4cd14], // NiMeshPSysData
  [0x763160,40,0xa411e0,0xb49b00], // NiPSysMeshUpdateModifier
  [0x7a8980,64,0xa48828,0xb4bf60], // NiPSysResetOnLoopCtlr
  [0x7a0190,104,0xa46008,0xb4bbb4], // BSPSysArrayEmitter
  [0x7aea00,56,0xa499d8,0xb4cabc], // NiPSysBombModifier
  [0x708060,640,0xa3b528,0xb48538], // NiCamera
  [0x764130,896,0xa413d8,0xb49bd0], // NiMeshParticleSystem
];
const at=i=>dest+i*2048;
for (const [i,[factory,size,table,rtti]] of types.entries()) {
  const p=at(i);
  allocations.push([p,size]);
  if (i===8) allocations.push([at(9),148]);
  assert.equal(invoke(0,factory),p);
  assert.deepEqual([get(p),slot(p,1),allocations.length,get(p-4),get(p+size)],
    [table,rtti,0,0xcdcdcdcd,0xcdcdcdcd]);
  w.enter(get(table+24));
  r[1]=p;
  put(r[4]+4,at(10));
  for (let n=0;n<24 && w.pc()!==0x401ea0;n++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(r[4]+4)],[0x401ea0,size]);
}
assert.deepEqual([get(at(8)+768),bytes[at(8)+772]],[0,1]);
const unit=0x3f800000,half=0x3f000000;
assert.deepEqual(Array.from({length:10},(_,i)=>get(at(1)+0x2c+i*4)),
  [0,unit,unit,unit,0,0,0,unit,0,half]);
assert.equal(get(at(1)+0x54),half);
assert.deepEqual([get(at(8)+0x298),get(at(8)+0x29c)],[37,at(9)]);
assert.ok(bytes.slice(at(9),at(9)+148).every(x=>x===0));
assert.deepEqual([get(at(9)-4),get(at(9)+148)],[0xcdcdcdcd,0xcdcdcdcd]);
console.log('nine mesh and camera factories, class identities and clone sizes passed');
