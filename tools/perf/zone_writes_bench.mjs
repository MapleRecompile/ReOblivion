// Time only the isolated absolute-store block. Real frame times are
// measured separately after restarting the browser and loading the save.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
const {hash,w}=await load(process.argv[2]);
assert.equal(hash,'f1f124dc498ac85bcfa8ca7218c8af102140807bb557190839d67c83177a5a6f');
const sp=0x9000100,pc=0x87eacd,ret=0x6d22f1;
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
w.initialize_sections();
w.bind_imports();
w.enter(pc);
mem.setUint32(sp,ret,true);
for(let i=0;i<4;i++) {
  mem.setUint32(0xacf820+4*i,0x10600571+i,true);
  mem.setUint32(0xb526c8+4*i,0x30210077+i,true);
}
const count=131072;
function measure(run) {
  const begin=process.threadCpuUsage();
  for (let i=0;i<count;i++) {
    regs[4]=sp;
    regs[8]=pc;
    if(run(1)!==0 || regs[8]!==ret || regs[4]!==sp+4) throw Error('unexpected return');
  }
  const {user,system}=process.threadCpuUsage(begin);
  assert.equal(mem.getUint32(0xb522a8,true),0x10600573);
  assert.equal(mem.getUint32(0xb523a0,true),0x30210077);
  return (user+system)*1000/count;
}
const samples=[[],[]],ratios=[];
for(let i=-4;i<17;i++) {
  const reverse=!!(i&1) !== process.argv.includes('--reverse');
  const row=reverse?[measure(w.run_prefix),measure(w.run)].reverse():[measure(w.run),measure(w.run_prefix)];
  if (i<0) continue;
  for(let j=0;j<2;j++) samples[j].push(row[j]);
  ratios.push(row[1]/row[0]);
}
const median=a=>a.sort((a,b)=>a-b)[a.length>>1];
console.log(JSON.stringify({count,ns:samples.map(median),ratio:median(ratios)}));
