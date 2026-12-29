// REOBLIVION_THREAD_TAIL points to a thread_tail --control build.
import assert from 'node:assert/strict';
import {fixture} from '../../tools/perf/scalar_batch.mjs';
import test from 'node:test';

const build=process.env.REOBLIVION_THREAD_TAIL;
const entry=0x4529b2,eq=0x4529b6,ne=0x4529be,sp=0x19000100,field=0x24018;
const returned=0x20000,stub=0xc002f0;
const eax=0xf80abc10,savedDI=0xabc88899,savedSI=0x90123456;

test('thread flag query continuation matches both original translated blocks',
  {skip:!build && 'set REOBLIVION_THREAD_TAIL to a --control build'},async t=>{
  const create=await fixture('.',build);
  const {w,rt}=await create(false);
  const mem=w.memory.buffer,end=w.capacity();
  const bytes=new Uint8Array(mem,w.guest(),end),view=new DataView(mem,w.guest(),end);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),17);
  const hooks=new Uint32Array(mem,w.thread_tail_watch(),4);
  const filter=new Uint8Array(mem,w.watch_filter(),4096);
  const counts=()=>[0,1,2].map(i=>w.thread_tail_count(i));
  const put=(addr,x)=>view.setUint32(addr,x,true);
  let cases=0,hits=0;

  function compare({a=eax,b=a,flags=0xabc40001,at=sp,p=field,target=returned,
                    budget=2,start=entry,watch=0,watched=false,hit=true}={}) {
    const label=JSON.stringify({a,b,flags,at,p,target,budget,start,watch,watched});
    function run(on) {
      w.thread_tail_select(on);
      w.enter(start);
      if (watch) hooks[watch]=1;
      if (watched) filter[(a===b?eq:ne)&4095]=1;
      try {
        r.set([a,0x1122,0x3344,0x5566,at,0x7788,p-24,b,start,1,1,1,1,1,1,1,0x202]);
        for (const [n,x] of [savedDI,savedSI,target].entries())
          if (at+n*4<=end-4) put(at+n*4,x);
        // Invalid reads past the guest arena belong to the original dispatcher.
        // Never write beyond it when setting up a partial field or stack.
        if (p<=end-4) put(p,flags);
        else if (p<end) bytes[p]=flags;
        const slice=(addr,n)=>bytes.slice(addr,addr+n);
        const state=()=>[slice(at,12),slice(p,4),hooks.slice()];
        const guest=state(),before=counts();
        const status=watched?w.run_watched(budget):w.run(budget);
        const [ok,miss,same]=counts().map((x,i)=>x-before[i]);
        assert.equal(ok,Number(on && hit),label);
        assert.equal(same,Number(on && hit && a===b),label);
        if (on && !watch && !watched)
          assert.equal(miss,Number(!hit && start===entry && budget>0),label);
        assert.deepEqual(state(),guest,label);
        return {cpu:cpu.slice(),status,last:w.last(),reason:w.stop_reason(),
          remaining:watched?w.watch_left():null};
      } finally {
        if (watch) hooks[watch]=0;
        if (watched) filter[(a===b?eq:ne)&4095]=0;
      }
    }
    const original=run(0),candidate=run(1);
    assert.deepEqual(candidate,original,label);
    if (hit && budget===2) {
      const x=a===b?a:flags>>>18,bit=(a===b?flags:x)&1;
      // SHR and AND both preserve the auxiliary carry of the original CMP.
      assert.equal(r[0],((x&0xffffff00)|bit)>>>0,label);
      assert.deepEqual([...r.slice(6,16)],[savedSI,savedDI,target,0,1-bit,0,0,1-bit,
        ((a^b^(a-b))>>>4)&1,1],label);
      assert.equal(r[4],at+12,label);
      assert.equal(candidate.last,a===b?eq:ne,label);
      assert.equal(candidate.status,0,label);
    }
    hits+=Number(hit);
    cases++;
    return candidate;
  }

  for (const b of [eax,eax-1,eax+1,0,0xffffffff]) {
    for (const flags of [0,1,0x40000,0xfffbffff,0xffffffff,0x80000000])
      compare({b,flags});
    for (const budget of [0,1,2,3,64])
      compare({b,budget,hit:budget>=2});
    for (const target of [stub,0x401001,0,0xffffffff,returned])
      compare({b,target,budget:3});
    for (const watch of [1,2,3]) compare({b,watch,hit:false});
    const step=compare({b,watched:true,budget:7,hit:false});
    assert.equal(step.remaining,6);
    assert.equal(r[8],b===eax?eq:ne);
    compare({b,start:b===eax?eq:ne,budget:1,hit:false});
  }
  for (const b of [eax,eax+1]) {
    for (const at of [65536,sp+1,end-12]) compare({at,b});
    for (const at of [65535,end-11,end-4]) compare({at,b,hit:false});
    for (const p of [65536+24,field+1,end-4]) compare({p,b});
    for (const p of [0,65535,65535+24,end]) compare({p,b,hit:false});
    compare({target:end-0x200100,b,hit:false});
  }
  compare({p:end-1});
  compare({p:end-1,b:eax+1,hit:false});
  // From the actual CALL, the host must still see exactly one query.
  // The return to the continuation begins a fresh block budget.
  function poll(on,expected) {
    w.thread_tail_select(on);
    w.enter(0x4529a0);
    put(0xad51a8,0x25000);
    put(0x25010,expected);
    put(field,1);
    put(sp,returned);
    r[1]=field-24;
    r[4]=sp;
    r[6]=savedSI;
    r[7]=savedDI;
    const queries=()=>rt.stats().calls['kernel32.dll!GetCurrentThreadId']??0;
    const before=counts()[0],calls=queries();
    assert.equal(rt.poll(2).handled,true);
    assert.equal(queries(),calls+1);
    assert.equal(counts()[0],before);
    assert.equal(w.last(),0x4529a0);
    assert.equal(r[8],entry);
    assert.equal(r[0],1);
    assert.equal(w.run(3),1);
    assert.equal(counts()[0]-before,on);
    assert.equal(r[0],Number(expected===1));
    return {cpu:cpu.slice(),last:w.last(),stop:w.stop_reason(),stack:bytes.slice(sp-16,sp+4)};
  }
  for (const expected of [1,2]) assert.deepEqual(poll(0,expected),poll(1,expected));
  t.diagnostic(cases+' comparisons, '+hits+' fused tails');
});
