import assert from 'node:assert/strict';
import {fixture,sp,ret} from '../../tools/perf/scalar_batch.mjs';

const setup=await fixture(process.argv[2],process.argv[3]);
const {rt,regs,put,call,pc}=await setup(true);
const addr=0x30000,extra=0xad5b00;
rt.lockBatch(true);
for (const lock of [addr,extra]) call('InitializeCriticalSectionAndSpinCount',lock,0);
const start=rt.jsLocks();
function enter(target, at=sp, lock=addr) {
  put(at,pc('EnterCriticalSection'));put(at+4,target);put(at+8,lock);put(at+12,0x66c4c2);
  regs.set([0,0,0,0,at,0,0,0,ret]);
  const progress={};
  rt.pollBatch(1,65536,progress);
  assert.equal(progress.count,1);
  assert.equal(regs[8],target);
  assert.equal(rt.view.getUint32(lock+8,true),1);
  call('LeaveCriticalSection',lock);
}
for (let i=0;i<10;i++) enter(0x497b2a,addr-12);
assert.deepEqual(rt.takeSites(),[0,0,0,[[0x66c4c2,9,1]]]);
enter(0x41e513,sp,extra);
enter(0x401d11);
assert.deepEqual(rt.takeSites(),[0,1,0,[]]);
assert.deepEqual(rt.jsLocks().map((n,i)=>n-start[i]),[2,12,1,2,0]);
for (let i=0;i<33;i++) enter(0x420000+i);
assert.deepEqual(rt.takeSites(),[1,32,0,[]]);
assert.deepEqual(rt.takeSites(),[0,0,0,[]]);
for (let i=0;i<11;i++) for(let j=0;j<8+i;j++) enter(0x440000+i);
const [missed,small,smallJS,rows]=rt.takeSites();
assert.deepEqual([missed,small,smallJS,rows.length],[0,8,0,10]);
assert.deepEqual(rows[0],[0x44000a,18,0]);
