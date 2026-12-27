import assert from 'node:assert/strict';
import {dest as node,w,r,v,bytes,put,get} from './stream_fixture.mjs';

const camera=node+1024,owner=camera+1024;
const set=(p,x)=>v.setFloat32(p,x,true);
const read=p=>v.getFloat32(p,true);
set(camera+0x274,48);
for (let i=0;i<3;i++) {
  set(node+0x170+i*4,10+i);
  set(camera+0x170+i*4,6);
}
for (const [p,val] of [[0xad9b88,2],[0xab368c,3],[0xad9bbc,4],[0xab3690,3],
                        [0xad9bcc,8],[0xab3688,3]]) set(p,val);
const entries=[0x499128,0x499136,0x499155,0x499155,0x499120,0x499104];
function verify(kind,owned=false) {
  bytes[node+0x290]=kind;
  put(0xad51d4,owned?owner:0);
  put(owner+0x5d8,node);
  w.enter(0x4990b4);
  r[0]=camera;
  r[6]=node;
  const sp=r[4];
  assert.equal(w.run(1),0);
  if (kind>=2 && kind<=7) {
    assert.equal(w.pc(),0x4990fd);
    assert.equal(w.run(1),0);
  }
  assert.equal(w.pc(),entries[kind-2]??0x499155);
  assert.deepEqual([read(sp+20),read(sp+12),read(sp+16)],[4,5,6]);
  for (let i=0;i<8 && ![0x499165,0x499104].includes(w.pc());i++) assert.equal(w.run(1),0);
  if (kind===7 || owned) {
    assert.equal(w.pc(),0x499104);
    return;
  }
  assert.equal(w.pc(),0x499165);
  assert.equal(w.st0(),kind===2?8:kind===3?4:kind===6?0:2);
  assert.equal(r[4],sp);
  assert.equal(get(sp+48),0x42400000);
}
for (let kind=0;kind<256;kind++) verify(kind);
verify(3,true);
console.log('all 256 distance selectors, shared x87 joins and special owner shortcut passed');
