import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,sp,word,lock} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH;
const build=process.env.REOBLIVION_SCALAR_BUILD;
const enter=['EnterCriticalSection',lock],leave=['LeaveCriticalSection',lock];
const id=['GetCurrentThreadId'],tls=i=>['TlsGetValue',i];
const options={skip:!root || !build?'run tools.perf.scalar_callbacks with a real build':false};

test('switch callbacks across nested locks, aliasing, unseen TLS slots and invalid frames',options,async()=>{
  const setup=await fixture(root,build);
  async function scenario(fast) {
    const {rt,prepare,put,call,cpu,w}=await setup(fast);
    const teb=rt.locals.teb(1),snapshots=[];
    let mode=true;
    function run(seq,{stack=sp,fail,stamp}={}) {
      prepare(seq,stack);
      stamp?.();
      const progress={};
      const invoke=()=>rt.pollBatch(seq.length,65536,progress,mode);
      if (fail) assert.throws(invoke,fail);
      else assert.equal(invoke().handled,true);
      const {calls,threads}=rt.stats();
      snapshots.push({cpu:cpu.slice(),calls,threads,turns:progress.count,stop:w.stop_reason(),site:w.last(),
        stack:rt.guest.slice(sp,sp+128),words:rt.guest.slice(lock,word+32),error:rt.view.getUint32(teb+52,true)});
    }
    call('InitializeCriticalSectionAndSpinCount',lock,0x80000031);
    run([enter,enter,tls(0xffffffff)]);
    mode=false;
    run([leave,leave]);
    mode=true;
    run([enter,leave,leave],{fail:/non-owner/});
    run([enter,leave],{stack:sp+3});
    run([id,enter],{stamp:()=>put(sp+12,123),fail:/return PC/});
    run([id,['EnterCriticalSection',lock+1]],{fail:/critical section address/});
    run([enter],{stack:lock-4});
    assert.equal(rt.view.getUint32(lock,true),0);
    run([leave]);
    call('DeleteCriticalSection',lock);
    run([enter],{fail:/unknown critical section/});
    call('InitializeCriticalSection',lock);
    run([enter,leave]);
    for (let i=0;i<=64;i++) assert.equal(call('TlsAlloc'),i);
    for (const i of [0,63,64]) {
      call('TlsSetValue',i,0xf1234567);
      run([tls(i)]);
      assert.equal(rt.registers[0],0xf1234567);
      call('TlsFree',i);
      run([tls(i)]);
      assert.equal(rt.view.getUint32(teb+52,true),87);
    }
    run([tls(1)],{stack:teb+48});
    if (fast) assert.ok(rt.callbackCounts().every(n=>n>0));
    return snapshots;
  }
  assert.deepEqual(await scenario(true),await scenario(false));
});
