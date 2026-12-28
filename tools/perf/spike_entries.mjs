// Compare independently loaded baseline and paired or standalone builds, optionally
// replaying known direct intra-zone edges. The selected PCs come from tools.perf.spike_entries.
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

// Pinned guest conditions not exercised by a zero-or-base register seed.
// Keys include the intended destination. Only after the normal 8-seed pass
// can a missing edge request this input. Do not force the branch flags or PC.
const directed=new Map([
  // LEA ESI,[ECX+24] and LEA EBX,[EAX+8] wrap to null, never dereferenced.
  [0x461270,[0x4612ae,1,-24]], [0x48322a,[0x483334,0,-8]],
  [0x47d6ce,[0x47d6d3,0,1]], [0x47d6ff,[0x47d703,7,0]],
  [0x4ae440,[0x4ae4b5,3,0]], [0x4c0d63,[0x4c0d8d,3,0]],
  [0x4c0d8d,[0x4c0de6,5,0]], [0x4d12fe,[0x4d1303,0,-1]],
  [0x4d132a,[0x4d132f,0,-1]], [0x4d3732,[0x4d3736,7,0x9000040]],
  [0x4d3765,[0x4d3792,1,0]], [0x4d3769,[0x4d3792,2,0]],
  [0x66a2da,[0x66a32e,7,0]], [0x66a33b,[0x66a3d9,7,0]],
  // Compare against the guest's existing global without changing it.
  [0x4ae44b,[0x4ae4b5,6,'global']], [0x4ae61c,[0x4ae67a,6,'global']],
  [0x66a359,[0x66a371,7,'global']],
  // TEST AL,AL.
  ...[[0x65f7d1,0x65f7d5],[0x66974a,0x669759],[0x669755,0x669759],
      [0x669791,0x6697be],[0x66a2d2,0x66a32e],[0x66a2f0,0x66a32e],
      [0x66a333,0x66a3d9],[0x66a36d,0x66a3d9]].map(([pc,to])=>[pc,[to,0,1]]),
  [0x4d370b,[0x4d3716,'scratch',0x23]], [0x66979c,[0x6697be,'st0',1e100]],
  [0x4d3736,[0x4d373f,'scratch',6]], [0x66a37f,[0x66a385,'scratch',0x18]],
  [0x66a39f,[0x66a3a5,'scratch',0x18]], [0x96165a,[0x96166b,'scratch',0x9000004]],
]);

export function probe(w,run) {
  const base=0x9000000;
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const scratch=new Uint32Array(cpu.buffer,w.guest()+base-4096,3072);
  return (pc,k,budget=1)=>{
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
    if(k===8) {
      const [,reg,value]=directed.get(pc);
      scratch.fill(base);
      if(reg==='st0') {
        // FCOMP against a guest float. A finite double larger than any
        // finite float exercises the greater-than path without editing it.
        const state=new DataView(cpu.buffer,cpu.byteOffset,cpu.length);
        const top=state.getUint32(208,true)&7;
        state.setFloat64(72+top*8,value,true);
        state.setUint16(216,state.getUint16(216,true)&~(3<<(top*2)),true);
      } else if(reg==='scratch') {
        // Give EAX its own test object so ESI+4 remains a valid pointer.
        if(pc===0x96165a) scratch[1024+3]=value;
        else if(pc===0x4d370b || pc===0x4d3736) scratch[1024+1]=value;
        else { regs[0]=base+64; scratch[1024+17]=value; }
      } else regs[reg]=value==='global'
        ?new DataView(w.memory.buffer,w.guest()).getUint32(0xad51d4,true):value;
    }
    let reason;
    try { reason=run(budget); }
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

function paired(pc,k,budget,baseline,trial) {
  const ref=baseline(pc,k,budget),actual=trial(pc,k,budget);
  for(const field of Object.keys(ref))
    assert.deepEqual(actual[field],ref[field],`0x${pc.toString(16)} seed ${k} budget ${budget} mismatch: ${field}`);
  return ref;
}

function check(pcs,baseline,trial) {
  let complete=0,traps=0,other=0;
  const uncovered=[];
  for(const pc of pcs) {
    let covered=false;
    for(let k=0;k<8;k++) {
      const ref=paired(pc,k,1,baseline,trial);
      if(typeof ref.reason==='string') traps++;
      else if(ref.reason===0 && ref.last===pc) { complete++; covered=true; }
      else other++;
    }
    if(!covered) uncovered.push(pc);
  }
  return {entries:pcs.length,covered:pcs.length-uncovered.length,complete,traps,other,uncovered};
}

function twoBlocks(input,result,baseline,trial,branches) {
  const added=new Set(input.added),allowed=new Set([...input.added,...input.existing]);
  allowed.delete(copy);
  const uncovered=new Set([...result.added.uncovered,...result.existing.uncovered]);
  const sources=new Set(),seen=new Set();
  let complete=0,traps=0,other=0,skipped=0,edges=0;
  for(const [pc,...targets] of input.edges) {
    assert.ok(allowed.has(pc) && !sources.has(pc) && targets.length>0 && targets.length<=2);
    sources.add(pc);
    assert.ok(targets.every(t=>allowed.has(t) && pc>>>9===t>>>9 && (added.has(pc)||added.has(t))));
    edges+=targets.length;
    if([pc,...targets].some(t=>uncovered.has(t))) { skipped+=8; continue; }
    for(let k=0;k<8;k++) {
      const first=paired(pc,k,1,baseline,trial);
      if(first.reason!==0 || first.last!==pc || first.stop!==0) { skipped++; continue; }
      assert.ok(targets.includes(first.pc),`unexpected target at 0x${pc.toString(16)} seed ${k}`);
      const ref=paired(pc,k,2,baseline,trial);
      if(typeof ref.reason==='string') traps++;
      else if(ref.reason===0) {
        assert.equal(ref.last,first.pc,`replay changed edge at 0x${pc.toString(16)} seed ${k}`);
        seen.add(pc+':'+first.pc);
        complete++;
      } else other++;
    }
  }
  assert.ok(complete,'no two-block probes completed');
  const stats={sources:sources.size,edges,covered:seen.size,complete,traps,other,skipped};
  if(branches) {
    const extra={attempts:0,complete:0,traps:0,other:0,skipped:0};
    for(const [pc,...targets] of input.edges) {
      const to=directed.get(pc)?.[0];
      if(!targets.includes(to) || seen.has(pc+':'+to) ||
         [pc,...targets].some(t=>uncovered.has(t))) continue;
      extra.attempts++;
      const first=paired(pc,8,1,baseline,trial);
      if(first.reason!==0 || first.last!==pc || first.stop!==0) { extra.skipped++; continue; }
      assert.equal(first.pc,to,`directed target mismatch at 0x${pc.toString(16)}`);
      const ref=paired(pc,8,2,baseline,trial);
      if(typeof ref.reason==='string') extra.traps++;
      else if(ref.reason===0) {
        assert.equal(ref.last,to,`directed replay changed edge at 0x${pc.toString(16)}`);
        seen.add(pc+':'+to);
        extra.complete++;
      } else extra.other++;
    }
    stats.directed=extra;
    stats.totalCovered=seen.size;
    stats.missing=input.edges.flatMap(([pc,...targets])=>targets.filter(t=>!seen.has(pc+':'+t)).map(t=>[pc,t]));
  }
  return stats;
}

export function compare(input,base,candidate,branches=false) {
  assert.ok(!branches || input.edges,'--branches requires the --two inventory');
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
  if(input.edges) result.two=twoBlocks(input,result,baseline,trial,branches);
  return result;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const input=JSON.parse(readFileSync(0,'utf8'));
  console.log(JSON.stringify(compare(input,await load(process.argv[2]),await load(process.argv[3]),
    process.argv.includes('--branches'))));
}
