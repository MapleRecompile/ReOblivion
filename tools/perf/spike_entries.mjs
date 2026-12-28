// Compare independently loaded store and paired spike builds, never following
// the next guest PC. The selected PCs come from tools.perf.spike_entries.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {pathToFileURL} from 'node:url';
import {load} from './trial_wasm.mjs';

function probe(w,run) {
  const base=0x9000000;
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const scratch=new Uint32Array(cpu.buffer,w.guest()+base-4096,3072);
  return (pc,k)=>{
    w.enter(pc);
    scratch.fill(k&1?base:0);
    regs.fill(base,0,8);
    regs[0]=k&2?0:base;
    regs[3]=k&4?1:base;
    regs[4]=base+4096+k;
    for(let i=9;i<15;i++) regs[i]=(k>>((i-9)%3))&1;
    let reason;
    try { reason=run(1); }
    catch(error) {
      if(!(error instanceof WebAssembly.RuntimeError)) throw error;
      reason=error.message;
    }
    return {reason,last:w.last(),pc:w.pc(),stop:w.stop_reason(),cpu,scratch};
  };
}

function check(pcs,baseline,trial) {
  let complete=0,traps=0,other=0;
  const uncovered=[];
  for(const pc of pcs) {
    let covered=false;
    for(let k=0;k<8;k++) {
      const ref=baseline(pc,k),actual=trial(pc,k);
      for(const field of Object.keys(ref))
        assert.deepEqual(actual[field],ref[field],`0x${pc.toString(16)} seed ${k} mismatch: ${field}`);
      if(typeof ref.reason==='string') traps++;
      else if(ref.reason===0 && ref.last===pc) { complete++; covered=true; }
      else other++;
    }
    if(!covered) uncovered.push(pc);
  }
  return {entries:pcs.length,covered:pcs.length-uncovered.length,complete,traps,other,uncovered};
}

export function compare(input,base,candidate) {
  const {added,existing,excluded,minimum}=input;
  const all=[...added,...existing,...excluded];
  assert.ok(added.length && all.every(pc=>Number.isInteger(pc) && pc>=0x401000 && pc<0x1000000));
  assert.equal(new Set(all).size,all.length);
  assert.equal(input.baseline,base.hash);
  assert.notEqual(candidate.hash,base.hash);
  assert.notEqual(candidate.w.memory.buffer,base.w.memory.buffer);
  assert.equal(typeof candidate.w.run_prefix,'function');
  const baseline=probe(base.w,base.w.run);
  const trial=probe(candidate.w,candidate.w.run_prefix);
  const result={baseline:base.hash,candidate:candidate.hash,minimum,excluded,
    added:check(added,baseline,trial),existing:check(existing,baseline,trial)};
  assert.ok(result.added.covered,'no selected PC reached its budget exit');
  return result;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const input=JSON.parse(readFileSync(0,'utf8'));
  console.log(JSON.stringify(compare(input,await load(process.argv[2]),await load(process.argv[3]))));
}
