// Exercise changed entries on two independent Wasm memories with a one-block
// budget. Keep workloads with REP out of synthetic register tests.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';

const pcs=JSON.parse(readFileSync(0,'utf8'));
assert.equal(new Set(pcs).size,1628);
const base=0x9000000;
function probe(w,run) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),16);
  const scratch=new Uint32Array(w.memory.buffer,w.guest()+base-4096,3072);
  return (pc,k,isolated=false)=>{
    w.enter(pc);
    scratch.fill(k&1?base:0);
    if(isolated) {
      // 723e00 follows [ECX+24] and then reads [EDX+76] after
      // the push group. Force a reproducible final-load fault.
      scratch[1024+6]=base+128;
      scratch[1024+32]=0x70000000;
    }
    regs.fill(base,0,8);
    regs[0]=(k&2)?0:base;
    regs[3]=(k&4)?1:base;
    regs[4]=base+4096+k;
    for(let i=9;i<15;i++) regs[i]=(k>>((i-9)%3))&1;
    let reason;
    try {reason=run(1)}
    catch(e){
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
    }
    return [reason,w.last(),w.pc(),w.stop_reason(),cpu,scratch];
  };
}

const original=await load(process.argv[2]),candidate=await load(process.argv[3]);
assert.notEqual(original.hash,candidate.hash);
const baseline=probe(original.w,original.w.run);
const trial=probe(candidate.w,candidate.w.run_prefix??candidate.w.run);
let complete=0,traps=0,other=0;
const covered=new Set();
for(const pc of pcs) for(let k=0;k<8;k++){
  const ref=baseline(pc,k),actual=trial(pc,k);
  assert.deepEqual(actual,ref,'stack state at '+pc.toString(16)+' seed '+k);
  if(typeof ref[0]==='string') traps++;
  else if(ref[0]===0 && ref[1]===pc) {
    complete++;
    covered.add(pc);
  } else other++;
}
assert.equal(covered.size,1624);
assert.ok(pcs.includes(0x723e00));
for(let k=0;k<8;k++) {
  const ref=baseline(0x723e00,k,true),actual=trial(0x723e00,k,true);
  assert.match(ref[0],/out of bounds/);
  assert.deepEqual(actual,ref,'late stack fault differs at offset '+k);
}
console.log(JSON.stringify({baseline:original.hash,candidate:candidate.hash,entries:pcs.length,
  covered:covered.size,complete,traps,other,isolated:8}));
