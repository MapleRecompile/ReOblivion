import assert from 'node:assert/strict';
import {fixture,sp,ret} from '../../tools/perf/scalar_batch.mjs';

const setup=await fixture(process.argv[2],process.argv[3]);
const {rt,w,regs,put,call,pc}=await setup(true);
const lock=0xad5b00,object=0x24101,head=0x26000,lookup=0x41cd8e;
rt.lockBatch(true);
for (const addr of [lock,lock+32]) {
  call('InitializeCriticalSectionAndSpinCount',addr,0x31);
  call('EnterCriticalSection',addr);
  call('LeaveCriticalSection',addr);
}
const initial=rt.lockMix();
function enter(site,{addr=lock,obj=object,node=head,key=0x32,at=sp}={}) {
  put(at,pc('EnterCriticalSection'));put(at+4,site);put(at+8,addr);
  if (at+32<w.capacity()) put(at+32,key);
  if (obj>=65536) put(obj+4,node);
  if (node===head) put(node+4,0x32);
  regs.set([123,22,33,obj,at,55,66,77,ret]);
  const progress={};
  rt.pollBatch(1,65536,progress);
  assert.equal(progress.count,1);
  assert.deepEqual([...regs],[1,22,33,obj,at+12,55,66,77,site]);
  assert.equal(rt.view.getUint32(addr+8,true),1);
  call('LeaveCriticalSection',addr);
}
enter(lookup);
enter(lookup,{key:0x31});
enter(lookup,{node:0});
enter(lookup,{obj:65535});
enter(lookup,{node:w.capacity()-4});
enter(lookup,{at:w.capacity()-12});
enter(lookup,{addr:lock+32});
enter(lookup,{at:lock-32}); // post-mirror key is zero
for (const site of [0x41cb73,0x41e5d2,0x41e513,ret]) enter(site);
assert.deepEqual(rt.lockMix().map((n,i)=>n-initial[i]),[12,11,1,1,1,7,1,1,2]);
