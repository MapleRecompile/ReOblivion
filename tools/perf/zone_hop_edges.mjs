// Two independent instances, no host callbacks, at most two guest blocks.
// Compare architected CPU state and a bounded scratch area, not all guest RAM.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';

const probes=JSON.parse(readFileSync(0,'utf8'));
const base=0x9000000, stack=base+4096;
function setup(w,fn){
  assert.equal(typeof fn,'function');
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),16);
  const memory=new Uint32Array(w.memory.buffer,w.guest()+base-4096,3072);
  function probe(pc,k){
    w.enter(pc);
    memory.fill(k&1?base:0);
    regs.fill(base,0,8);
    regs[4]=stack;
    regs[0]=k&2?0:base;
    regs[3]=k&4?1:base;
    for(let i=9;i<15;i++) regs[i]=(k>>((i-9)%3))&1;
    let reason;
    try {reason=fn(2)}
    catch(e){
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
    }
    return [reason,w.last(),w.pc(),w.stop_reason(),cpu,memory];
  }
  return probe;
}
const original=await load(process.argv[2]);
const candidate=await load(process.argv[3]);
const paired=typeof candidate.w.run_prefix==='function';
const a=setup(original.w,original.w.run),b=setup(candidate.w,paired?candidate.w.run_prefix:candidate.w.run);
assert.notEqual(original.hash,candidate.hash);
let complete=0,traps=0,other=0;
const covered=new Set();
for (const [pc,targets] of probes) for(let k=0;k<8;k++){
  const ref=a(pc,k),trial=b(pc,k);
  assert.deepEqual(trial,ref,'state mismatch at 0x'+pc.toString(16)+' seed '+k);
  if(typeof ref[0]==='string') traps++;
  else if(ref[0]===0 && targets.includes(ref[1])) {
    covered.add(pc+'-'+ref[1]);
    complete++;
  } else other++;
}
assert.equal(probes.length,1716);
assert.ok(covered.size>=1598,'cross-zone coverage decreased');
console.log(JSON.stringify({baseline:original.hash,candidate:candidate.hash,paired,sources:probes.length,
  eligible:probes.reduce((n,[,targets])=>n+targets.length,0),covered:covered.size,complete,traps,other}));
