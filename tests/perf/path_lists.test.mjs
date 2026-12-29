import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,sp,ret} from '../../tools/perf/scalar_batch.mjs';

const host=process.env.REOBLIVION_LIST_HOST,build=process.env.REOBLIVION_SCALAR_BUILD;
const lock=0xad5b00,obj=0x24101,node=0x26000;
const size=0x41cb60,filter=0x41e5c0;

test('locked list pair matches two ordinary turns at every tested boundary',
  {skip:!host || !build?'run tests.test_path_lists':false},async t=>{
  const setup=await fixture(host,build);
  async function scenario(on) {
    const {rt,w,put,cpu,regs,call,pc}=await setup(true);
    rt.lockBatch(true);
    rt.listsMode(on);
    call('InitializeCriticalSectionAndSpinCount',lock,0x31);
    call('EnterCriticalSection',lock);
    call('LeaveCriticalSection',lock);
    const hooks=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),4);
    const log=[];
    function check(entry,types,{flag=0,budget=65536,limit=2,watch=0,cycle=false,
                               at=sp+1,hit=true,visited=types.length,object=obj,head=node}={}) {
      if (watch) hooks[watch]=1;
      put(object+4,types.length?head:0);
      types.forEach((v,i)=>{
        put(head+16*i+4,v);
        put(head+16*i+8,i+1<types.length?head+16*(i+1):cycle?head:0);
      });
      regs.set([0xabcdef01,object,0xcafebeef,0x01020304,at,0x55,0x87654321,0x76543210,entry]);
      put(at,ret);put(at+4,flag);
      if (limit===3) {
        // Resume through the actual wrapper RET and a third scheduled call.
        put(at,pc('GetCurrentThreadId'));
        put(at+(entry===filter?8:4),ret);
      }
      const before=rt.listsTotal(),progress={};
      const result=rt.pollBatch(limit,budget,progress);
      const delta=rt.listsTotal().map((n,i)=>n-before[i]);
      const label=JSON.stringify({entry,types,flag,budget,limit,watch,cycle,at,object,head});
      assert.deepEqual(delta,on && hit?[+(entry===size),+(entry===filter),visited]:[0,0,0],label);
      if (limit===3) {
        assert.equal(progress.count,3,label);
        assert.equal(regs[8],ret,label);
      }
      const {calls,threads}=rt.stats();
      log.push({label,cpu:cpu.slice(),last:w.last(),stop:w.stop_reason(),calls,threads,
        result,progress,stack:rt.guest.slice(at-32,at+12),mirror:rt.guest.slice(lock,lock+24)});
      if (watch) hooks[watch]=0;
      if (rt.view.getUint32(lock+8,true)) call('LeaveCriticalSection',lock);
    }
    for (const entry of [size,filter]) {
      check(entry,[],{budget:4});
      check(entry,[],{budget:3,hit:false});
      check(entry,[18],{limit:1,hit:false});
      check(entry,[18],{limit:3});
      for (const watch of [1,2,3]) check(entry,[18],{watch,hit:false});
      for (const count of [1,2,16,64,65])
        check(entry,Array(count).fill(18),{hit:count<=64});
      check(entry,[18],{cycle:true,budget:300,hit:false});
      const cost=entry===size?6:9;
      check(entry,[18],{budget:cost});
      check(entry,[18],{budget:cost-1,hit:false});
      check(entry,[18],{head:w.capacity()-12});
      check(entry,[18],{object:w.capacity()-8});
      check(entry,[18],{head:65535,hit:false});
      check(entry,[18],{object:65535,hit:false});
      check(entry,[18],{at:w.capacity()-8});
      call('EnterCriticalSection',lock);
      check(entry,[18],{at:sp});
    }
    for (const value of [0,17,19,85,86,255]) check(filter,[value]);
    check(filter,[0x1b,18],{flag:1});
    check(filter,[0x1b,18],{visited:1});
    check(filter,[18,19,18],{visited:2});
    check(filter,[18,86],{budget:11});
    check(filter,[18,86],{budget:10,hit:false});
    // The live guest jump table may route to another legitimate continuation.
    put(0x41e68c,0x41e61f);
    check(filter,[18],{hit:false});
    return log;
  }
  const before=await scenario(false),after=await scenario(true);
  for (let i=0;i<before.length;i++) assert.deepEqual(after[i],before[i],before[i].label);
  t.diagnostic(before.length+' guest comparisons');
});
