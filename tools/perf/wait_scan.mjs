// A running game task and two workers blocked on real cooperative semaphores.
// Only charge complete batches here; this is a scheduler microbenchmark.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

async function make(root,workers) {
  const load=name=>import(pathToFileURL(resolve(root,'web/host',name+'.mjs')));
  const {scheduler}=await load('scheduler');
  const {threadHandles}=await load('threads');
  const {semaphores}=await load('semaphore');
  const memory={buffer:new ArrayBuffer(0x110000)},guest=new Uint8Array(memory.buffer);
  const regs=new Uint32Array(memory.buffer,0,9);
  const teb=id=>id<<16,sp=id=>teb(id)+0x7000;
  const put=(p,value)=>new DataView(memory.buffer).setUint32(p,value,true);
  for(let i=1;i<=workers+1;i++) {
    put(teb(i)+4,teb(i)+0x8000);
    put(teb(i)+8,teb(i)+0x4000);
    put(sp(i),0x20000);
  }
  regs[4]=sp(1);
  const w={memory,regs:()=>0,cpu_bytes:()=>424,pc:()=>regs[8],thread_entry:()=>1,
    thread_prepare:slot=>teb(slot+1),thread_switch(slot){regs[4]=sp(slot+1);return 1;}};
  const locals={teb,attach(){}},time={microseconds:()=>0};
  const sem=semaphores(guest,time);
  const threads=threadHandles(w,guest,{threadSlots:16,stackReserve:1<<20},locals,time,sem);
  const q=scheduler(w,guest,locals,threads,{},time);
  const signals=[];
  for(let i=0;i<workers;i++) {
    const h=threads.call('CreateThread',[0,0,0x475d30,0,0,0],1);
    assert.ok(h.eax);
    signals.push(sem.call('CreateSemaphoreA',[0,0,1,0],1).eax);
  }
  q.completed({},true,42);
  for(let i=0;i<workers;i++) {
    q.before();
    const id=q.current().id;
    assert.equal(id,i+2);
    const wait=threads.call('WaitForSingleObject',[signals[i],0xffffffff],id);
    q.after({...wait,reason:'wait',symbol:'kernel32.dll!WaitForSingleObject'});
  }
  q.before();
  assert.equal(q.current().id,1);
  function measure(n) {
    const start=process.cpuUsage();
    for(let i=0;i<n;i++) {
      q.chargeBatch(32,i,0x410000,sp(1));
      q.before();
    }
    const {user,system}=process.cpuUsage(start);
    assert.equal(q.current().id,1);
    assert.equal(q.stats().tasks[0].site,n-1);
    return (user+system)*1000/n;
  }
  function wake() {
    sem.call('ReleaseSemaphore',[signals.at(-1),1,0],1);
    q.chargeBatch(32,0,0,sp(1));
    q.before();
    assert.equal(q.current().id,workers+1);
  }
  return {measure,wake};
}

for(const workers of [2,3]) {
  const a=await make(process.argv[2],workers),b=await make(process.argv[3],workers);
  const saved=[];
  for(let i=0;i<21;i++) {
    const [first,second]=i&1?[b,a]:[a,b];
    const diff=first.measure(200000)-second.measure(200000);
    if (i>=5) saved.push(i&1?-diff:diff);
  }
  a.wake(); b.wake();
  saved.sort((a,b)=>a-b);
  console.log(JSON.stringify({workers,faster:saved.filter(x=>x>0).length,ns:(saved[7]+saved[8])/2}));
}
