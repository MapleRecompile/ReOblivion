// Check slot dispatch and the first allocation at each recovered entry.
import assert from 'node:assert/strict';
import {w,r,bytes,obj,ctrl,src,dest,put,get,allocations,invoke,slot} from './stream_fixture.mjs';

const entries=[
  [0xa460b0,60], // BSParentVelocityModifier
  [0xa43bf8,40], // NiBSplineBasisData
  [0xa43920,44], // NiBSplineCompFloatInterpolator
  [0xa437a0,96], // NiBSplineCompTransformInterpolator
  [0xa44048,52], // NiBlendBoolInterpolator
  [0xa40cb0,52], // NiBlendFloatInterpolator
  [0xa3d8b0,48], // NiBlendTransformInterpolator
  [0xa43d00,24], // NiBoolInterpolator
  [0xa43c48,32], // NiBoolTimelineInterpolator
  [0xa3b1c0,128], // NiControllerManager
  [0xa3b270,32], // NiDefaultAVObjectPalette
  [0xa3e790,896], // NiDirectionalLight
  [0xa3f128,92], // NiFlipController
  [0xa40d68,24], // NiFloatInterpolator
  [0xa3c828,72], // NiMultiTargetTransformController
  [0xa49aa8,32], // NiPSysAgeDeathModifier
  [0xa49970,32], // NiPSysBoundUpdateModifier
  [0xa410c0,96], // NiPSysBoxEmitter
  [0xa498b0,36], // NiPSysColorModifier
  [0xa40fe0,92], // NiPSysCylinderEmitter
  [0xa49800,104], // NiPSysData
  [0xa496f8,52], // NiPSysDragModifier
  [0xa41608,100], // NiPSysEmitterCtlr
  [0xa41978,60], // NiPSysGravityModifier
  [0xa49148,72], // NiPSysEmitterSpeedCtlr
  [0xa49428,72], // NiPSysEmitterInitialRadiusCtlr
  [0xa49370,72], // NiPSysEmitterLifeSpanCtlr
  [0xa49598,72], // NiPSysEmitterDeclinationCtlr
  [0xa48e08,72], // NiPSysGravityStrengthCtlr
  [0xa48d70,40], // NiPSysGrowFadeModifier
  [0xa40e38,132], // NiPSysMeshEmitter
  [0xa489d8,72], // NiPSysModifierActiveCtlr
  [0xa48908,24], // NiPSysPositionModifier
  [0xa41240,56], // NiPSysRotationModifier
  [0xa41db8,52], // NiPSysSpawnModifier
  [0xa41050,88], // NiPSysSphereEmitter
  [0xa486d8,60], // NiPSysUpdateCtlr
  [0xa3e5b8,768], // NiParticleSystem
  [0xa429e0,92], // NiPathInterpolator
  [0xa42518,88], // NiTextureTransformController
  [0xa3ad38,64], // NiTransformController
  [0xa423f8,56], // NiTransformInterpolator
  [0xa42230,64], // NiVisController
];
for (const [table,size] of entries) {
  put(obj,table);
  w.enter(get(table+24));
  r[1]=obj;
  put(r[4]+4,ctrl);
  for (let i=0;i<12 && w.pc()!==0x401ea0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(r[4]+4)],[0x401ea0,size],table.toString(16));
}
console.log(entries.length,'scene clone allocations passed');

// A real texture transform controller points at a float interpolator.
// Repeated requests share the existing copy in a single-bucket map.
const map=ctrl+32,bucket=map+32,node=dest+256,second=node+64,interp=dest+512;
put(ctrl,map);
put(map,0x9eedcc);
put(map+4,1);
put(map+8,bucket);
put(obj,0xa42518);
put(obj+4,1);
put(obj+8,0x31);
put(obj+12,0x40800000);
put(obj+60,src);
put(obj+64,0x40000000);
bytes[obj+72]=1;
put(obj+76,3);
put(obj+80,2);
put(src,0xa40d68);
put(src+4,1);
put(src+12,0x3f200000);
const blocks=[[dest,88],[node,12],[interp,24],[second,12]];
allocations.push(...blocks);
assert.equal(slot(obj,6,ctrl),dest);
assert.equal(allocations.length,0);
assert.deepEqual([get(map+12),get(bucket),get(second),get(node)],[2,second,node,0]);
assert.deepEqual([get(node+4),get(node+8),get(second+4),get(second+8)],[obj,dest,src,interp]);
assert.deepEqual([get(dest),get(dest+4),get(dest+8)&65535,get(dest+12),get(dest+60)],
                 [0xa42518,0,0x31,0x40800000,interp]);
assert.deepEqual([get(dest+64),bytes[dest+72],get(dest+76),get(dest+80)],[0x40000000,1,3,2]);
assert.deepEqual([get(interp),get(interp+4),get(interp+12)],[0xa40d68,1,0x3f200000]);
for (const [from,to] of [[src,interp],[obj,dest]]) assert.equal(invoke(from,0x6f11c0,ctrl),to);
for (const [p,size] of blocks) assert.deepEqual([get(p-4),get(p+size)],[0xcdcdcdcd,0xcdcdcdcd]);
console.log('recursive texture controller copy, interpolator retain and map reuse passed');
