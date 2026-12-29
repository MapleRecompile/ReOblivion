// Compare translated register, stack and mask effects with the unmodified seven-path build.
import assert from 'node:assert/strict';
import {fixture,sp} from './scalar_batch.mjs';

async function exercise(build,probe) {
  const {w,cpu,regs,put,rt}=await (await fixture('.',build))(false);
  const rows=[],obj=0x24000;
  function step(pc,n,al=0) {
    w.enter(pc);
    regs[0]=0x12340000|al;
    regs[4]=sp;
    regs[6]=obj;
    regs[7]=obj+256;
    const status=w.run(n);
    rows.push([status,w.last(),[...cpu],[...rt.guest.subarray(sp-36,sp+48)],rt.view.getUint32(obj,true)]);
  }
  for (const al of [0,1,255]) step(0x453bf9,1,al);
  for (const back of [0x453c2c,0x453c1a,0x453c8a]) {
    put(sp,back);
    put(sp+4,obj);
    step(0x452f10,1);
    put(sp+12,back);
    put(sp+16,obj);
    put(sp+20,16);
    step(0x452f29,1,0);
    for (const busy of [0,1]) {
      put(obj,3);
      put(obj+4,busy);
      step(0x452f29,busy?3:4,1);
      assert.equal(rt.view.getUint32(obj,true),busy?3:19);
    }
    // A completed miss can also reach the write block directly.
    step(0x452f6f,1);
  }
  // Exercise the original conditional and direct caller, including the
  // nonzero path that bypasses the table altogether.
  for (const [al,flag,ptr,steps,expected] of [
    [0,0,0,3,0x6e0f60],[1,8,obj,5,0x6e0f60],[1,0,obj,2,0x453c2c],[1,8,0,3,0x453c2c]
  ]) {
    put(obj+24,flag);
    put(obj+4,ptr);
    step(0x453bf9,steps,al);
    assert.equal(regs[8],expected);
  }
  // Return from both real table exits. After RET 8 the actor return PC
  // is 12 bytes above the new ESP, not at the top of the stack.
  put(sp+12,0x452f29);
  put(sp+20,sp+40);
  put(sp+36,0x453c2c);
  put(sp+44,32);
  put(obj+256+8,obj);
  put(obj+4,0);
  put(obj,3);
  step(0x6e0f96,2);
  assert.equal(regs[8],0x452f2d);
  step(0x6e0f9e,5);
  assert.equal(regs[8],0x452f79);
  assert.equal(rt.view.getUint32(obj,true),35);
  if (probe) assert.deepEqual(Array.from({length:12},(_,i)=>w.actor_count(i)),[2,5,2,2,5,3,5,1,2,1,2,0]);
  return rows;
}
const reference=await exercise(process.argv[2],false);
assert.deepEqual(await exercise(process.argv[3],true),reference);
console.log('matched',reference.length,'actor block sequences');
