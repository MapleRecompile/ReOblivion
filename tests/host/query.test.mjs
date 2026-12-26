import {test} from 'node:test';
import assert from 'node:assert/strict';
import {resumeQuery} from '../../web/host/cpu.mjs';
test('extended CPUID capabilities are explicitly absent, unknown leaves remain pending',()=>{
  const regs=Uint32Array.of(0x80000000,1,2,3,4);
  let calls=0;
  const w={resume_cpu:(pc,kind)=>{calls++;return pc===0x72a6e9 && kind===7;}};
  assert.equal(resumeQuery(w,regs,null,0x72a6e9,7),true);
  assert.deepEqual([...regs],[0,0,0,0,4]);
  regs[0]=0x80000001;
  assert.equal(resumeQuery(w,regs,null,0x72a6e9,7),false);
  assert.equal(calls,1);
});
