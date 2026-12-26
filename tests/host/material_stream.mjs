// Exercise the NiStream factories, then drive the actual controller through
// its interpolator and material setter. The four triples must stay isolated.
import assert from 'node:assert/strict';
import {obj,ctrl,src,dest,bytes,get,put,slot,invoke,allocations,v,nif,stream} from './stream_fixture.mjs';

let index=0;
for (const [entry,size,table,rtti] of [
  [0x743a80,64,0xa3f6f8,0xb49428],[0x77ed90,68,0xa42bc0,0xb4ad70],
  [0x77abe0,32,0xa42908,0xb4ac04],[0x78a860,64,0xa43ef8,0xb4b898],
  [0x7e42c0,384,0xa4ce98,0xb4d508],[0x6fc670,384,0x9eb7e4,0xb482b0],
  [0x7e6ae0,384,0xa4d278,0xb4d550],[0x7e7580,768,0xa4d3e8,0xb4d56c]
]) {
  // Keep the embedded critical sections of live scene objects distinct.
  const p=dest+1024+index++*1024;
  allocations.push([p,size]);
  assert.equal(invoke(0,entry),p);
  assert.deepEqual([get(p),slot(p,1),get(p-4),get(p+size),allocations.length],
    [table,rtti,0xcdcdcdcd,0xcdcdcdcd,0]);
}
for (const [table,index] of [[0xa4ce98,12],[0x9eb7e4,8],[0xa4d278,11]]) {
  put(src,table);
  assert.equal(slot(src,19),index);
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
console.log('eight material and light factories, alpha and 256 RGB channel selections passed');

// A Boolean normalizes nonzero input while an integer preserves all 32 bits.
for (const [factory,table,rtti,width] of [[0x7e7300,0xa4d388,0xb4d564,1],[0x7a2300,0xa3ccc8,0xb4bd08,4]]) {
  allocations.push([obj,16]);
  assert.equal(invoke(0,factory),obj);
  assert.deepEqual([get(obj),slot(obj,1),allocations.length],[table,rtti,0]);
  for (const value of [0,1,255,0x80000000,0xffffffff]) {
    invoke(stream,0x811150,0);
    put(src,0);
    put(src+4,value);
    put(stream+12,src);
    put(stream+16,0);
    put(stream+20,4+width);
    put(stream+24,4+width);
    put(obj+12,0xcdcdcdcd);
    slot(obj,7,nif);
    const expected=width===1?Number(Boolean(value&255)):value;
    assert.deepEqual([get(stream+16),get(obj+12)],[4+width,width===1?0xcdcdcd00+expected:expected]);
    bytes.fill(0xbc,dest-4,dest+16);
    put(stream+12,dest);
    put(stream+20,0);
    slot(obj,10,nif);
    assert.deepEqual([get(stream+20),get(dest),width===1?bytes[dest+4]:get(dest+4)],
      [4+width,0,expected]);
    assert.deepEqual([get(dest-4),get(dest+4+width)],[0xbcbcbcbc,0xbcbcbcbc]);
  }
}
console.log('Boolean normalization and full-width integer stream round trips passed');
