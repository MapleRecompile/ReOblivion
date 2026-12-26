// Exercise the NiStream factories, then drive the actual controller through
// its interpolator and material setter. The four triples must stay isolated.
import assert from 'node:assert/strict';
import {obj,ctrl,src,dest,bytes,get,put,slot,invoke,allocations,v} from './stream_fixture.mjs';

for (const [entry,size,table,rtti] of [
  [0x743a80,64,0xa3f6f8,0xb49428],[0x77ed90,68,0xa42bc0,0xb4ad70],
  [0x77abe0,32,0xa42908,0xb4ac04],[0x78a860,64,0xa43ef8,0xb4b898],
  [0x7e42c0,384,0xa4ce98,0xb4d508]
]) {
  allocations.push([src,size]);
  assert.equal(invoke(0,entry),src);
  assert.deepEqual([get(src),slot(src,1),get(src-4),get(src+size),allocations.length],
    [table,rtti,0xcdcdcdcd,0xcdcdcdcd,0]);
}
const mat=src,point=obj,alpha=ctrl+128;
put(mat,0xa3ae20);
put(mat+0x138,0x3f400000);
put(alpha,0xa3f6f8);
put(alpha+0x30,mat);
slot(alpha,42,dest);
assert.equal(get(dest),0x3f400000);
put(ctrl,0xa42bc0);
put(ctrl+8,0x20);
put(ctrl+0x30,mat);
put(ctrl+0x3c,point);
put(point,0xa42908);
put(point+8,get(0xa3dde0));
put(point+24,0);
const rgb=p=>[0,4,8].map(i=>v.getFloat32(p+i,true));
const labels=['AMB','DIFF','SPEC','SELF_ILLUM'];
for (let mode=0;mode<256;mode++) {
  const channel=mode&7;
  bytes[ctrl+64]=mode;
  const label=slot(ctrl,35);
  if (channel<4) assert.equal(new TextDecoder().decode(bytes.subarray(label,bytes.indexOf(0,label))),labels[channel]);
  else assert.equal(label,0);
  bytes.fill(0,mat+0x104,mat+0x134);
  put(mat+0x13c,17);
  [-0.25,0.625,1.5].forEach((value,i)=>v.setFloat32(point+12+4*i,value,true));
  slot(ctrl,21,0);
  for (let i=0;i<4;i++) assert.deepEqual(rgb(mat+0x104+12*i),channel===i?[0,0.625,1]:[0,0,0]);
  assert.equal(get(mat+0x13c),channel<4?18:17);
  bytes.fill(0xab,dest-4,dest+16);
  slot(ctrl,42,dest);
  assert.deepEqual(rgb(dest),channel<4?[0,0.625,1]:[0,0,0]);
  assert.deepEqual([get(dest-4),get(dest+12),get(mat+0x138)],[0xabababab,0xabababab,0x3f400000]);
}
console.log('five material factories, alpha and 256 RGB channel selections passed');
