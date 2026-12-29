// Isolate two consecutive guest imports in the same prepared lock helper.
// Host launch is supplied by path_lists.py, which checks both build digests.
import assert from 'node:assert/strict';
import {fixture,sp,ret} from './scalar_batch.mjs';

const [host,build]=process.argv.slice(2);
const setup=await fixture(host,build);
const {rt,put,regs,call}=await setup(true);
const lock=0xad5b00,obj=0x24101,head=0x26000,iterations=50000;
rt.lockBatch(true);
call('InitializeCriticalSectionAndSpinCount',lock,0x31);
call('EnterCriticalSection',lock);
call('LeaveCriticalSection',lock);
const progress={};
const median=rows=>rows.slice().sort((a,b)=>a-b)[rows.length>>1];

for(const entry of [0x41cb60,0x41e5c0]) for(const nodes of [0,1,4,16,64]) {
  put(obj+4,nodes?head:0);
  for(let i=0;i<nodes;i++) {
    put(head+16*i+4,18);
    put(head+16*i+8,i+1===nodes?0:head+16*(i+1));
  }
  function measure(on,n) {
    rt.listsMode(on);
    const before=rt.listsTotal(),locks=rt.lockCount(),start=process.cpuUsage();
    let steps=0;
    for(let i=0;i<n;i++) {
      regs[1]=obj;
      regs[4]=sp;
      regs[8]=entry;
      put(sp,ret);
      put(sp+4,0);
      rt.pollBatch(2,65536,progress);
      steps+=progress.count;
    }
    const elapsed=process.cpuUsage(start);
    assert.equal(steps,2*n);
    assert.equal(rt.lockCount()-locks,2*n);
    const hits=on?n:0;
    assert.deepEqual(rt.listsTotal().map((v,i)=>v-before[i]),
      [entry===0x41cb60?hits:0,entry===0x41e5c0?hits:0,nodes*hits]);
    assert.equal(rt.view.getUint32(lock+8,true),0);
    return (elapsed.user+elapsed.system)*1000/n;
  }
  const a=[],b=[],saved=[];
  for(let i=0;i<14;i++) {
    const first=measure(!!(i&1),iterations),second=measure(!(i&1),iterations);
    if(i<3) continue;
    a.push(i&1?second:first);
    b.push(i&1?first:second);
    saved.push(a.at(-1)-b.at(-1));
  }
  console.log(JSON.stringify({entry:entry.toString(16),nodes,iterations,groups:saved.length,
    beforeNs:median(a),afterNs:median(b),savedNs:median(saved),faster:saved.filter(n=>n>0).length}));
}
