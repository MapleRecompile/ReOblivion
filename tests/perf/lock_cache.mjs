import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import test from 'node:test';
import {pathToFileURL} from 'node:url';
import {fixture,lock,ret,sp} from '../../tools/perf/scalar_batch.mjs';

const host=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const enter=p=>['EnterCriticalSection',p],leave=p=>['LeaveCriticalSection',p];
const acquire=enter(lock),release=leave(lock),id=['GetCurrentThreadId'];
const probe=['TryEnterCriticalSection',lock],remove=['DeleteCriticalSection',lock];
const locks=Array.from({length:5},(_,i)=>lock-i*24);
const childStack=sp+0x2000;

test('depth above UINT32_MAX stays owned in JS and becomes cacheable again on Leave',
  {skip:!host && 'set REOBLIVION_SCALAR_BATCH to the private lock helper directory'},async()=>{
  const {criticalSections}=await import(pathToFileURL(resolve(host,'web/host/critical.mjs')));
  const module=await WebAssembly.compile(await readFile(resolve(host,'lock.wasm')));
  const memory=new WebAssembly.Memory({initial:4});
  const guest=65536,bytes=131072,addr=bytes-24,stack=0x10100,owner=0xffffffff;
  const critical=criticalSections(new Uint8Array(memory.buffer,guest,bytes));
  const fields=new Uint32Array(memory.buffer,guest+addr,6);
  const regs=new Uint32Array(memory.buffer,256,9);
  const en=0xc00010,lv=0xc00020;
  let misses=0;
  const unexpected=()=>assert.fail('unexpected helper callback');
  const env={memory,run:()=>2,charge(){},constant:unexpected,mathOp:unexpected,stateOp:unexpected,
    scan_pairs:unexpected,advance(thread,pc) {
      misses++;
      assert.equal(thread>>>0,owner);
      const op=critical.scalar(pc===en?acquire[0]:release[0]);
      regs[0]=op(thread>>>0,addr);
      regs[4]=stack+8;
      regs[8]=ret;
      return 1;
    }};
  const w=new WebAssembly.Instance(module,{env}).exports;
  w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,en,lv,0,0,0);
  new Uint32Array(memory.buffer,36,1)[0]=2;
  new Uint32Array(memory.buffer,guest+stack,2).set([ret,addr]);
  w.lockMode(1);
  critical.lockProvider(w);
  critical.call('InitializeCriticalSectionAndSpinCount',[addr,owner],owner);
  critical.call(acquire[0],[addr],owner);
  assert.equal(w.lockGet(0,1),1);
  // Seed only the private slot to avoid billions of calls. The original
  // JS record and guest mirror deliberately retain their old depth.
  w.lockSet(0,addr,owner,0xfffffffe,0x7fffffff);
  function turn(pc,depth,expectedMisses) {
    regs[4]=stack;
    regs[8]=pc;
    assert.equal(w.burst(65536,1,owner,0x10000),65536+4099);
    assert.equal(misses,expectedMisses);
    assert.equal(regs[0],+(pc===en));
    assert.equal(regs[4],stack+8);
    assert.equal(regs[8],ret);
    assert.deepEqual([...fields],[0,(depth-1)>>>0,depth>>>0,owner,0,0x7fffffff]);
    assert.equal(critical.available(addr,owner),true);
    assert.equal(critical.available(addr,1),false);
  }
  turn(en,0xffffffff,0);
  // Two instances importing identical linear memory cannot share slots.
  const other=new WebAssembly.Instance(module,{env}).exports;
  assert.equal(other.lockGet(0,0),0);
  assert.equal(other.lockCount(0),0n);
  turn(en,0x100000000,1);
  assert.equal(w.lockGet(0,0),0);
  assert.equal(critical.call(probe[0],[addr],1).eax,0);
  assert.throws(()=>critical.call(remove[0],[addr],owner),/delete while owned/);
  turn(lv,0xffffffff,2);
  turn(lv,0xfffffffe,2);
  assert.equal(w.lockCount(0),1n);
  assert.equal(w.lockCount(1),1n);
});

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
