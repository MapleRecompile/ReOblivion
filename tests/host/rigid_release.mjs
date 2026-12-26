// Release through the original bhk wrapper. Intercept only the heap free.
import assert from 'node:assert/strict';
import {w,r,get,put,bytes,dest,invoke} from './stream_fixture.mjs';

const wrapper=dest, body=wrapper+64, motion=body+512, saved=motion+512;
const shape=saved+64, deactivator=shape+64, heap=deactivator+192;
put(wrapper+8,body);
put(0xb49468,heap);
put(heap,heap+16);
put(heap+16+20,0x401dd0);
for (const shared of [true,false]) for (const [table,secondary] of [
  [0xa4bd28,false],[0xa4bc00,true],[0xa4bb80,true]
]) {
  bytes.fill(0,body,body+256);
  put(body-4,0xabababab);
  put(body+256,0xcdcdcdcd);
  put(body,0xa407a0);
  put(body+4,0x10000);
  invoke(wrapper,0x72ad20,0);
  assert.equal(get(body+4),0x10000,'unmanaged body');
  put(body+4,0x10100);
  put(body+0x50,motion);
  put(motion,table);
  put(motion+0xf0,saved);
  put(body+0x14,shape);
  put(body+0x64,deactivator);
  for (const p of [motion,saved,shape,deactivator]) put(p+4,0x20010);
  invoke(deactivator,0x7b6750);
  put(deactivator+4,shared?0x20070:0x10070);
  assert.deepEqual([get(deactivator),get(deactivator+0x10),get(deactivator+0x50)],
    [0xa4b17c,0x7f7fffff,0xbf800000]);
  for (const offset of [0x40,0x4c,0x70,0x7c,0x88,0x9c,0xa8,0xb4,0xc0])
    put(body+offset,0x80000000);
  invoke(wrapper,0x72ad20,1);
  assert.equal(get(body+4),0x20100);
  invoke(wrapper,0x72ad20,0);
  assert.deepEqual([get(body),get(body+4),get(motion+4)],[0xa407a0,0x10100,0x20010]);
  w.enter(0x72ad20);
  const sp=r[4];
  r[1]=wrapper;
  put(sp+4,0);
  const frees=[[body,256,42,0x7511f2]];
  if (!shared) frees.unshift([deactivator,112,40,0x7d0a63]);
  for (const [ptr,size,category,ret] of frees) {
    for (let n=0;n<256 && w.pc()!==0x401dd0;n++)
      assert.equal(w.run(1),0,'stop '+w.pc().toString(16));
    assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+12)],
      [0x401dd0,heap,ret,ptr,size,category]);
    const regs=r.slice();
    w.enter(ret);
    r.set(regs);
    r[4]+=16;
  }
  assert.equal(w.run(16),1);
  assert.deepEqual([r[4],r[0],get(body),get(body+4)],[sp+8,body,0xa01ce4,256]);
  assert.deepEqual([get(deactivator),get(deactivator+4)],shared?[0xa4b17c,0x10070]:[0xa01ce4,112]);
  for (const p of [motion,shape]) assert.equal(get(p+4),0x10010);
  assert.equal(get(saved+4),secondary?0x10010:0x20010);
  assert.deepEqual([get(body-4),get(body+256)],[0xabababab,0xcdcdcdcd]);
}
console.log('rigid body retain, last release, saved motion and ordered deactivator/body frees passed');
