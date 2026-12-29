import {signal} from '../../third_party/RecompCore/web/wait.mjs';

const first=0x67000000,limit=0x68000000,invalid=0xffffffff;
const signatures=new Map(Object.entries({
  CreateThread:6,GetExitCodeThread:2,ResumeThread:1,SuspendThread:1,
  SetThreadPriority:2,SetThreadAffinityMask:2,WaitForSingleObject:2,Sleep:1
}));
const fail=(name,error=6)=>({eax:['ResumeThread','SuspendThread','WaitForSingleObject'].includes(name)?invalid:0,error});

// Threads own slots until return. A handle can be closed earlier or can
// keep a signaled exit record alive long after its slot has been reused.
export function threadHandles(w,guest,layout,locals,time,semaphores) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const put=(p,v)=>view.setUint32(p,v,true);
  const main={kind:'thread',id:1,slot:0,suspended:0,priority:0};
  const tasks=new Map([[1,main]]),handles=new Map(),timeouts=new Map();
  // Dense iteration order for scheduler scans. Keep logical task order
  // independent of stack slot reuse, just like the id map.
  const active=[main];
  const slots=new Set([0]);
  let next=first,id=1;
  function output(p,frame) {
    return p>=65536 && p+4<=guest.length && !(frame && p<frame.end && frame.start<p+4);
  }
  function create([attrs,size,start,arg,flags,out],frame) {
    if (attrs || size>layout.stackReserve || (flags&~4))
      return {pending:'unsupported thread creation options'};
    if (!w.thread_entry(start)) return {pending:'untranslated thread entry'};
    if (out && !output(out,frame)) return fail('CreateThread',87);
    let slot=1;
    while (slots.has(slot)) slot++;
    if (slot>=layout.threadSlots || next>=limit) return fail('CreateThread',8);
    const teb=w.thread_prepare(slot,start,arg);
    if (!teb) throw Error('thread context creation failed');
    locals.attach(++id,slot);
    if (locals.teb(id)!==teb) throw Error('thread slot mismatch');
    const handle=next;
    next+=4;
    const task={kind:'thread',id,slot,start,arg,suspended:flags&4?1:0,priority:0};
    slots.add(slot);
    tasks.set(id,task);
    active.push(task);
    handles.set(handle,task);
    if (out) put(out,id);
    return {eax:handle};
  }
  function call(name,args,thread,frame) {
    const [a,b]=args;
    if (name==='CreateThread') return create(args,frame);
    if (name==='Sleep' && !a) return {eax:0};
    const sleep=name==='Sleep';
    const self=a===0xfffffffe;
    if (!sleep && (name==='WaitForSingleObject' || name==='CloseHandle') && !self &&
        (a<first || a>=limit)) return semaphores.call(name,args,thread,frame);
    const task=self?tasks.get(thread):handles.get(a);
    if (!sleep && !task) return fail(name);
    if (name==='CloseHandle') {
      if (self) return fail(name);
      if ([...timeouts.values()].some(t=>t.handle===a)) return {pending:'close during thread wait'};
      handles.delete(a);
      return {eax:1};
    }
    if (name==='GetExitCodeThread') {
      if (!output(b,frame)) return fail(name,87);
      put(b,task.done?task.code:259);
      return {eax:1};
    }
    if (sleep || name==='WaitForSingleObject') {
      const ms=sleep?a:b,handle=sleep?0:a;
      const prior=timeouts.get(thread);
      if (prior && (prior.handle!==handle || prior.ms!==ms)) throw Error('different pending thread wait');
      const now=time.microseconds();
      const wait=prior??{handle,ms,deadline:ms===invalid?Infinity:now+ms*1000};
      if (!sleep && signal(task,thread)===0) {
        timeouts.delete(thread);
        return {eax:0};
      }
      if (now>=wait.deadline) {
        timeouts.delete(thread);
        return {eax:sleep?0:258};
      }
      timeouts.set(thread,wait);
      return {pending:'wait',handle,deadline:wait.deadline};
    }
    if (task.done) return fail(name,5);
    const before=task.suspended;
    if (name==='SuspendThread') {
      if (before>=127) return fail(name,156);
      task.suspended++;
      return {eax:before};
    }
    if (name==='ResumeThread') {
      if (before) task.suspended--;
      return {eax:before};
    }
    if (name==='SetThreadAffinityMask') return b===1?{eax:1}:fail(name,87);
    if (name==='SetThreadPriority') {
      const value=b|0;
      if (![-15,-2,-1,0,1,2,15].includes(value)) return fail(name,87);
      task.priority=value;
      return {eax:1};
    }
    throw Error('unexpected thread service');
  }
  function retire(task,code) {
    if (task===main || task.done || tasks.get(task.id)!==task || !w.thread_retire(task.slot))
      throw Error('invalid thread exit');
    locals.detach(task.id);
    slots.delete(task.slot);
    tasks.delete(task.id);
    active.splice(active.indexOf(task),1);
    timeouts.delete(task.id);
    task.done=true;
    task.code=code>>>0;
    task.callbacks=task.wait=undefined;
  }
  function ready(handle) {
    // Sleep has no signal source. Route other waits just as call() does,
    // so polling a blocked worker only probes its own handle table.
    if (!handle || handle===0xfffffffe) return false;
    if (handle>=first && handle<limit) return !!handles.get(handle)?.done;
    return semaphores.ready(handle);
  }
  function watch(handle) {
    if (handle && handle!==0xfffffffe && (handle<first || handle>=limit))
      return semaphores?.watch?.(handle);
  }
  return {call,words:name=>signatures.get(name),tasks,active,main,retire,ready,watch,count:()=>handles.size};
}
