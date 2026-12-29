import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,lock,ret,sp} from '../../tools/perf/scalar_batch.mjs';

const host=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const enter=p=>['EnterCriticalSection',p],leave=p=>['LeaveCriticalSection',p];
const acquire=enter(lock),release=leave(lock),id=['GetCurrentThreadId'];
const probe=['TryEnterCriticalSection',lock],remove=['DeleteCriticalSection',lock];
const locks=Array.from({length:5},(_,i)=>lock-i*24);
const childStack=sp+0x2000;

test('cached critical sections preserve JS ownership, CPU, completed calls and scheduler waits',
  {skip:(!host || !build) && 'set REOBLIVION_SCALAR_BATCH and REOBLIVION_SCALAR_BUILD'},async()=>{
  const setup=await fixture(host,build);
  async function scenario(fast) {
    let child,selected=false,untilTrap=0;
    const ctx=await setup(fast,w=>({...w,
      thread_switch(slot) {
        const ok=w.thread_switch(slot);
        if (ok && slot===1) selected=true;
        return ok;
      },
      run(n) {
        if (untilTrap && !--untilTrap) throw Error('simulated guest trap');
        // Wait until callbackStack has inspected the real thread stack.
        if (selected && child) {ctx.prepare(child,childStack);child=null;}
        return w.run(n);
      }
    }));
    const {rt,w,prepare,regs,cpu,put,pc}=ctx;
    const snapshots=[];
    let hits=0;
    function mode(enabled) {
      if (fast) {
        rt.lockBatch(enabled);
        assert.equal(rt.lockCount(),hits);
      }
    }
    function state(depth,owner=depth?1:0,spin=0x31) {
      const fields=Array.from({length:6},(_,i)=>rt.view.getUint32(lock+i*4,true));
      assert.deepEqual(fields,[0,(depth-1)>>>0,depth,owner,0,spin]);
    }
    function run(seq,delta,{stack=sp,limit=seq?.length,turns=limit,stamp,fail,method='batch'}={}) {
      if (seq) prepare(seq,stack);
      stamp?.();
      const progress={count:1};
      const invoke=()=>method==='batch'?rt.pollBatch(limit,65536,progress):rt[method]();
      let result;
      if (fail) assert.throws(invoke,fail);
      else result=invoke();
      assert.equal(progress.count,turns);
      const {calls,threads,criticalSections}=rt.stats();
      snapshots.push({cpu:cpu.slice(),calls,threads,criticalSections,result,turns:progress.count,
        last:w.last(),reason:w.stop_reason(),memory:rt.guest.slice(locks.at(-1)-16,sp+512),
        child:rt.guest.slice(childStack,childStack+128)});
      hits+=delta;
      if (fast) assert.equal(rt.lockCount(),hits,'unexpected cache count at operation '+snapshots.length);
      return result;
    }
    const step=op=>run([op],0,{method:'step'});
    const init=['InitializeCriticalSectionAndSpinCount',lock,0x80000031];
    step(init);
    for (const p of locks.slice(1)) step(['InitializeCriticalSection',p]);
    run([acquire,release],0); // Default off.
    if (fast) assert.throws(()=>rt.lockBatch(1),/lock batch mode/);
    mode(true);
    run([acquire,acquire,acquire,release],3);
    state(2);
    run([remove],0,{fail:/delete while owned/});
    run([release,release],2);
    state(0);
    run([acquire,release,release],2,{fail:/non-owner/});
    state(0);
    run([acquire,release],2,{stack:sp+3});
    // The canonical record survives arbitrary guest writes. Even the
    // live return address and argument may alias fields rewritten by sync.
    for (const offset of [-8,-4,4,12]) {
      rt.guest.fill(0x7b,lock,lock+24);
      run([acquire],1,{stack:lock+offset});
      assert.equal(regs[8],ret);
      state(1);
      run([release],1,{stack:lock+offset});
      assert.equal(regs[8],ret);
      state(0);
    }
    run([acquire,release],1,{stamp:()=>put(sp+16,123),fail:/return PC/});
    state(1);
    run([release,enter(lock+1)],1,{fail:/critical section address/});
    state(0);
    run([enter(0xfffffffc)],0,{fail:/critical section address/});
    run([enter(lock+4)],0,{fail:/unknown critical section/});
    untilTrap=3;
    run([acquire,acquire,release],2,{fail:/simulated guest trap/});
    state(2);
    run(null,1,{limit:1});
    state(1);
    run([release],1);

    // Switching off must publish a dirty depth. Re-enabling starts cold.
    run([acquire,acquire],2);
    mode(false);
    run([release],0);
    state(1);
    mode(true);
    run([release,acquire],1);
    state(1);
    assert.equal(step(probe).eax,1);
    state(2);
    run([release],0,{method:'poll'});
    run([release],1);
    state(0);
    step(remove);
    run([acquire],0,{fail:/unknown critical section/});
    step(['InitializeCriticalSection',lock]);
    run([acquire,release],1);
    state(0,0,0);
    step(remove);
    step(init);
    assert.equal(step(probe).eax,1);
    run([release],1);
    state(0);

    // Four live entries, then touch the oldest without changing its
    // insertion order. Evict each owned entry and reload it via Leave.
    mode(false);
    mode(true);
    run([...locks.slice(0,4).map(enter),acquire],1);
    state(2);
    run([enter(locks[4]),acquire],0);
    state(3);
    run(locks.slice(1).map(leave),0);
    run([release,release,release],2);
    state(0);
    for (const p of locks.slice(1)) step(['DeleteCriticalSection',p]);

    // Start a runnable worker while the main thread owns a nested lock.
    // A bad Leave and unsuccessful TryEnter must leave ownership intact.
    mode(false);
    mode(true);
    step(acquire);
    run([acquire],1);
    step(['SetThreadPriority',0xfffffffe,-15]);
    step(['CreateThread',0,0,0x475d30,0,0,0]);
    child=[id,release];
    prepare([release,release,id,id]);
    run(null,0,{limit:8,turns:2,fail:/non-owner/});
    state(2);
    run([probe,acquire,acquire,release,release,id],0,{stack:childStack,limit:8,turns:1});
    assert.equal(regs[0],0);
    const blocked=run(null,0,{limit:8,turns:1});
    assert.equal(blocked.blocked,'wait');
    assert.equal(blocked.thread,2);
    assert.equal(blocked.owner,1);
    assert.equal(blocked.address,lock);
    assert.equal(regs[8],pc(acquire[0]));
    const waitingSP=regs[4];
    assert.equal(rt.view.getUint32(waitingSP,true),ret);
    assert.equal(rt.view.getUint32(waitingSP+4,true),lock);
    run(null,1,{limit:1});
    state(1);
    run(null,1,{limit:8,turns:3});
    state(0);
    run(null,2,{limit:2});
    state(2,2);
    assert.equal(regs[4],waitingSP+8+12);
    run(null,2,{limit:3});
    state(0);
    assert.equal(regs[0],2);
    assert.equal(rt.stats().threads.switches,3);
    return snapshots;
  }
  const reference=await scenario(false);
  assert.deepEqual(await scenario(true),reference);
});
