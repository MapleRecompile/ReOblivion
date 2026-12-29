import {test} from 'node:test';
import assert from 'node:assert/strict';
import {threadHandles} from '../../web/host/threads.mjs';
import {semaphores} from '../../web/host/semaphore.mjs';

const entry=0x475d30,out=0x10000,forever=0xffffffff;
function fixture(threadSlots=2) {
  const guest=new Uint8Array(0x20000),view=new DataView(guest.buffer);
  const get=()=>view.getUint32(out,true);
  let now=0;
  const time={microseconds:()=>now},advance=ms=>now+=1000*ms;
  const slots=new Map();
  const locals={teb:id=>slots.get(id),attach:(id,slot)=>slots.set(id,slot),detach:id=>slots.delete(id)};
  const w={thread_entry:pc=>pc===entry,thread_prepare:slot=>slot,thread_retire:()=>1};
  const sync=semaphores(guest,time);
  const h=threadHandles(w,guest,{threadSlots,stackReserve:1<<20},locals,time,sync);
  const call=(name,...args)=>h.call(name,args,1);
  const create=(flags=0)=>call('CreateThread',0,0,entry,0,flags,out);
  return {h,call,create,get,advance,sync,slots};
}

test('suspend counts, exit code and handle lifetime are independent of slot reuse',()=>{
  const {h,create,call,get,slots}=fixture();
  const a=create(4).eax;
  assert.equal(get(),2);
  assert.equal(call('SuspendThread',a).eax,1);
  assert.equal(call('ResumeThread',a).eax,2);
  assert.equal(call('ResumeThread',a).eax,1);
  assert.equal(call('ResumeThread',a).eax,0);
  assert.equal(call('GetExitCodeThread',a,out).eax,1);
  assert.equal(get(),259);
  assert.equal(create().error,8);
  assert.equal(get(),259);
  assert.equal(call('WaitForSingleObject',a,forever).deadline,Infinity);
  assert.ok(call('CloseHandle',a).pending);
  h.retire(h.tasks.get(2),42);
  assert.equal(slots.size,0);
  assert.ok(h.ready(a));
  assert.equal(call('WaitForSingleObject',a,forever).eax,0);
  const b=create().eax;
  assert.equal(get(),3);
  assert.equal(h.tasks.get(3).slot,1);
  assert.equal(call('CloseHandle',b).eax,1);
  assert.ok(h.tasks.has(3));
  assert.equal(call('GetExitCodeThread',a,out).eax,1);
  assert.equal(get(),42);
  assert.equal(call('CloseHandle',a).eax,1);
  assert.equal(call('WaitForSingleObject',a,1).eax,forever);
  assert.equal(call('ResumeThread',a).error,6);
});

test('invalid entry and output leave state unchanged, timeouts use the original deadline',()=>{
  const {h,create,call,advance,get,sync}=fixture();
  assert.ok(call('CreateThread',0,0,entry+1,0,0,out).pending);
  assert.equal(h.call('CreateThread',[0,0,entry,0,0,out],1,{start:out,end:out+28}).error,87);
  assert.equal(h.count(),0);
  assert.equal(get(),0);
  const a=create().eax;
  assert.equal(call('SetThreadPriority',a,-2).eax,1);
  assert.equal(call('SetThreadAffinityMask',a,2).error,87);
  assert.equal(call('WaitForSingleObject',a,0).eax,258);
  assert.equal(call('WaitForSingleObject',a,3).deadline,3000);
  advance(2);
  assert.equal(call('WaitForSingleObject',a,3).deadline,3000);
  advance(1);
  assert.equal(call('WaitForSingleObject',a,3).eax,258);
  assert.equal(call('Sleep',7).deadline,10000);
  advance(7);
  assert.equal(call('Sleep',7).eax,0);
  const s=sync.call('CreateSemaphoreA',[0,0,1,0],2).eax;
  assert.equal(call('WaitForSingleObject',s,forever).pending,'wait');
  assert.equal(h.ready(s),false);
  sync.call('ReleaseSemaphore',[s,1,0],2);
  assert.equal(h.ready(s),true);
  assert.equal(call('WaitForSingleObject',s,forever).eax,0);
  assert.equal(h.ready(s),false);
  assert.equal(call('CloseHandle',s).eax,1);
});

test('polling sleeping and thread waits never probes the semaphore table',()=>{
  const {h,create,call,sync}=fixture();
  const handle=create().eax;
  const semaphore=sync.call('CreateSemaphoreA',[0,0,1,0],2).eax;
  const probes=[],ready=sync.ready;
  sync.ready=value=>{probes.push(value);return ready(value);};
  assert.equal(h.ready(0),false);
  assert.equal(h.ready(0xfffffffe),false);
  assert.equal(h.ready(handle),false);
  h.retire(h.tasks.get(2),0);
  assert.equal(h.ready(handle),true);
  assert.equal(call('CloseHandle',handle).eax,1);
  assert.equal(h.ready(handle),false);
  assert.equal(h.ready(semaphore),false);
  assert.deepEqual(probes,[semaphore]);
});

test('active scan order follows live IDs after middle-slot retirement and reuse',()=>{
  const {h,create,call}=fixture(4);
  const check=ids=>{
    assert.deepEqual(h.active.map(t=>t.id),ids);
    assert.deepEqual([...h.tasks.values()],h.active);
    for(const t of h.active) assert.equal(h.tasks.get(t.id),t);
  };
  check([1]);
  create();
  const middle=create(4).eax;
  create();
  check([1,2,3,4]);
  assert.equal(create().error,8);
  assert.equal(call('ResumeThread',middle).eax,1);
  const task=h.tasks.get(3);
  assert.throws(()=>h.retire({...task},1),/invalid thread exit/);
  check([1,2,3,4]);
  h.retire(task,1);
  check([1,2,4]);
  create();
  check([1,2,4,5]);
  assert.equal(h.active.at(-1).slot,task.slot);
  assert.throws(()=>h.retire(task,1),/invalid thread exit/);
  check([1,2,4,5]);
});
