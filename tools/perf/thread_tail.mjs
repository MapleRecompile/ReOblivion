// Isolate the return path after GetCurrentThreadId. Keep the same entry
// setup and exactly two charged guest blocks in both arms.
import assert from 'node:assert/strict';
import {fixture,sp,ret} from './scalar_batch.mjs';

const create=await fixture('.',process.argv[2]);
const {w,regs,put}=await create(false);
const obj=0x24000,entry=0x4529b2,n=200000;
w.enter(entry);
put(sp,0x1234);
put(sp+4,0x5678);
put(sp+8,ret);
put(obj+24,0x40000);

function sample(on,same) {
  const before=w.thread_tail_count(0);
  w.thread_tail_select(on);
  const start=process.cpuUsage();
  let sum=0;
  for (let i=0;i<n;i++) {
    regs[0]=1;
    regs[4]=sp;
    regs[6]=obj;
    regs[7]=same?1:2;
    regs[8]=entry;
    w.run(2);
    sum+=regs[0];
  }
  const {user,system}=process.cpuUsage(start);
  assert.equal(w.thread_tail_count(0)-before,on*n);
  assert.equal(sum,same?0:n);
  assert.deepEqual([...regs.slice(4,9)],[sp+12,0,0x5678,0x1234,ret]);
  assert.equal(w.last(),same?0x4529b6:0x4529be);
  return (user+system)*1000/n;
}

const median=rows=>rows.slice().sort((a,b)=>a-b)[rows.length>>1];
for (const same of [true,false]) {
  const base=[],trial=[],saved=[];
  for (let i=0;i<18;i++) {
    const a=sample(i&1,same),b=sample(1-(i&1),same);
    if (i<3) continue;
    base.push(i&1?b:a);
    trial.push(i&1?a:b);
    saved.push((i&1?b-a:a-b));
  }
  console.log(JSON.stringify({same,iterations:n,pairs:saved.length,baseNs:median(base),
    trialNs:median(trial),savedNs:median(saved),faster:saved.filter(x=>x>0).length}));
}
