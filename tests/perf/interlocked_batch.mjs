import test from 'node:test';
import assert from 'node:assert/strict';
import {fixture,sp,word,ret} from '../../tools/perf/interlocked_batch.mjs';

const dir=process.env.REOBLIVION_REF_BATCH;
test('charge only completed Interlocked turns and preserve the next host stop',
  {skip:!dir && 'requires private REOBLIVION_REF_BATCH directory'},async()=>{
  const {setup,pc,inc,dec,id}=await fixture(dir);
  async function scenario(enabled) {
    const batches=[],log=[];
    let arm,childReady=false;
    const {rt,w,cpu,regs,put,prepare,create}=await setup(enabled,original=>({
      ...original,
      thread_switch(slot) {
        const ok=original.thread_switch(slot);
        if (ok && slot===1) childReady=true;
        return ok;
      },
      run(n) {if (childReady) arm?.();return original.run(n);},
      run_refs(...args) {
        if (childReady) arm?.();
        const reason=original.run_refs(...args);
        const out=new Uint32Array(original.memory.buffer,original.ref_result(),2);
        batches.push([args[3],out[0]+out[1],reason]);
        return reason;
      }
    }));
    function check(event) {
      const {threads,calls}=rt.stats();
      log.push({event,cpu:cpu.slice(),last:w.last(),reason:w.stop_reason(),threads,calls,
        data:rt.guest.slice(word,sp+1024)});
    }
    const run=(limit,blockBudget=65536,observe)=>rt.run({limit,blockBudget,observe});
    const before=()=>batches.length;
    function expect(i,list) {
      assert.deepEqual(batches.slice(i),enabled?list:[]);
    }
    let i=before();
    const seq=[inc,dec,dec,id,inc,inc];
    prepare(seq);
    check(run(seq.length));
    expect(i,[[6,3,2],[2,2,0x1003]]);
    i=before();
    prepare([inc,dec]);
    check(run(2,1));
    assert.equal(regs[8],inc);
    check(run(1,1));
    expect(i,[[2,0,0],[1,1,0x1003]]);
    i=before();
    prepare(seq);
    check(run(seq.length,65536,event=>check(event)));
    prepare([inc]);
    check(rt.poll());
    prepare([dec]);
    check(rt.step());
    expect(i,[]);
    for (const op of [inc,dec]) for (const initial of [0,0xffffffff,0x7fffffff,0x80000000]) {
      put(word,initial);
      prepare([op],sp+1);
      check(run(1));
      assert.equal(rt.view.getUint32(word,true),(initial+(op===inc?1:-1))>>>0);
    }
    for (const p of [sp+4,sp+8]) {
      prepare([inc]);
      put(sp+8,p);
      check(run(1));
      assert.equal(regs[8],ret);
    }
    for (const [offset,bad,pattern] of [[8,1,/interlocked/],[8,word+1,/interlocked/],
      [8,w.capacity(),/interlocked/],[4,123,/return PC/]]) {
      prepare([inc,dec,inc]);
      put(sp+12+offset,bad);
      assert.throws(()=>run(3),pattern);
      assert.equal(regs[8],dec);
      assert.equal(regs[4],sp+16);
      check(pattern.source);
    }
    prepare([inc,dec]);
    put(sp+12,0x401001);
    check(run(2));
    assert.equal(w.stop_reason(),3);
    // The child has a normal 32-turn quantum, the main thread has four.
    [ret,0xfffffffe,-15].forEach((v,i)=>put(sp+i*4,v));
    regs[4]=sp;regs[8]=pc('SetThreadPriority');
    check(rt.step());
    create(0);
    prepare(Array(40).fill(inc));
    arm=()=>{
      prepare(Array(96).fill(dec),sp+0x2000);
      arm=null;
    };
    i=before();
    check(run(37));
    expect(i,[[32,32,0x1003],[4,4,0x1003],[1,1,0x1003]]);
    assert.equal(rt.stats().threads.switches,3);
    assert.equal(rt.stats().threads.active,2);
    assert.throws(()=>run(0),/call budget/);
    assert.throws(()=>run(2,0),/block budget/);
    return log;
  }
  assert.deepEqual(await scenario(true),await scenario(false));

  async function blocked(enabled) {
    let pending=true;
    const services=[{words:name=>name==='Sleep'?1:undefined,
      call(){return pending?{pending:'io',ready:Promise.resolve()}:0;}}];
    const {rt,prepare,regs}=await setup(enabled,undefined,{services});
    prepare([inc,pc('Sleep'),dec]);
    const stop=rt.run({limit:3});
    assert.equal(stop.reason,'io');
    assert.equal(regs[4],sp+16);
    assert.equal(regs[8],pc('Sleep'));
    assert.equal(rt.view.getUint32(word,true),1);
    await stop.ready;
    pending=false;
    const result=rt.run({limit:2});
    assert.equal(result.reason,'call-budget');
    assert.equal(rt.view.getUint32(word,true),0);
    const {calls,threads}=rt.stats();
    return {calls,threads,regs:[...regs]};
  }
  assert.deepEqual(await blocked(true),await blocked(false));

  for (const mode of ['mutable','detached','no-export']) {
    const {rt,prepare}=await setup(true,w=>({...w,
      run_refs:mode==='no-export'?undefined:()=>assert.fail('unexpected batch')
    }),{services:mode==='mutable'?[{mutableBindings:true,words:()=>undefined}]:[]});
    prepare([inc]);
    if (mode==='detached') {
      rt.locals.detach(1);
      assert.throws(()=>rt.run({limit:1}),/unknown guest thread/);
    } else assert.equal(rt.run({limit:1}).reason,'call-budget');
  }
});
