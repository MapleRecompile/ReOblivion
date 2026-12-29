import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
import {fixture,sp} from '../../tools/perf/scalar_batch.mjs';

const setup=await fixture(process.argv[2],process.argv[3]);
const fixed=0xad7f00, others=Array.from({length:4},(_,i)=>0x24000+32*i);
const enter=p=>['EnterCriticalSection',p],leave=p=>['LeaveCriticalSection',p];
async function scenario(on) {
  const {rt,w,cpu,call,prepare}=await setup(true);
  rt.lockBatch(true);
  assert.equal(rt.pinStats()[2],0);
  for(const p of [fixed,...others]) call('InitializeCriticalSectionAndSpinCount',p,0x31);
  rt.pinLock(on);
  const log=[];
  function run(seq) {
    prepare(seq);
    const progress={};
    const result=rt.pollBatch(seq.length,65536,progress);
    assert.equal(progress.count,seq.length);
    log.push({result,cpu:cpu.slice(),calls:rt.stats().calls,threads:rt.stats().threads,
      last:w.last(),stop:w.stop_reason(),stack:rt.guest.slice(sp,sp+256),
      mirrors:[fixed,...others].map(p=>rt.guest.slice(p,p+24))});
  }
  run([enter(fixed),enter(fixed),...others.map(enter),enter(fixed)]);
  assert.deepEqual(rt.pinStats(),on?[2,1,1]:[1,2,0]);
  const hits=rt.lockCount();
  run([...others.map(leave),leave(fixed)]);
  if(on) assert.equal(rt.lockCount()-hits,5); // all four other locks survived
  rt.pinLock(!on);
  assert.throws(()=>call('DeleteCriticalSection',fixed),/owned/);
  run([leave(fixed),enter(fixed)]);
  rt.pinLock(on);
  run([leave(fixed),leave(fixed)]);
  call('DeleteCriticalSection',fixed);
  call('InitializeCriticalSection',fixed);
  run([enter(fixed),leave(fixed)]);
  assert.equal(rt.view.getUint32(fixed+20,true),0);
  return log;
}
assert.deepEqual(await scenario(true),await scenario(false));

// Exercise the scheduler's readiness query against a dirty dedicated slot.
const {criticalSections}=await import(pathToFileURL(process.argv[2]+'/web/host/critical.mjs'));
const guest=new Uint8Array(0xae0000);
const c=criticalSections(guest),slots=[];
const provider={lockSet(i,p,t,d){slots[i]=[t,d];},lockGet(i,f){return slots[i][f];}};
c.lockProvider(provider);
c.pinLock(true);
c.call('InitializeCriticalSection',[fixed],1);
c.call('EnterCriticalSection',[fixed],1);
assert.deepEqual(slots[4],[1,1]);
slots[4]=[1,2];
assert.equal(c.available(fixed,2),false);
assert.deepEqual(c.call('EnterCriticalSection',[fixed],2),{waitFor:1});
assert.equal(c.call('TryEnterCriticalSection',[fixed],2).eax,0);
c.pinLock(false);
assert.deepEqual(slots[4],[0,0]);
c.call('LeaveCriticalSection',[fixed],1);
assert.equal(c.available(fixed,2),false);
c.pinLock(true);
c.call('LeaveCriticalSection',[fixed],1);
assert.equal(c.available(fixed,2),true);
c.call('EnterCriticalSection',[fixed],2);
assert.deepEqual(slots[4],[2,1]);
c.lockProvider(null);
assert.equal(c.available(fixed,1),false);
c.call('LeaveCriticalSection',[fixed],2);
c.call('DeleteCriticalSection',[fixed],2);
