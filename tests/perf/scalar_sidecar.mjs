import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,sp,word,ret,lock} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH;
const build=process.env.REOBLIVION_SCALAR_BUILD;
const inc=['InterlockedIncrement',word],dec=['InterlockedDecrement',word];
const id=['GetCurrentThreadId'],error=['GetLastError'];
const set=['SetLastError',0xffffffff];
const options={skip:!root || !build?'run tools.perf.scalar_sidecar with a real build':false};

test('account exact prefixes at JS exceptions, wrapping counters, TEB aliasing and detachment',options,async()=>{
  const setup=await fixture(root,build);
  async function scenario(fast) {
    const {rt,prepare,put,call,cpu,w}=await setup(fast);
    if (fast) assert.equal(rt.sidecarActive,true);
    const teb=rt.locals.teb(1),snapshots=[];
    function run(seq,{stack=sp,fail,stamp,limit=seq.length}={}) {
      prepare(seq,stack);
      stamp?.();
      const progress={};
      const invoke=()=>rt.pollBatch(limit,65536,progress);
      if (fail) assert.throws(invoke,fail);
      else assert.equal(invoke().handled,true);
      const {calls,threads}=rt.stats();
      snapshots.push({cpu:cpu.slice(),calls,threads,turns:progress.count,stop:w.stop_reason(),site:w.last(),
        stack:rt.guest.slice(sp,sp+1024),words:rt.guest.slice(lock,sp),teb:rt.guest.slice(teb,teb+128)});
      return progress.count;
    }
    call('CreateThread',0,0,0x475d30,0,4,0);
    put(word,0xffffffff);
    run([inc,id,dec,error,set]);
    run([set,error],{stack:teb+48});
    run([inc,['EnterCriticalSection',lock]],{fail:/unknown critical section/});
    assert.equal(run(Array(40).fill(id)),24);
    run([inc,['InterlockedIncrement',0xfffffffc]],{fail:/interlocked/});
    run([dec,id],{stamp:()=>put(sp+16,65535),fail:/return PC/});
    run([set,error],{stack:sp+3});
    run([['InterlockedDecrement',sp+8],id]);
    assert.equal(rt.view.getUint32(sp+4,true),ret);
    rt.locals.detach(1);
    run([id],{fail:/unknown guest thread/});
    return snapshots;
  }
  assert.deepEqual(await scenario(true),await scenario(false));
});
