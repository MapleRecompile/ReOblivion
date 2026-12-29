// Start at the game's four lock acquisitions. Check both real indirect
// CALLs against ordinary one-turn host polling in an independent instance.
import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,ret,sp} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const options={skip:!root || !build?'run python -m unittest tests.test_thread_pair':false};
const enter='EnterCriticalSection',leave='LeaveCriticalSection',id='GetCurrentThreadId';
const init='InitializeCriticalSection',slot=0x9eb0d0,object=0x24000,fixed=0xad7f00;
const sites=[
  {begin:0x6f1a2b,query:0x6f1a3f,saved:12,lock:object},
  {begin:0x6dfb08,query:0x6dfb1c,saved:8,lock:object},
  {begin:0x430930,query:0x43093c,saved:4,lock:fixed},
  {begin:0x444d40,query:0x444d4b,saved:0,lock:fixed}
];
const get=(ctx,p)=>ctx.rt.view.getUint32(p,true);
function start(ctx,site,at=sp,lock=site.lock) {
  const {regs,put}=ctx;
  put(0xae8000,lock-0x180);
  regs.set([0x55443322,0x4321,0x6f010203,0x25000,at,0x12345678,lock-0x80,0xabcdef01,site.begin]);
}
function snapshot({rt,cpu,w}) {
  const {calls,threads,criticalSections}=rt.stats();
  const copy=(p,n)=>rt.guest.slice(p,p+n);
  return {calls,threads,criticalSections,last:w.last(),reason:w.stop_reason(),cpu:cpu.slice(),
    stack:copy(sp-128,640),child:copy(sp+0x2000-64,128),object:copy(object,160),fixed:copy(fixed,32),
    iat:copy(slot-112,160),low:copy(65532,48),tail:rt.guest.slice(-48)};
}

test('pair only an eligible thread query after a committed lock acquisition',options,async t=>{
  const setup=await fixture(root,build);
  const old=await setup(false),fast=await setup(true),{rt,regs,w,pc}=fast;
  const both=fn=>{fn(old);fn(fast);};
  const begin=(...args)=>both(ctx=>start(ctx,...args));
  const call=(name,...args)=>both(ctx=>ctx.call(name,...args));
  const set=(p,x)=>both(ctx=>ctx.put(p,x));
  const end=rt.guest.length;
  assert.equal(get(fast,slot),pc(id));
  assert.equal(get(fast,0x9eb06c),pc(enter));
  assert.equal(typeof w.thread_query,'function');
  assert.throws(()=>rt.threadPairBatch(1),TypeError);
  call(init,object);call(init,fixed);

  let batches=0,hits=0;
  function compare(n,expected,{limit=n,budget=65536,error}={}) {
    const progress={},before=rt.threadPairCount(),label='batch '+batches;
    function step(fn) {
      if(error){assert.throws(fn,error);return;}
      return fn();
    }
    const a=step(()=>{
      let result;
      for(let i=0;i<n;i++) result=old.rt.poll(budget);
      return result;
    });
    const b=step(()=>rt.pollBatch(limit,budget,progress));
    assert.deepEqual(b,a,label);
    assert.equal(progress.count,n,label);
    assert.equal(rt.threadPairCount()-before,expected,label);
    assert.deepEqual(snapshot(fast),snapshot(old),label);
    hits+=expected;batches++;
    return b;
  }
  function completed(site,at=sp) {
    const {query,saved,lock}=site;
    assert.deepEqual([regs[0],regs[4],regs[8],w.last(),w.stop_reason()],[1,at-saved,query+6,query,2]);
    assert.equal(get(fast,at-saved-8),query);
    assert.equal(get(fast,at-saved-4),query+6);
    assert.equal(get(fast,lock+12),1);
  }

  for(const site of sites){
    if(site!==sites[0]) rt.threadPairBatch(false);
    begin(site);compare(2,0);completed(site);call(leave,site.lock);
    rt.threadPairBatch(true);
    for(const offset of [0,1,2,3]){
      const at=sp+offset;
      for(const budget of [2,3,65536]){
        begin(site,at);
        compare(2,1,{budget});completed(site,at);call(leave,site.lock);
      }
      begin(site,at);
      compare(1,0);
      assert.equal(regs[8],site.query);
      compare(1,0);
      completed(site,at);call(leave,site.lock);
      // A CALL can retire without budget left to recognize its host stub.
      begin(site,at);
      assert.equal(compare(1,0,{limit:2,budget:1}).reason,'budget');
      assert.equal(regs[8],pc(enter));
      assert.equal(compare(2,0,{budget:1}).reason,'budget');
      assert.equal(regs[8],pc(id));
      compare(1,0,{budget:1});completed(site,at);call(leave,site.lock);
    }
    call('SetLastError',0x1937);
    set(slot,pc('GetLastError'));begin(site);compare(2,0);
    assert.equal(regs[0],0x1937);call(leave,site.lock);
    for(const [target,reason] of [[0,'invalid'],[0x401001,'unmapped']]){
      set(slot,target);begin(site);
      assert.equal(compare(2,0).reason,reason);
      assert.equal(regs[8],target);
      call(leave,site.lock);
    }
    set(slot,pc(id));
  }
  const simple=sites[3];
  for(const at of [65544,65545,end-1,end]){
    begin(simple,at);
    compare(2,1);
    completed(simple,at);
    call(leave,fixed);
  }

  // Initialization and reentry maintain lock depth even if the query's
  // PUSH aliases a word just synchronized by the lock provider.
  const alias=sp-sites[0].saved-4;
  call(init,alias);
  begin(sites[0],sp,alias);
  compare(2,1);
  assert.equal(get(fast,alias),sites[0].query+6);
  assert.equal(get(fast,alias+8),1);
  call(leave,alias);
  begin(simple);compare(2,1);
  begin(simple);compare(2,1);
  assert.equal(get(fast,fixed+8),2);
  call(leave,fixed);call(leave,fixed);

  // A lock can overwrite the query IAT slot during the preceding JS call.
  // No target may be prefetched before the acquisition commits.
  call(init,slot);set(slot,pc(id));
  begin(sites[0],sp,slot);
  assert.equal(compare(2,0).reason,'invalid');
  assert.equal(get(fast,slot),0);
  call(leave,slot);call('DeleteCriticalSection',slot);set(slot,pc(id));
  for(const [lock,error] of [[object+1,/critical section address/],[object+32,/unknown critical section/]]){
    begin(sites[0],sp,lock);
    compare(1,0,{limit:2,error});
  }
  // Even a matching return PC cannot turn a different API into Enter.
  call(enter,fixed);
  both(ctx=>{ctx.prepare([[leave,fixed]]);ctx.put(sp+4,simple.query);});
  compare(2,0);
  both(ctx=>ctx.prepare([[enter,fixed],[id],[leave,fixed]]));
  compare(3,0); // a generic RET continuation, even with identical host calls

  // Check direct export refusal without relying on the helper's own gate.
  begin(simple);compare(1,0);
  const stop=new Uint32Array(w.memory.buffer,w.stop_address(),1);
  let refusals=0;
  function refuse(budget=2,tid=pc(id),thread=1) {
    const before=snapshot(fast);
    assert.equal(w.thread_query(budget,tid,thread),0);
    assert.deepEqual(snapshot(fast),before);
    refusals++;
  }
  refuse(0);refuse(1);refuse(2,pc('GetLastError'));refuse(2,pc(id),0);
  for(const [array,index,values] of [[stop,0,[0,1,3]],[regs,8,[ret,simple.query+1]],
      [regs,4,[0,3,65539,end+1,0xffffffff,...Array.from({length:7},(_,i)=>slot+1+i)]]]){
    const saved=array[index];
    for(const value of values){array[index]=value;refuse();}
    array[index]=saved;
  }
  fast.put(slot,pc('GetLastError'));refuse();fast.put(slot,pc(id));
  compare(1,0);completed(simple);call(leave,fixed);

  const before=rt.threadPairCount();
  begin(simple);
  const events=[];
  both(ctx=>{
    const seen=[];
    assert.equal(ctx.rt.run({limit:2,observe:e=>seen.push(e)}).reason,'call-budget');
    assert.deepEqual(seen.map(e=>e.symbol),[enter,id].map(n=>'kernel32.dll!'+n));
    events.push(seen);
  });
  assert.deepEqual(events[1],events[0]);
  assert.equal(rt.threadPairCount(),before);
  call(leave,fixed);
  t.diagnostic(batches+' batches, '+hits+' pairs, '+refusals+' rejected engine calls');

  async function quantum(local,prefix) {
    const ctx=await setup(local);
    ctx.call(init,fixed);
    ctx.call('CreateThread',0,0,0x475d30,0,4,0);
    if(local) ctx.rt.threadPairBatch(true);
    // Redirect the last synthetic RET to the actual PUSH/CALL block.
    const {top}=ctx.prepare(Array.from({length:prefix},()=>[id]));
    ctx.put(top-4,simple.begin);
    const progress={},n=Math.min(32,prefix+2);
    function run(turns,limit){
      if(local){
        assert.ok(ctx.rt.pollBatch(limit,65536,progress).handled);
        assert.equal(progress.count,turns);
      } else for(let i=0;i<turns;i++) assert.ok(ctx.rt.poll().handled);
    }
    run(n,64);
    const first=snapshot(ctx);
    if(prefix===31) {
      assert.equal(ctx.regs[8],simple.query);
      run(1,1);
    }
    if(local) assert.equal(ctx.rt.threadPairCount(),+(prefix===30));
    assert.equal(ctx.regs[8],simple.query+6);
    assert.equal(ctx.regs[4],top);
    return [first,snapshot(ctx)];
  }
  for(const prefix of [30,31]) assert.deepEqual(await quantum(true,prefix),await quantum(false,prefix));

  async function contended(local) {
    let arm=false,childStarted=false;
    const ctx=await setup(local,engine=>({...engine,thread_switch(index){
      const result=engine.thread_switch(index);
      if(result && index===1 && !childStarted) arm=true;
      return result;
    },run(budget){
      if(arm){arm=false;childStarted=true;start(ctx,simple,sp+0x2000);}
      return engine.run(budget);
    }}));
    if(local) ctx.rt.threadPairBatch(true);
    ctx.call(init,fixed);ctx.call(enter,fixed);
    ctx.call('SetThreadPriority',0xfffffffe,-15);
    ctx.call('CreateThread',0,0,0x475d30,0,0,0);
    ctx.prepare([[leave,fixed],[id],[id],[id]]);
    const log=[];
    for(const n of [1,4,2]){
      let event;
      if(local){
        const progress={};
        event=ctx.rt.pollBatch(n===2?2:8,65536,progress);
        assert.equal(progress.count,n);
        assert.equal(ctx.rt.threadPairCount(),+(n===2));
      } else for(let i=0;i<n;i++) event=ctx.rt.poll();
      log.push({event,state:snapshot(ctx)});
    }
    assert.equal(log[0].event.blocked,'wait');
    assert.equal(log[2].state.threads.switches,3);
    assert.equal(log[2].state.calls['kernel32.dll!'+enter],2);
    assert.equal(ctx.regs[0],2);
    assert.equal(ctx.regs[8],simple.query+6);
    assert.equal(get(ctx,fixed+12),2);
    return log;
  }
  assert.deepEqual(await contended(true),await contended(false));

  // Trap before the merged operation, or in the actual translated block
  // following a successful pair. Only committed calls may be charged.
  async function trap(local,after) {
    const site=after?sites[1]:simple;
    let armed=false;
    const ctx=await setup(local,engine=>({...engine,thread_query(...args){
      if(armed && !after) throw Error('query interrupted');
      return engine.thread_query(...args);
    },run(budget){
      if(armed && !after && engine.pc()===site.query) throw Error('query interrupted');
      return engine.run(budget);
    }}));
    if(local) ctx.rt.threadPairBatch(true);
    ctx.call(init,site.lock);
    ctx.call('CreateThread',0,0,0x475d30,0,4,0);
    start(ctx,site);
    if(after) ctx.regs[3]=ctx.w.memory.buffer.byteLength-ctx.w.guest()+4096;
    armed=true;
    const progress={},done=after?2:1;
    if(!local) for(let i=0;i<done;i++) ctx.rt.poll();
    assert.throws(()=>local?ctx.rt.pollBatch(3,65536,progress):ctx.rt.poll(),
      after?WebAssembly.RuntimeError:/query interrupted/);
    if(local){
      assert.equal(progress.count,done+1);
      assert.equal(ctx.rt.threadPairCount(),+after);
    }
    const result=[snapshot(ctx)];
    assert.equal(result[0].calls['kernel32.dll!'+enter],1);
    assert.equal(result[0].calls['kernel32.dll!'+id]??0,+after);
    if(!after){
      armed=false;
      assert.equal(ctx.regs[8],site.query);
      if(local) ctx.rt.pollBatch(1,65536,progress);
      else ctx.rt.poll();
      result.push(snapshot(ctx));
      // Both the first committed call and the retried query consumed
      // one turn. The same 30 turns must remain before rescheduling.
      ctx.prepare(Array.from({length:31},()=>[id]));
      if(local){
        ctx.rt.pollBatch(31,65536,progress);
        assert.equal(progress.count,30);
      } else for(let i=0;i<30;i++) ctx.rt.poll();
      result.push(snapshot(ctx));
    }
    return result;
  }
  for(const after of [false,true]) assert.deepEqual(await trap(true,after),await trap(false,after));
  const unsupported=await setup(true,engine=>({...engine,thread_query:undefined}));
  unsupported.rt.threadPairBatch(false);
  assert.throws(()=>unsupported.rt.threadPairBatch(true),/thread query unavailable/);
});
