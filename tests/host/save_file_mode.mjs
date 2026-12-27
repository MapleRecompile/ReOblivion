// Stop at the guest stream constructor; never open a host save file.
import assert from 'node:assert/strict';
import {dest,bytes,w,r,put,get} from './stream_fixture.mjs';
const stream=dest,table=dest+512,buffer=dest+768;
const args=n=>Array.from({length:n},(_,i)=>get(r[4]+4+4*i));
put(stream,table);
put(table+24,0x42f170);
function resume(eax,popped) {
  const ret=get(r[4]);
  const saved=r.slice();
  w.enter(ret);
  r.set(saved);
  r[4]+=4+popped;
  r[0]=eax;
}
function until(pc) {
  for (let i=0;i<12 && w.pc()!==pc;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),pc);
}
for (const mode of [0,1,2,3,4,0xffffffff]) {
  w.enter(mode===0?0x45c198:0x45bf5a);
  const sp=r[4]-=0x800;
  r[5]=mode;
  r[3]=mode>=2?stream:0;
  put(sp+0x644,0);
  put(sp+0x64c,mode);
  const path=sp+0x220;
  bytes.set(new TextEncoder().encode('autosave.ess\0'),path);
  if (mode<2) {
    until(0x401ea0);
    assert.deepEqual(args(1),[0x154]);
    resume(buffer,0);
    until(0x42f170);
    assert.equal(r[1],buffer);
    assert.deepEqual(args(4),[path,1-mode,0x20000,0]);
    put(buffer,table);
    resume(buffer,16);
    if (mode===1) {
      until(0x42f170);
      assert.equal(r[1],buffer);
      assert.deepEqual(args(2),[0,0]);
      resume(0,8);
    }
  } else if (mode===2) {
    until(0x42f170);
    assert.equal(r[1],stream);
    assert.equal(get(r[4]),0x45c317);
    assert.deepEqual(args(2),[0,0]);
    resume(0,8);
  } else {
    until(0x45c317);
    assert.equal(r[3],stream);
    assert.equal(r[4],sp);
  }
  until(0x45c319);
  assert.equal(r[0],mode<2?buffer:stream);
  assert.equal(r[4],sp);
}
console.log('save stream modes, 128 KiB buffers, rewind and out-of-range returns passed');
