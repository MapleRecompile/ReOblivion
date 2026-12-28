// Compare independently loaded baseline and paired or standalone builds, never following
// the next guest PC. The selected PCs come from tools.perf.spike_entries.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {pathToFileURL} from 'node:url';
import {load} from './trial_wasm.mjs';

// The selector pins this block by body hash. Its final nine dwords are
// copied from a constant address and cannot alias this synthetic stack.
const copy=0x72f872;
export function verifyCopy(read,regs,base,k) {
  const obj=base+(k>>1),delta=k&1?-4:4;
  assert.equal(regs[0],obj+0x170);
  assert.equal(regs[1],0);
  assert.equal(regs[4],base+4096+k);
  assert.equal(regs[6],0xad0b10+9*delta);
  assert.equal(regs[7],base);
  assert.equal(regs[15],k&1);
  for(let i=0;i<9;i++)
    assert.equal(read(obj+0x14c+i*delta),read(0xad0b10+i*delta));
  for(let i=0;i<3;i++)
    assert.equal(read(obj+0x170+i*4),read(0xb482d0+i*4));
}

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
    if(pc===copy) {
      regs[1]=9;
      regs[6]=base+(k>>1);
      regs[15]=k&1;
    }
    let reason;
    try { reason=run(1); }
    catch(error) {
      if(!(error instanceof WebAssembly.RuntimeError)) throw error;
      reason=error.message;
    }
    if(pc===copy) {
      assert.equal(reason,0);
      assert.equal(w.last(),copy);
      assert.equal(w.pc(),0x72f8a6);
      const guest=new DataView(w.memory.buffer,w.guest());
      verifyCopy(addr=>guest.getUint32(addr,true),regs,base,k);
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
  const entry=candidate.w.run_prefix?'run_prefix':'run';
  assert.equal(typeof candidate.w[entry],'function');
  const baseline=probe(base.w,base.w.run);
  const trial=probe(candidate.w,candidate.w[entry]);
  const result={baseline:base.hash,candidate:candidate.hash,entry,minimum,excluded,
    boundedCopies:added.includes(copy)||existing.includes(copy)?8:0,
    added:check(added,baseline,trial),existing:check(existing,baseline,trial)};
  assert.ok(result.added.covered,'no selected PC reached its budget exit');
  return result;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const input=JSON.parse(readFileSync(0,'utf8'));
  console.log(JSON.stringify(compare(input,await load(process.argv[2]),await load(process.argv[3]))));
}
