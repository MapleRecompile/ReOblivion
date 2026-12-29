// Audit CPU state at the first trapping load or store after a direct link.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const [baseline,candidate]=process.argv.slice(2);
const a=await load(baseline),b=await load(candidate);
assert.equal(a.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
const base=0x9000000,invalid=0x50000000;
function instance(w) {
  w.initialize_sections();
  w.bind_imports();
  const bytes=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(w.memory.buffer,w.regs(),16);
  const scratch=new Uint8Array(w.memory.buffer,w.guest()+base,8192);
  return (pc,seed,adjust,budget)=>{
    w.enter(pc);
    scratch.fill(0x55);
    r.fill(base,0,8);
    r[4]=base+4096;
    for(let i=9;i<=14;i++) r[i]=(seed>>(i-9))&1;
    Object.assign(r,adjust);
    const top=w.__stack_pointer?.value;
    let reason;
    try { reason=w.run(budget); }
    catch(e) {
      assert.ok(e instanceof WebAssembly.RuntimeError);
      assert.match(e.message,/out of bounds/i);
      reason='trap';
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    return {reason,pc:w.pc(),last:w.last(),stop:w.stop_reason(),cpu:bytes,scratch};
  };
}
const left=instance(a.w),right=instance(b.w);
let traps=0,checks=0;
for(let seed=0;seed<8;seed++) {
  const bad=invalid+seed;
  for(const [pc,next,regs] of [
    [0x41d197,0x41d19b,{0:bad}],            // object + 12
    [0x41d197,0x41d19b,{4:bad}],            // RET after a successful read
    [0x41d197,0x41d19f,{0:0,4:bad}],        // RET after a zero result
    [0x46129d,0x4612a1,{0:bad}],
    [0x46129d,0x4612a7,{0:0,6:bad}],
    [0x47d6ff,0x47d6b0,{7:bad}],
    [0x47d6ce,0x47d6d3,{0:1,4:bad}],        // CALL writes its return address
    [0x66a33b,0x66a343,{6:bad}],
  ]) for(const budget of [1,2]) {
    const ref=left(pc,seed,regs,budget),trial=right(pc,seed,regs,budget);
    const tag=pc.toString(16)+' -> '+next.toString(16)+' seed '+seed+' budget '+budget;
    assert.equal(ref.reason,budget===1?0:'trap',tag);
    assert.equal(ref.last,budget===1?pc:next,tag);
    if(budget===1) assert.equal(ref.pc,next,tag);
    for(const key of Object.keys(ref)) assert.deepEqual(trial[key],ref[key],tag+' '+key);
    if(ref.reason==='trap') traps++;
    checks++;
  }
}
console.log(JSON.stringify({baseline:a.hash,candidate:b.hash,checks,traps}));
