import {test} from 'node:test';
import assert from 'node:assert/strict';
import {criticalSections} from '../../web/host/critical.mjs';
import {scheduler} from '../../web/host/scheduler.mjs';
import {threadHandles} from '../../web/host/threads.mjs';
import {semaphores} from '../../web/host/semaphore.mjs';

// Single shared CPU window, as exported by the Wasm driver. The companion
// thread_context test checks the actual switching code with a pending RDTSC.
function fixture(threadSlots=2) {
  const memory={buffer:new ArrayBuffer(0x50000)};
  const guest=new Uint8Array(memory.buffer),view=new DataView(memory.buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const regs=new Uint32Array(memory.buffer,0,9);
  const teb=id=>0x10000*id, sp=id=>teb(id)+0x7f00;
  for (let id=1;id<=threadSlots;id++) {
    put(teb(id),0xffffffff);
    put(teb(id)+4,teb(id)+0x8000);
    put(teb(id)+8,teb(id)+0x4000);
    put(sp(id),0x20000);
  }
  regs[4]=sp(1);
  const w={memory,regs:()=>0,cpu_bytes:()=>424,pc:()=>regs[8],flags:()=>0x202,
    thread_entry:()=>1,thread_prepare:slot=>teb(slot+1),thread_retire:()=>1,
    thread_switch(slot){regs[4]=sp(slot+1);return 1;}};
  let now=0,reads=0;
  const locals={teb,attach(){},detach(){}},time={microseconds:()=>{reads++;return now;}};
  const sem=semaphores(guest,time),critical=criticalSections(guest);
  const threads=threadHandles(w,guest,{threadSlots,stackReserve:1<<20},locals,time,sem);
  const q=scheduler(w,guest,locals,threads,critical,time);
  const run=id=>{assert.equal(q.before(),undefined);assert.equal(q.current().id,id);};
  const call=(name,...args)=>{
    const result=(name==='ReleaseSemaphore'?sem:threads).call(name,args,q.current().id);
    const symbol='kernel32.dll!'+name;
    return q.after(result.pending?{...result,reason:result.pending,symbol}:{...result,handled:true,symbol});
  };
  const start=()=>call('CreateThread',0,0,0x475d30,0,0,0).eax;
  return {q,run,call,start,sem,critical,regs,reads:()=>reads,advance:ms=>now+=1000*ms};
}

test('parent waits for worker doing asynchronous IO, then sees its signaled exit handle',async()=>{
  const {q,run,call,start,regs}=fixture();
  const h=start();
  run(2);
  const {promise,resolve}=Promise.withResolvers();
  assert.equal(q.after({reason:'io',symbol:'read',site:0x1234,ready:promise}).blocked,'io');
  run(1);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).blocked,'wait');
  const idle=q.before();
  assert.equal(idle.reason,'io');
  resolve(12345);
  assert.equal(await idle.ready,undefined);
  assert.equal(idle.thread,1);
  assert.deepEqual(idle.wake,{thread:2,symbol:'read',site:0x1234,reason:'io'});
  run(2);
  regs[4]+=8;
  regs[0]=42;
  assert.equal(q.after({reason:'returned'}).eax,42);
  run(1);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).eax,0);
  assert.equal(q.stats().exits,1);
  assert.equal(call('CloseHandle',h).eax,1);
  assert.equal(q.stats().handles,0);
});

test('semaphore and critical section wake only after a release, with no blocked retry spin',()=>{
  const {q,run,call,start,sem,critical}=fixture();
  const p=0x38000;
  critical.call('InitializeCriticalSection',[p],1);
  critical.call('EnterCriticalSection',[p],1);
  const s=sem.call('CreateSemaphoreA',[0,0,1,0],1).eax;
  start();
  run(2);
  assert.equal(call('WaitForSingleObject',s,0xffffffff).blocked,'wait');
  run(1);
  sem.call('ReleaseSemaphore',[s,1,0],1);
  call('Sleep',0);
  run(2);
  assert.equal(call('WaitForSingleObject',s,0xffffffff).eax,0);
  const owner=critical.call('EnterCriticalSection',[p],2).waitFor;
  q.after({reason:'wait',owner,address:p});
  run(1);
  call('Sleep',0);
  run(1);
  critical.call('LeaveCriticalSection',[p],1);
  q.after({reason:'budget'});
  run(2);
  assert.equal(critical.call('EnterCriticalSection',[p],2).eax,1);
  call('WaitForSingleObject',s,0xffffffff);
  run(1);
  call('WaitForSingleObject',s,0xffffffff);
  const idle=q.before();
  assert.equal(idle.reason,'deadlock');
  assert.deepEqual(idle.threads.map(t=>t.wait.handle),[s,s]);
});

test('sleep and suspend release the CPU, failed async operations return to their original thread',async()=>{
  const {q,run,call,start,advance}=fixture();
  const h=start();
  run(2);
  call('Sleep',5);
  run(1);
  call('SuspendThread',h);
  advance(6);
  call('Sleep',0);
  run(1);
  call('ResumeThread',h);
  run(2);
  assert.equal(call('Sleep',5).eax,0);
  q.after({reason:'io',ready:Promise.reject(Error('read failed'))});
  run(1);
  await Promise.resolve();
  call('Sleep',0);
  assert.throws(q.before,/read failed/);
  assert.equal(q.current().id,2);
});

test('switches save the outgoing EIP even after an import rewrites the CPU window',()=>{
  const {q,run,start,regs}=fixture();
  regs[8]=0x401234;
  start();
  run(2);
  regs[8]=0x475d30;
  assert.deepEqual(q.stats().tasks.map(t=>t.pc),[0x401234,0x475d30]);
  regs[8]=0x42e310;
  q.after({reason:'budget'});
  run(1);
  regs[8]=0x401235;
  assert.deepEqual(q.stats().tasks.map(t=>t.pc),[0x401235,0x42e310]);
});

for (const prebound of [false,true]) test(
  (prebound?'bound':'generic')+' imports consume the exact quantum and the four yielding symbols end it',()=>{
  const {q,run,start,regs}=fixture();
  function complete(r) {
    if (!prebound) return q.after(r);
    r.thread=q.current().id;
    return q.completed(r,q.yields(r.symbol));
  }
  start();
  run(2);
  for (let i=0;i<32;i++) {
    run(2);
    regs[8]=0x401000+i;
    const event={handled:true,pc:0x20000,symbol:'kernel32.dll!GetLastError',
      esp:regs[4],next:regs[8],eax:0,site:0x968038,thread:2};
    assert.equal(complete(event),event);
  }
  run(1);
  const saved=q.stats().tasks.find(t=>t.id===2);
  assert.deepEqual([saved.pc,saved.site],[0x40101f,0x968038]);
  for (const [id,name] of [[1,'Sleep'],[2,'CreateThread'],[1,'ResumeThread'],[2,'ReleaseSemaphore']]) {
    run(id);
    complete({handled:true,symbol:'other.dll!'+name});
    run(id);
    assert.equal(complete({handled:true,symbol:'kernel32.dll!'+name}).thread,id);
  }
  run(1);
});

test('an indefinite wait needs no clock sample but still reacts to semaphore release',()=>{
  const {q,run,start,call,sem,reads}=fixture();
  const h=sem.call('CreateSemaphoreA',[0,0,1,0],1).eax;
  start();
  run(2);
  call('WaitForSingleObject',h,0xffffffff);
  const prior=reads();
  for (let i=0;i<100;i++) {
    run(1);
    q.after({reason:'budget'});
  }
  sem.call('ReleaseSemaphore',[h,1,0],1);
  run(2);
  assert.equal(reads(),prior);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).eax,0);
});

test('two finite waits use one clock sample per scan and still select the first timeout',async()=>{
  const {q,run,start,call,advance,reads}=fixture();
  start();
  run(2);
  call('Sleep',10);
  run(1);
  call('Sleep',1);
  const prior=reads();
  const idle=q.before();
  assert.equal(idle.reason,'io');
  assert.equal(reads(),prior+1);
  advance(1);
  await idle.ready;
  assert.deepEqual(idle.wake,{thread:1,symbol:'kernel32.dll!Sleep',site:undefined,reason:'wait'});
  run(1);
  assert.equal(reads(),prior+2);
  assert.equal(call('Sleep',1).eax,0);
  advance(9);
  call('Sleep',0);
  run(2);
  assert.equal(call('Sleep',10).eax,0);
});

test('a rejected IO winner is reported without consuming its thread error',async()=>{
  const {q,start,run}=fixture();
  start();
  run(2);
  const a=Promise.withResolvers(),b=Promise.withResolvers();
  q.after({symbol:'a',site:1,reason:'io',ready:a.promise});
  run(1);
  q.after({symbol:'b',site:2,reason:'io',ready:b.promise});
  const idle=q.before();
  a.reject(Error('broken read'));
  b.resolve();
  await idle.ready;
  assert.deepEqual(idle.wake,{thread:2,symbol:'a',reason:'io',site:1});
  assert.throws(q.before,/broken read/);
});

test('semaphore scans observe releases without consuming a signal before retry',()=>{
  const {q,run,start,call,sem,advance}=fixture();
  const h=sem.call('CreateSemaphoreA',[0,0,2,0],1).eax;
  start();
  run(2);
  assert.equal(call('WaitForSingleObject',h,10).blocked,'wait');
  run(1);
  for(let i=0;i<4;i++) {
    q.chargeBatch(32,1,2,3);
    run(1);
  }
  advance(9);
  assert.equal(call('ReleaseSemaphore',h,1,0).eax,1);
  run(2);
  assert.equal(sem.ready(h),true);
  // A timeout on the retry wins, preserving the signal for the next wait.
  advance(1);
  assert.equal(call('WaitForSingleObject',h,10).eax,258);
  assert.equal(call('WaitForSingleObject',h,0).eax,0);
  assert.equal(sem.ready(h),false);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).blocked,'wait');
  run(1);
  assert.equal(call('ReleaseSemaphore',h,2,0).eax,1);
  run(2);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).eax,0);
  const signal=sem.watch(h);
  assert.equal(signal(),true);
  assert.equal(call('CloseHandle',h).eax,1);
  assert.equal(signal(),false);
  assert.equal(sem.watch(h),undefined);
});

test('main renews its exact quantum while workers wait, then rotates through ready peers',()=>{
  const {q,run,start,call,sem,reads}=fixture(3);
  const h=sem.call('CreateSemaphoreA',[0,0,2,0],1).eax;
  start();
  run(2);
  start();
  run(3);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).blocked,'wait');
  run(1);
  assert.equal(call('SetThreadPriority',0xfffffffe,-1).eax,1);
  call('Sleep',0);
  run(2);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).blocked,'wait');
  run(1);
  const prior=reads(),switches=q.stats().switches;
  for (let i=0;i<3;i++) {
    q.chargeBatch(30,i,0x410000,0x17f00);
    run(1);
    assert.equal(q.batchLimit(32),30);
    assert.equal(q.stats().switches,switches);
  }
  q.chargeBatch(29,4,0x410000,0x17f00);
  sem.call('ReleaseSemaphore',[h,2,0],1);
  run(1);
  assert.equal(q.batchLimit(32),1);
  q.chargeBatch(1,5,0x410000,0x17f00);
  run(2);
  assert.equal(reads(),prior);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).eax,0);
  call('Sleep',0);
  run(3);
  assert.equal(call('WaitForSingleObject',h,0xffffffff).eax,0);
  call('Sleep',0);
  run(1);
  assert.equal(q.batchLimit(32),30);
});
