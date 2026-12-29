// Short paired CPU measurements. Every transition uses the actual translated
// RET and validated imports. The workload does not model intervening gameplay.
import assert from 'node:assert/strict';
import {fixture,word,lock,ret} from './scalar_batch.mjs';
const [base,fast,build]=process.argv.slice(2);
const reverse=process.argv.includes('--reverse'),contexts=[];
for (const host of reverse?[fast,base]:[base,fast]) {
  const ctx=await (await fixture(host,build))(true);
  ctx.rt.lockBatch(true);
  ctx.call('InitializeCriticalSection',lock);
  ctx.call('CreateThread',0,0,0x475d30,0,4,0);
  contexts[Number(host===fast)]=ctx;
}
const pair=[['EnterCriticalSection',lock],['LeaveCriticalSection',lock]];
const refs=[['InterlockedIncrement',word],['InterlockedDecrement',word]];
const mixed=[...refs,...refs,...pair,['GetCurrentThreadId'],...refs,...pair];
const median=xs=>xs.sort((a,b)=>a-b)[xs.length>>1];
for (const [name,seq] of Object.entries({mixed,pair,refs})) {
  const samples=[];
  const run=contexts.map(({rt,prepare,regs,start})=>{
    const calls=seq.length*8192;
    const locks=seq.filter(([name])=>name.endsWith('CriticalSection')).length*8192;
    const {top}=prepare(Array(8192).fill(seq).flat()),progress={};
    return ()=>{
      start();
      const before=rt.lockCount();
      const now=process.threadCpuUsage();
      for(let i=0;i<calls;) {
        const result=rt.pollBatch(Math.min(calls-i,2048),65536,progress);
        if (!result.handled) throw Error('unexpected stop');
        i+=progress.count;
      }
      const {user,system}=process.threadCpuUsage(now);
      // Only the first acquisition per instance may require a cold fill.
      const hits=rt.lockCount()-before;
      assert.ok(hits===locks || (!before && hits===locks-1));
      assert.equal(regs[4],top);
      assert.equal(regs[8],ret);
      assert.equal(rt.view.getUint32(word,true),0);
      assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
      return (user+system)*1000/calls;
    };
  });
  for(let i=-12;i<31;i++){
    const [a,b]=(i%2!==0)!==reverse?[run[0](),run[1]()]:[run[1](),run[0]()].reverse();
    if(i>=0) samples.push([a,b]);
  }
  const saved=samples.map(([a,b])=>a-b);
  console.log({name,baseNs:median(samples.map(s=>s[0])),fastNs:median(samples.map(s=>s[1])),
               savedNs:median(saved),wins:saved.filter(x=>x>0).length});
  assert.deepEqual(contexts[0].rt.stats().calls,contexts[1].rt.stats().calls);
}
