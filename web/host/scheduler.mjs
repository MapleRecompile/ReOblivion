import {callbackStack} from './callbacks.mjs';

// One CPU and one JS event loop. Switch only between host turns. A blocked
// call retains EIP and the entire stack frame until its own thread retries it.
const yieldAfter=new Set(['kernel32.dll!Sleep','kernel32.dll!CreateThread',
  'kernel32.dll!ResumeThread','kernel32.dll!ReleaseSemaphore']);
export function scheduler(w,guest,locals,threads,critical,time) {
  const {main,tasks,active}=threads;
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const get=p=>view.getUint32(p,true);
  let current=main,turns=0,switches=0,exits=0;
  main.callbacks=callbackStack(w,guest,locals.teb(1));
  function select(task) {
    if (current!==task) {
      if (!w.thread_switch(task.slot)) throw Error('invalid guest switch');
      current=task;
      switches++;
      if (!task.callbacks) {
        task.callbacks=callbackStack(w,guest,locals.teb(task.id),task.id);
        task.end=regs[4]+8;
      }
    }
    turns=0;
  }
  function wakeSource({thread,symbol,site,reason}) {
    return {thread,symbol,site,reason};
  }
  function idle(now) {
    let deadline=Infinity,alarm;
    const pending=[];
    for (const t of tasks.values()) {
      if (t.suspended) continue;
      if (t.wait?.ready) pending.push(t.wait.ready);
      if (t.wait?.deadline<deadline) { deadline=t.wait.deadline; alarm=t.wait; }
    }
    if (!pending.length && deadline===Infinity)
      return {reason:'deadlock',thread:current.id,pc:w.pc()>>>0,threads:stats().tasks};
    let timer;
    if (deadline<Infinity) pending.push(new Promise(resolve=>{
      timer=setTimeout(resolve,Math.min(2147483647,Math.ceil((deadline-now)/1000)),wakeSource(alarm));
    }));
    // The last running thread need not be the one whose completion won.
    // Snapshot just the winning import before the next turn consumes its wait.
    const event={reason:'io',thread:current.id,pc:w.pc()>>>0};
    event.ready=Promise.race(pending).then(wake=>{
      clearTimeout(timer);
      event.wake=wake;
    },error=>{clearTimeout(timer);throw error;});
    return event;
  }
  // Valid only after before() selected a runnable thread. No scalar
  // provider can change the task list, priority or suspension status.
  function batchLimit(limit) {
    const available=tasks.size===1?32:Math.max(4,32+2*current.priority)-turns;
    return Math.min(limit,available);
  }
  function chargeBatch(count,lastSite,pc,esp) {
    if (tasks.size===1) return;
    current.pc=pc;
    current.site=lastSite;
    current.esp=esp;
    turns+=count;
  }
  function before() {
    const running=!current.wait && !current.suspended;
    if (running && (tasks.size===1 || turns<Math.max(4,32+2*current.priority))) return;
    // Main always owns active[0] and the lowest id. When it can continue,
    // scan just its peers and renew its quantum if none can take over.
    const keepMain=running && current===main;
    let now,next;
    for (let i=keepMain?1:0;i<active.length;i++) {
      const t=active[i];
      if (t.suspended) continue;
      const wait=t.wait;
      if (wait) {
        // All finite deadlines in this scan share one clock sample.
        const expired=wait.deadline<Infinity && (now??=time.microseconds())>=wait.deadline;
        if (wait.reason==='io') {
          if (!wait.settled) continue;
        } else if (wait.owner) {
          if (!critical.available(wait.address,t.id)) continue;
        } else if (!expired && !(wait.signal?wait.signal():threads.ready(wait.handle))) continue;
      }
      if (t.id>current.id) { next=t; break; }
      next??=t;
    }
    if (!next && keepMain) { turns=0; return; }
    if (!next) return idle(now);
    select(next);
    const wait=next.wait;
    if (wait?.failed) throw wait.error;
    next.wait=undefined;
  }
  // Only successful synchronous imports can use the precomputed decision.
  // Account for the live task list: CreateThread may have just grown it.
  function completed(r,shouldYield,site=r.site) {
    if (tasks.size>1 || current.suspended) {
      current.pc=regs[8];
      current.site=site;
      current.esp=regs[4];
      turns++;
      if (shouldYield) turns=Infinity;
    }
    return r;
  }
  function after(r) {
    const t=current;
    r.thread=t.id;
    if (r.handled && r.reason===undefined) return completed(r,yieldAfter.has(r.symbol));
    if (tasks.size===1 && !t.suspended && r.reason!=='wait') return r;
    t.pc=regs[8];
    t.site=r.site;
    t.esp=regs[4];
    turns++;
    if (r.reason==='returned' && t!==main) {
      const code=regs[0];
      if (t.esp!==t.end || get(locals.teb(t.id))!==0xffffffff || (w.flags()&0x400))
        throw Error('corrupt thread return');
      select(main);
      threads.retire(t,code);
      exits++;
      return {...r,reason:'thread-exit',eax:code,handled:true};
    }
    if (r.reason==='io' || r.reason==='wait') {
      const wait=t.wait={...r,signal:r.reason==='wait' && !r.owner && threads.watch(r.handle)};
      if (r.reason==='io') {
        wait.ready=r.ready.then(()=>{wait.settled=true;return wakeSource(wait);},error=>{
          wait.failed=wait.settled=true;
          wait.error=error;
          return wakeSource(wait);
        });
      }
      return {...r,reason:'budget',blocked:r.reason};
    }
    if (r.reason==='budget' || (r.handled && yieldAfter.has(r.symbol))) turns=Infinity;
    return r;
  }
  function stats() {
    return {switches,exits,active:current.id,handles:threads.count(),tasks:[...tasks.values()].map(t=>{
      const {id,slot,priority,suspended,start,site,wait}=t;
      const pc=t===current?w.pc()>>>0:t.pc??start;
      const esp=t===current?regs[4]:t.esp;
      const stack=[];
      for (let i=0;esp>=65536 && esp+4*i+4<=guest.length && i<8;i++) stack.push(get(esp+i*4));
      return {id,slot,priority,suspended,start,site,pc,esp,stack,depth:t.callbacks?.depth()??0,
        wait:wait&&{reason:wait.reason,symbol:wait.symbol,handle:wait.handle,owner:wait.owner,
                   address:wait.address,deadline:wait.deadline}};
    })};
  }
  return {before,after,completed,batchLimit,chargeBatch,yields:symbol=>yieldAfter.has(symbol),stats,current:()=>current};
}
