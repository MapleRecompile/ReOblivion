// Compare all bounded hot blocks and report every mismatch before exiting.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {isDeepStrictEqual} from 'node:util';
import {pathToFileURL} from 'node:url';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';

// Synthetic near-zero registers and negative displacements can wrap into
// the module bytes just before guest zero. Compare their changes, then
// restore them and the guest null page, so stale writes do not affect
// subsequent synthetic inputs.
export function guarded(prefix,step) {
  const saved=prefix.slice();
  return (pc,k)=>{
    try {
      const result=step(pc,k);
      const changes=[];
      for(let i=0;i<prefix.length;i++) if(prefix[i]!==saved[i]) changes.push([i,prefix[i]]);
      return {...result,changes};
    } finally {
      prefix.set(saved);
    }
  };
}

function instance(w,run) {
  const step=probe(w,run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  return guarded(prefix,step);
}

export function measure(pcs,a,b) {
  const errors=[];
  let complete=0,traps=0,other=0,wrapped=0,nullPage=0;
  for(const pc of pcs) for(let k=0;k<8;k++) {
    const ref=a(pc,k),trial=b(pc,k);
    const diff=Object.keys(ref).filter(key=>!isDeepStrictEqual(ref[key],trial[key]));
    if(ref.changes.some(([i])=>i<64)) wrapped++;
    if(ref.changes.some(([i])=>i>=64)) nullPage++;
    if(diff.length) errors.push([pc.toString(16),k,diff]);
    else if(typeof ref.reason==='string') traps++;
    else if(ref.reason===0 && ref.last===pc) complete++;
    else other++;
  }
  return {entries:pcs.length,complete,traps,other,wrapped,nullPage,errors};
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const {baseline,added,excluded}=JSON.parse(readFileSync(0,'utf8'));
  const base=await load(process.argv[2]),candidate=await load(process.argv[3]);
  assert.equal(base.hash,baseline);
  assert.notEqual(base.w.memory.buffer,candidate.w.memory.buffer);
  assert.equal(added.length+excluded.length,9042);
  assert.equal(new Set([...added,...excluded]).size,9042);
  const a=instance(base.w,base.w.run);
  const b=instance(candidate.w,candidate.w.run_prefix??candidate.w.run);
  const result=measure(added,a,b);
  console.log(JSON.stringify({baseline,candidate:candidate.hash,excluded:excluded.length,...result}));
  if(result.errors.length) process.exitCode=1;
}
