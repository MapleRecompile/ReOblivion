import assert from 'node:assert/strict';
import {dest as source,w,r,v,rt,get,put,invoke} from './stream_fixture.mjs';

const surface=source+64,provider=surface+64,desc=provider+160,out=desc+128;
const outputs=[0,4,8,12,16].map(i=>out+i);
function query(kind) {
  outputs.forEach(p=>put(p,0xcccccccc));
  invoke(0,0x86bad0,source,kind,...outputs);
  return outputs.map(get);
}
// Follow every table entry up to its first instruction. The guest function
// saves ESI only after checking the index, including the shared case pairs.
const cases=new Set();
for (let i=0;i<25;i++) {
  w.enter(0x86bad0);
  const sp=r[4];
  put(sp+8,i);
  put(sp+24,out);
  r[6]=0x456789;
  assert.equal(rt.step(1).reason,'budget');
  assert.equal(rt.step(1).reason,'budget');
  assert.equal(w.pc(),get(0x86c028+4*i));
  assert.equal(r[4],sp-4);
  assert.equal(get(sp-4),0x456789);
  cases.add(w.pc());
}
assert.equal(cases.size,23);
for (const i of [25,-1]) assert.deepEqual(query(i),[0xcccccccc,0xcccccccc,0xcccccccc,0,0xcccccccc]);
assert.deepEqual(query(0),[256,256,113,0,38]);
// Bind existing guest getters on synthetic objects. The first returns
// [ECX+8], then the width and height getters each pop one level index.
put(source,provider);
put(source+8,surface);
put(provider+0x7c,0x412982);
put(surface,desc);
put(desc+0x4c,0x66a1ca);
put(desc+0x50,0x54fefe);
for (const [width,height,quality,flag] of [[640,480,1,0],[1920,1080,2,1]]) {
  put(surface+12,width);
  put(surface+16,height);
  put(0xad9178,quality);
  v.setUint8(0xb4f365,flag);
  assert.deepEqual(query(4),[width,height,flag?113:0,0,quality<2?34:162]);
}
console.log('25 target parameter cases, unsigned defaults, fixed and surface sizing passed');
