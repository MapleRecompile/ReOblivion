import test from 'node:test';
import assert from 'node:assert/strict';
import {fixture,sp,word,ret,lock} from '../../tools/perf/scalar_batch.mjs';

// With an explicit Wasm build the default comparison is between poll and
// pollBatch in the same host. The experiment can supply a private variant.
const dir=process.env.REOBLIVION_SCALAR_BATCH??(process.env.REOBLIVION_SCALAR_BUILD && '.');
const build=process.env.REOBLIVION_SCALAR_BUILD??'build/post';
const inc=['InterlockedIncrement',word],dec=['InterlockedDecrement',word];
const id=['GetCurrentThreadId'],other=['InterlockedExchange',word-4,5];
const enter=['EnterCriticalSection',lock],leave=['LeaveCriticalSection',lock];

test('bounded scalar polls preserve events, stack, counters and scheduler exits',
  {skip:!dir && 'set REOBLIVION_SCALAR_BUILD to run the real Wasm differential'},async()=>{
  const setup=await fixture(dir,build);
  async function pair(fast) {
    let child,arm=false;
    const ctx=await setup(fast,w=>({...w,
      thread_switch(slot) {
        const ok=w.thread_switch(slot);
        if (ok && slot===1) arm=true;
        return ok;
      },
      run(n) {
        // Leave the original child stack intact for callbackStack checks.
        if (arm && child) {ctx.prepare(child,sp+0x2000);child=null;}
        return w.run(n);
      }
    }));
    return {...ctx,armChild(seq) {
      ctx.call('SetThreadPriority',0xfffffffe,-15);
      ctx.call('CreateThread',0,0,0x475d30,0,0,0);
      child=seq;
    }};
  }
  async function scenario(fast) {
    const log=[];
    const ctx=await pair(fast);
    const {rt,regs,cpu,w,prepare,put,call}=ctx;
    const progress={};
    function batch(limit,expected,budget=65536,fail) {
      let stop;
      const run=()=>{
        if (fast) stop=rt.pollBatch(limit,budget,progress);
        else for(let i=0;i<expected;i++) stop=rt.poll(budget);
      };
      if (fail) { assert.throws(run,fail); stop=fail.source; }
      else run();
      if (fast) assert.equal(progress.count,expected);
      const {threads,calls}=rt.stats();
      log.push({stop,calls,threads,cpu:cpu.slice(),last:w.last(),reason:w.stop_reason(),
        guest:rt.guest.slice(lock,sp+512),error:rt.view.getUint32(rt.locals.teb(1)+52,true)});
      return stop;
    }
    call('InitializeCriticalSection',lock);
    call('TlsAlloc');
    call('TlsSetValue',0,99);
    prepare([inc,dec,enter,id,leave,['SetLastError',123],['GetLastError'],['TlsGetValue',0],other,inc]);
    batch(10,9);
    batch(1,1);
    prepare([inc,dec],sp+1);
    batch(2,1,1);
    batch(2,2);
    prepare([inc,dec]);
    put(sp+12,0x401001);
    assert.equal(batch(2,2).reason,'unmapped');
    prepare([inc,dec]);
    put(sp+16,100);
    batch(2,2,65536,/return PC/);
    prepare([inc,['InterlockedIncrement',word+1]]);
    batch(2,2,65536,/interlocked/);
    for (const offset of [4,8]) {
      prepare([['InterlockedIncrement',sp+offset],dec]);
      batch(2,2);
    }
    prepare([inc,dec]);
    log.push(rt.step(),rt.poll());
    prepare([inc,other,id,dec]);
    const events=[];
    const observed=rt.run({limit:4,observe:e=>events.push(e)});
    assert.equal(observed.reason,'call-budget');
    assert.deepEqual(events.map(e=>e.symbol),[inc,other,id,dec].map(([name])=>'kernel32.dll!'+name));
    log.push(events);
    prepare(Array(35).fill(id));
    batch(32,32);
    batch(3,3);
    if (fast) {
      assert.throws(()=>rt.pollBatch(0,1,progress),/poll limit/);
      assert.throws(()=>rt.pollBatch(2049,1,progress),/poll limit/);
      assert.throws(()=>rt.pollBatch(1,0,progress),/block budget/);
    }
    ctx.armChild(Array(96).fill(dec));
    prepare(Array(64).fill(inc));
    batch(37,32);
    batch(5,4);
    batch(1,1);
    assert.equal(rt.stats().threads.switches,3);
    assert.equal(regs[8],ret);
    return log;
  }
  assert.deepEqual(await scenario(true),await scenario(false));

  async function contended(fast) {
    const {rt,prepare,armChild,call}=await pair(fast);
    call('InitializeCriticalSection',lock);
    call('EnterCriticalSection',lock);
    armChild([inc,enter,leave,id]);
    prepare([leave,id,inc,dec]);
    const log=[];
    for (const n of [2,4,3]) {
      let event;
      if (fast) {
        const progress={};
        event=rt.pollBatch(n===3?3:8,65536,progress);
        assert.equal(progress.count,n);
      } else for(let i=0;i<n;i++) event=rt.poll(65536);
      const {threads,calls}=rt.stats();
      log.push({event,threads,calls,data:rt.guest.slice(lock,word+4)});
    }
    assert.equal(log[0].event.blocked,'wait');
    assert.equal(log[2].event.handled,true);
    assert.equal(log[2].calls['kernel32.dll!EnterCriticalSection'],2);
    return log;
  }
  assert.deepEqual(await contended(true),await contended(false));
  async function blocked(fast) {
    let pending=true;
    const services=[{words:n=>n==='Sleep'?1:undefined,
      call(){return pending?{pending:'io',ready:Promise.resolve()}:0;}}];
    const {rt,prepare,regs,pc}=await setup(fast,undefined,{services});
    prepare([inc,['Sleep',0],dec]);
    const progress={};
    const poll=()=>fast?rt.pollBatch(3,65536,progress):rt.poll();
    if (!fast) poll();
    const stop=poll();
    if (fast) assert.equal(progress.count,2);
    assert.equal(stop.reason,'io');
    assert.equal(regs[8],pc('Sleep'));
    await stop.ready;
    pending=false;
    assert.ok(poll().handled);
    if (fast) assert.equal(progress.count,1);
    assert.ok(rt.poll().handled);
    const {threads,calls}=rt.stats();
    return {threads,calls,regs:[...regs]};
  }
  assert.deepEqual(await blocked(true),await blocked(false));

  // A guest fault on the second entrance must preserve the successful
  // prefix. The next call resumes with the original remaining quantum.
  async function fault(fast) {
    let turns;
    const {rt,call,prepare,cpu}=await setup(fast,w=>({...w,run(n) {
      if (turns && --turns===0) throw Error('guest trap');
      return w.run(n);
    }}));
    call('CreateThread',0,0,0x475d30,0,4,0);
    prepare(Array(34).fill(inc));
    turns=2;
    const progress={};
    if (!fast) rt.poll();
    assert.throws(()=>fast?rt.pollBatch(16,65536,progress):rt.poll(),/guest trap/);
    if (fast) {
      assert.equal(progress.count,2);
      rt.pollBatch(33,65536,progress);
      assert.equal(progress.count,31);
    } else for (let i=0;i<31;i++) rt.poll();
    const {calls,threads}=rt.stats();
    return {calls,threads,cpu:cpu.slice()};
  }
  assert.deepEqual(await fault(true),await fault(false));

  for (const options of [{mutableBindings:true}, {legacy:true}]) {
    const services=[{mutableBindings:options.mutableBindings,words:()=>undefined}];
    const {rt,prepare,regs}=await setup(true,w=>options.legacy?{...w,stop_address:undefined}:w,{services});
    const progress={};
    prepare([inc,dec]);
    assert.equal(rt.pollBatch(2,65536,progress).handled,true);
    assert.equal(progress.count,1);
    assert.equal(regs[4],sp+12);
    assert.equal(rt.poll().handled,true);
  }
});
