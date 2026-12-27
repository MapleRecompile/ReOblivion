import assert from 'node:assert/strict';
import {dest as buffer,put,get,slot,cdecl,w,r,rt,invoke,releases} from './stream_fixture.mjs';

const renderer=buffer+128,surface=buffer+1024;
put(buffer,0xa37610);
cdecl(0x9c7ff0);
cdecl(0x9c8010);
const type=slot(buffer,4);
assert.equal(type,0xae7088);
assert.deepEqual([get(type),get(type+4),get(0xae6fbc),get(0xae6fc0)],
                 [0xa377e8,0xae6fbc,0xa377d4,0]);
put(buffer+12,surface);
put(0xae6f94,1);
put(0xae6f84,surface);
// Null device: this path is valid only for the already-bound surface.
// Stop inside the original target loop before iterating the next target.
put(renderer+0x280,0);
function check(parent,expected) {
  put(type+4,parent);
  w.enter(0x6c9473);
  r[6]=buffer;
  r[3]=1;
  r[5]=renderer;
  const sp=r[4],trace=[];
  for (let i=0;i<40;i++) {
    const pc=w.pc();
    trace.push(pc);
    if (pc===0x6c94ab || pc===0x6c94b3) break;
    assert.equal(rt.step(1).reason,'budget',pc.toString(16));
  }
  assert.equal(trace.at(-1),expected?0x6c94ab:0x6c94b3);
  assert.equal(trace.includes(0x6d2000),expected);
  assert.equal(trace.includes(0x6c9548),expected);
  assert.equal(r[4],sp);
  if (expected) assert.equal(r[0]&255,1);
}
check(0,false);
check(0xae6fbc,true);
assert.equal(slot(buffer,13,0,2)&255,0);
put(buffer+12,0);
assert.equal(slot(buffer,13,0,1)&255,0);
assert.equal(get(0xae6f84),surface);
console.log('DX9 texture RTTI, parent walk and cached color target binding passed');

// Only the first of six face buffers determines the rendered texture's
// dimensions. Give each field a different value to detect swapped slots.
const cube=surface+128,face=cube+1024;
cdecl(0x9cdc80);
put(cube,0xa41f40);
for (let i=0;i<6;i++) {
  put(cube+0x204+4*i,face+32*i);
  put(face+32*i+8,256+i);
  put(face+32*i+12,128+i);
}
assert.equal(slot(cube,1),0xb49e80);
assert.deepEqual([get(0xb49e80),get(0xb49e84)],[0xa41f98,0xb49790]);
assert.deepEqual([slot(cube,19),slot(cube,20)],[256,128]);
w.enter(0x6ddee9);
r[7]=cube;
r[6]=renderer;
for (let i=0;i<10 && w.pc()!==0x6d8770;i++) assert.equal(w.run(1),0);
assert.deepEqual([w.pc(),get(renderer+0x54),get(renderer+0x58),get(renderer+0x5c)],
  [0x6d8770,256,256,1]);
console.log('rendered cube RTTI, face buffer slots and square edge propagation passed');

const camera=cube+2048;
cdecl(0x9dd530);
put(camera,0xa5e2a8);
assert.equal(slot(camera,1),0xb53b80);
for (const [mode,pc] of [0x8be567,0x8be57c,0x8be57c,0x8be570,0x8be57c].entries()) {
  w.enter(0x8be555);
  r[6]=camera;
  put(camera+0x280,mode);
  assert.equal(w.run(1),0);
  if (mode<=3) {
    assert.equal(w.pc(),0x8be560);
    assert.equal(w.run(1),0);
  }
  assert.equal(w.pc(),pc);
}
assert.equal(cdecl(0x6d84e0,0x8876086c),0xa37a60);
assert.equal(cdecl(0x6d84e0,0x88760821),0xa37ae0);
console.log('cube camera type, four switch entries, fallback and D3D error strings passed');

const holder=camera+1024,owned=holder+64;
cdecl(0x9cdd40);
assert.equal(invoke(owned,0x772b90),owned);
assert.equal(slot(owned,1),0xb49ee0);
put(holder,owned);
put(owned+4,2);
invoke(holder,0x6d1500);
assert.equal(get(owned+4),1);
releases.push(owned);
invoke(holder,0x6d1500);
assert.deepEqual(releases,[]);
console.log('Ni2DBuffer last reference deletes exactly once');

for (const [entry,choices,fallback] of [
  [0x8bdd69,[0x8bdd9a,0x8bdd82,0x8bddc9,0x8bddb2,0x8bdde8,0x8bdde1],0x8bddfe],
  [0x8bdf8d,[0x8be07e,0x8bdfdb,0x8be1dc,0x8be139,0x8be294],0x8be2ae]
]) {
  for (const [face,pc] of [...choices,fallback].entries()) {
    w.enter(entry);
    put(r[4]+0x18,face);
    r[6]=face;
    assert.equal(w.run(1),0);
    if (face<choices.length) assert.equal(w.run(1),0);
    assert.equal(w.pc(),pc);
  }
}
console.log('cube face masks, orientations and both unsigned defaults passed');

const modes=[0x740b4f,0x740e32,0x740f27,0x740b4f,0x740f27,0x7410a9,0x740d4d,0x740d4d];
for (const [mode,pc] of modes.entries()) {
  w.enter(0x740b13);
  r[0]=owned;
  r[5]=camera;
  put(camera+0x280,0xf8|mode);
  for (let i=0;i<9;i++) put(0xad0b10+4*i,123+i);
  assert.equal(w.run(1),0);
  assert.equal(r[0],mode);
  for (let i=0;i<9;i++) assert.equal(get(r[4]+0x38+4*i),123+i);
  if (mode<6) assert.equal(w.run(1),0);
  assert.equal(w.pc(),pc);
}
console.log('billboard orientation modes preserve flags through the matrix copy');

for (const [mode,pc] of [0x8a0957,0x8a0988,0x8a09b6,0x8a09fe,0x8a0af8,0x8a0bf4].entries()) {
  w.enter(0x8a0938);
  r[0]=camera;
  r[3]=renderer;
  put(camera+0x60,10);
  put(renderer+0xa4,mode);
  assert.equal(w.run(1),0);
  assert.equal(get(camera+0x60),11);
  assert.equal(get(r[4]+0x18),camera);
  if (mode<5) assert.equal(w.run(1),0);
  assert.equal(w.pc(),pc);
}
console.log('all five shader modes and the out-of-range branch passed');
