// python -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs [baseline] candidate
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {pathToFileURL} from 'node:url';
import {isDeepStrictEqual} from 'node:util';
import {guarded,measure} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';

const defaults='build/fps-refscan-late/candidate';
const engine='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
const stack=JSON.parse(readFileSync(new URL('./dispatch_builds.json',import.meta.url)))['stack-single'];
const copy=0x72f872;
const hex=x=>'0x'+(x>>>0).toString(16);

function edges({baseline,added,existing,excluded}) {
  assert.equal(baseline,stack,'expected original stack-single arena inventory');
  // Pin the full REP screen, including which 49 entries must remain excluded.
  const encoded=JSON.stringify({baseline,added,existing,excluded});
  assert.equal(createHash('sha256').update(encoded).digest('hex'),
    '178015b13c3fee480a3ce10061cb6ffa2e879c2460c2f83d17584b24eb8caa3c','changed arena inventory');
  const script=`
import sys,json
from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.walk_cpu import graph
src=ROOT/'generated/post'
require(sha(src/'source-map.json')=='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778','wrong source map')
rows=graph(src,set(json.load(sys.stdin)))
result=[]
for pc,row in rows.items():
    n={'branch':2,'jump':1,'fallthrough':1}.get(row['exit'])
    if n and len(row['targets'])==n:
        result.append([pc,*[int(t,16)+0x400000 for t in row['targets']]])
print(json.dumps(result))
`;
  return JSON.parse(execFileSync('.venv/bin/python',['-B','-c',script],{input:JSON.stringify(added)}));
}

export function plan(added,links) {
  // All paths must fit the remaining depth. No indirect transfers or
  // calls before the last step. COPY is only safe with probe's own seed.
  const result={1:added};
  let allowed=new Set(added.filter(pc=>pc!==copy));
  for(let depth=2;depth<=8;depth++) {
    allowed=new Set(links.filter(([pc,...to])=>allowed.has(pc) && to.length &&
      to.every(t=>allowed.has(t))).map(([pc])=>pc));
    if(depth===2 || depth===4 || depth===8) result[depth]=[...allowed].sort((a,b)=>a-b);
  }
  return result;
}

const fields='eax ecx edx ebx esp ebp esi edi eip cf zf sf of pf af df'.split(' ');
function differences(a,b,base,names) {
  const changes=[];
  for(let i=0;i<a.length;i++) if(a[i]!==b[i]) {
    changes.push([names?.[i]??hex(base+i*4),hex(a[i]),hex(b[i])]);
  }
  return changes;
}

function details(a,b) {
  const words=v=>new Uint32Array(v.buffer,v.byteOffset,v.byteLength/4);
  const changes={};
  for(const key of Object.keys(a)) {
    if(isDeepStrictEqual(a[key],b[key])) continue;
    if(key==='cpu') changes.cpu=differences(words(a.cpu),words(b.cpu),0,fields);
    else if(key==='scratch') changes.scratch=differences(a.scratch,b.scratch,0x9000000-4096);
    else changes[key]=[a[key],b[key]];
  }
  return changes;
}

export function compare(pcs,budget,a,b) {
  let ref,other=0;
  const mismatches=[];
  const result=measure(pcs,(pc,k)=>(ref=a(pc,k,budget)),(pc,k)=>{
    const trial=b(pc,k,budget);
    if(!isDeepStrictEqual(ref,trial))
      mismatches.push({pc:hex(pc),seed:k,reason:ref.reason,last:hex(ref.last),changes:details(ref,trial)});
    else if(typeof ref.reason!=='string' && ref.reason!==0) other++;
    return trial;
  });
  assert.equal(mismatches.length,result.errors.length);
  // arena_entries counts last===entry only. Multi-step budgets usually
  // finish at a different address, and loops may return to the entry.
  const {entries,wrapped,nullPage,traps}=result;
  const checks=entries*8;
  return {budget,entries,checks,complete:checks-traps-other-mismatches.length,
    traps,other,wrapped,nullPage,mismatches};
}

function layout(w) {
  assert.equal(w.run_prefix,undefined,'single-entry engine required');
  return {bytes:w.memory.buffer.byteLength,guest:w.guest(),capacity:w.capacity(),
    regs:w.regs(),cpuBytes:w.cpu_bytes(),last:w.last_address(),stop:w.stop_address(),
    modules:w.module_table(),dynamic:w.dynamic_base()};
}

function instance(w) {
  const step=probe(w,w.run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  let blocks;
  const run=guarded(prefix,(pc,k)=>step(pc,k,blocks));
  return (pc,k,budget)=>{blocks=budget;return run(pc,k);};
}

export function guestDiff(a,b) {
  assert.equal(a.length,b.length);
  const errors=[];
  for(let i=0;i<a.length;i+=65536) {
    const left=a.subarray(i,i+65536),right=b.subarray(i,i+65536);
    if(left.equals(right)) continue;
    const j=left.findIndex((byte,index)=>byte!==right[index]);
    errors.push([hex(i+j),left[j],right[j]]);
  }
  return errors;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const args=process.argv.slice(2);
  assert.ok(args.length===1 || args.length===2,'expected [baseline] candidate');
  const input=JSON.parse(readFileSync(0,'utf8'));
  const groups=plan(input.added,edges(input));
  const base=await load(args.length===2?args[0]:defaults);
  assert.equal(base.hash,engine,'expected refscan-late baseline');
  const trial=await load(args.at(-1));
  assert.notEqual(trial.w.memory.buffer,base.w.memory.buffer);
  const summary={baseline:base.hash,candidate:trial.hash,layout:layout(base.w),
    candidateLayout:layout(trial.w),excluded:input.excluded.length};
  if(!isDeepStrictEqual(summary.layout,summary.candidateLayout)) {
    summary.error='incompatible layouts, skipped execution';
    process.exitCode=1;
  } else {
    const a=instance(base.w),b=instance(trial.w);
    summary.results=Object.entries(groups).map(([n,pcs])=>compare(pcs,Number(n),a,b));
    const guest=w=>Buffer.from(w.memory.buffer,w.guest(),w.capacity());
    summary.finalGuestFirstDiffPerPage=guestDiff(guest(base.w),guest(trial.w));
    if(summary.results.some(r=>r.mismatches.length || !r.complete) ||
       summary.finalGuestFirstDiffPerPage.length) process.exitCode=1;
  }
  console.log(JSON.stringify(summary));
}
