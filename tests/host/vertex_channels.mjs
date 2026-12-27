import assert from 'node:assert/strict';
import {w,r,get,put,dest} from './stream_fixture.mjs';

const mesh=dest+128,entry=mesh+128,skin=entry+64;
const begin=pc=>{
  w.enter(pc);
  r[4]-=256;
  return r[4];
};
function until(...targets) {
  for (let i=0;i<24 && !targets.includes(w.pc());i++) assert.equal(w.run(1),0,`${w.pc().toString(16)} channel ${get(entry+8)} n=${get(skin+0x24)}`);
  assert.ok(targets.includes(w.pc()),w.pc().toString(16));
  return w.pc();
}

// Dirty bits 0..3 cover positions, the normal basis, colors and UVs.
// The skinned path defers the basis to a separate transform.
for (const channel of [...Array(16).keys(),0xffffffff]) {
  const bit=[1,0,0,2,4,8,8,8,8,8,8,8,8,2,2][channel]??0;
  for (const mask of [0,1,2,4,8,15]) for (const defer of [0,1]) {
    const sp=begin(0x6d4c50);
    r[6]=dest;
    r[7]=0;
    put(dest+8,entry);
    put(entry+4,20);
    put(entry+8,channel);
    put(sp+0x58,mask);
    put(sp+0x5c,defer);
    put(sp+0x64,mesh);
    const slots=[0x28,0x24,0x20,0x1c];
    for (const slot of slots) put(sp+slot,0);
    const delayed=defer && [1,2].includes(bit) && (mask&bit);
    assert.equal(until(0x6d4cd7,0x6d4cf8),bit && (!(mask&bit)||delayed)?0x6d4cf8:0x6d4cd7);
    for (const [i,c] of [0,3,14,13].entries())
      assert.equal(get(sp+slots[i]),delayed && c===channel?mesh+20:0);
    assert.equal(r[4],sp);
  }
}

put(mesh+8,10);
put(mesh+0x1c,mesh+512);
put(mesh+0x20,mesh+1024);
put(mesh+0x24,mesh+1536);
put(mesh+0x28,mesh+2048);
put(mesh+0x2c,8);
put(skin+8,mesh+3072);
put(skin+0x10,mesh+4096);
for (const channel of [...Array(16).keys(),0xfffffffe,0xffffffff]) {
  for (const influences of [0,1,2,3,4,5,65535]) {
    const sp=begin(0x6d4294);
    r[3]=entry;
    put(entry+8,channel);
    put(sp+0x38,mesh);
    put(sp+0x40,skin);
    put(skin+0x24,influences);
    for (const slot of [0x18,0x1c,0x20,0x48]) put(sp+slot,0);
    if (channel>14) {
      assert.equal(until(0x6d42b7,0x6d4495),channel===0xffffffff?0x6d42b7:0x6d4495);
      continue;
    }
    until(0x6d44e3);
    assert.equal(r[4],sp-8);
    const offsets=[512,3072,4096,1024,1536,...Array.from({length:8},(_,i)=>2048+80*i),1264,1144];
    assert.equal(get(sp+0x18),mesh+offsets[channel]);
    const n=influences<=4?influences:0;
    const [width,stride,format]=channel===1?[4*Math.min(n,3),4*n,Math.min(n,3)]:
      channel===2?[n,n,n?24+n:0]:channel===4?[16,16,4]:
      channel>=5 && channel<=12?[8,8,2]:[12,12,3];
    assert.deepEqual([get(sp+0x1c),get(sp+0x20),get(sp+0x48)],[width,stride,format]);
  }
}
console.log('vertex masks, deferred basis, eight UV sets, skin weights and index widths passed');
