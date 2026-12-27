// Follow the original deleting destructor. Capture allocator calls only.
import assert from 'node:assert/strict';
import {w,r,get,put,dest} from './stream_fixture.mjs';

const shape=dest,box=shape+128,heap=box+64;
const previous=get(0xb49468);
put(0xb49468,heap);
put(heap,heap+16);
put(heap+16+20,0x401dd0);
for (const flags of [0,1]) for (const child of [0x10000,0x20020,0x10020]) {
  put(shape,0xa4b138);
  put(shape+4,96);
  put(shape+12,box);
  put(box,0xa45f80);
  put(box+4,child);
  w.enter(get(get(shape)));
  r[1]=shape;
  const sp=r[4];
  put(sp+4,flags);
  const frees=[];
  if (child===0x10020) frees.push([0x842803,box,32]);
  if (flags) frees.push([0x7b61d4,shape,96]);
  for (const [ret,p,size] of frees) {
    for (let n=0;n<64 && w.pc()!==0x401dd0;n++) assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
      [0x401dd0,heap,ret,p,size,0x24]);
    const saved=r.slice();
    w.enter(ret);
    r.set(saved);
    r[4]+=16;
  }
  assert.equal(w.run(64),1);
  assert.deepEqual([r[4],r[0],get(shape),get(shape+12)],[sp+8,shape,0xa01ce4,box]);
  assert.equal(get(box),child===0x10020?0xa01ce4:0xa45f80);
  assert.equal(get(box+4),child===0x10000?child:child-0x10000);
}
put(0xb49468,previous);
console.log('transform release: unmanaged, shared, last child and optional parent free passed');
