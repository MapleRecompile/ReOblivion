// python -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs [--route | --object-chain | --fixed | --stores] [baseline] candidate
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {pathToFileURL} from 'node:url';
import {isDeepStrictEqual} from 'node:util';
import {guarded,measure} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';
import {fixedTrials,load} from './trial_wasm.mjs';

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
  const last=new Uint32Array(w.memory.buffer,w.last_address(),1);
  const stop=new Uint32Array(w.memory.buffer,w.stop_address(),1);
  let prior;
  const step=probe(w,n=>{
    // Simulate re-entry after a host poll. Early exits preserve last but
    // must overwrite stop even if the budget is already exhausted.
    if(prior) {last[0]=prior;stop[0]=2;}
    return w.run(n);
  });
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  let blocks;
  const run=guarded(prefix,(pc,k)=>step(pc,k,blocks));
  return (pc,k,budget,previous)=>{blocks=budget;prior=previous;return run(pc,k);};
}

// Pinned to the reference layout. The only decoded instructions here are
// single bounded blocks. Never follow the CALL, RET or JMP destinations.
export function routeCases() {
  const returned=1,host=2,unmapped=3,invalid=4;
  const rows=[
    [0,invalid],[0xffffffff,invalid],
    [0x1ffff,invalid],[0x20000,returned],[0x20001,invalid],
    [0x3fffff,invalid],[0x400000,unmapped],[0x400fff,unmapped],
    [0x401000,0],[0x401001,unmapped],
    [0x7088f0,0,0x708952],
    // The new slot index ends at 0x974e00, the original range at 0x975000.
    [0x974c62,0],[0x974dfb,0,0x96059d],[0x974dff,unmapped],
    [0x974e00,unmapped],[0x974e01,unmapped],[0x974e1b,0,0x96059d],
    [0x974ffc,0,0x96059d],[0x974fff,unmapped],[0x975000,unmapped],
    [0x975001,unmapped],[0x975023,0,0x96059d],
    [0x9dd94b,0,0],[0x9dd94c,unmapped],
    [0xb58fff,unmapped],[0xb59000,invalid],
  ];
  for(const [start,end] of [[0xc00000,0xc00e30],[0xce0000,0xcf0000]]) {
    rows.push([start-16,invalid],[start-1,invalid],[start,host],[start+1,invalid],
      [start+16,host],[end-16,host],[end-1,invalid],[end,invalid],[end+1,invalid]);
  }
  return rows;
}

export function routeChecks(w,a,b,fixed=false) {
  assert.equal(w.dynamic_base(),0xce0000);
  const prior=0x6e2710;
  let checks=0;
  function check(pc,n,status,next) {
    const key=hex(pc)+' budget '+n;
    const expected=a(pc,0,n,prior);
    const reason=n?status:0;
    assert.equal(expected.reason,reason,key);
    assert.equal(expected.stop,reason,key);
    assert.equal(expected.last,n && (reason===0 || reason===3)?pc:prior,key);
    // CALL/JMP through two imports bound at initialization.
    if(n && (pc===0x401000 || pc===0x974c62))
      assert.ok(expected.pc>=0xc00000 && expected.pc<0xc00e30 && !(expected.pc&15),key);
    else assert.equal(expected.pc>>>0,n?(next??pc):pc,key);
    assert.deepEqual(b(pc,0,n,prior),expected,key);
  }
  if(fixed) {
    assert.equal(w.route_count,undefined);
    assert.equal(w.route_select,undefined);
    for(const [pc,status,next] of routeCases()) for(const n of [0,1]) {
      check(pc,n,status,next);
      checks++;
    }
    return checks;
  }
  check(0x20000,1,1);
  assert.equal(w.route_count(),0,'route must default off');
  w.route_select(1);
  for(const [pc,status,next] of routeCases()) for(const n of [0,1]) {
    check(pc,n,status,next);
    assert.equal(w.route_count(),++checks,'expected a count for every enabled run');
  }
  w.route_select(0);
  check(0x401001,1,3);
  assert.equal(w.route_count(),checks,'disabled route changed counter');
  w.route_select(1);
  return checks;
}

// These three REP blocks are omitted by the general inventory. Each sets
// its own constant count and runs for exactly one block, never its callee.
function fixedCopies(base,trial,excluded) {
  assert.ok(Object.values(fixedTrials).includes(trial.hash),'unreviewed fixed driver');
  const pcs=[0x532438,0x532455,0x7305d3];
  assert.ok(pcs.every(pc=>excluded.includes(pc)));
  function run(w,pc,k) {
    const start=0x9000000;
    const cpu=Buffer.from(w.memory.buffer,w.regs(),w.cpu_bytes());
    const r=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
    const buf=Buffer.from(w.memory.buffer,w.guest()+start,8192);
    const off=k&7,df=k>>3,sp=4096+off,out=2048+off;
    w.enter(pc);
    for(let i=0;i<buf.length;i++) buf[i]=(i*13+(i>>5)+k)&255;
    r.fill(start,0,8);
    r[0]+=256+off;
    r[3]+=512+off;
    r[4]+=sp;
    r[5]+=1024+off;
    r[15]=df;
    buf.writeUInt32LE(start+out,sp+0x5c);
    buf.writeUInt32LE(start+out,sp+0x84);
    buf.writeFloatLE(2,512+off+0x30);
    const src=pc===0x532455?sp+0x4c:256+off;
    const dst=pc===0x532438?sp+0x4c:out;
    const count=pc===0x532455?13:9;
    const shift=df?-4*(count-1):0;
    const bytes=(p)=>buf.subarray(p+shift,p+shift+count*4);
    assert.ok(!bytes(src).equals(bytes(dst)));
    assert.equal(w.run(1),0);
    assert.equal(w.last(),pc);
    // The second block computes three source floats before copying.
    assert.ok(bytes(src).equals(bytes(dst)),hex(pc)+' failed to copy');
    return {cpu,buf,next:w.pc(),stop:w.stop_reason()};
  }
  for(const pc of pcs) for(let k=0;k<16;k++)
    assert.ok(isDeepStrictEqual(run(base.w,pc,k),run(trial.w,pc,k)),hex(pc)+' seed '+k);
  return {pcs,budget:1,checks:pcs.length*16};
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
  const copies=args.includes('--fixed-copies');
  if(copies) args[args.indexOf('--fixed-copies')]='--fixed';
  const fixed=args.includes('--fixed');
  const object=args.includes('--object-chain');
  if(object) args[args.indexOf('--object-chain')]='--route';
  const route=args.includes('--route');
  const stores=args.includes('--stores');
  if(stores) args.splice(args.indexOf('--stores'),1);
  else if(fixed || route) args.splice(args.indexOf(fixed?'--fixed':'--route'),1);
  assert.ok(((!object && args.length===1) || args.length===2) && !args.some(x=>x.startsWith('--')),
            'expected [--route | --object-chain | --fixed | --stores] followed by [baseline] candidate (--object-chain requires both builds)');
  const input=JSON.parse(readFileSync(0,'utf8'));
  const groups=plan(input.added,edges(input));
  const base=await load(args.length===2?args[0]:defaults);
  assert.equal(base.hash,object?'f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314':engine,'unexpected baseline');
  const trial=await load(args.at(-1));
  if(object) assert.equal(trial.hash,'2efa4d6e403809ba20615e6a9aa1018c9f51a0df8ef455c819caa2d6f75cada0');
  assert.notEqual(trial.w.memory.buffer,base.w.memory.buffer);
  const summary={baseline:base.hash,candidate:trial.hash,layout:layout(base.w),
    candidateLayout:layout(trial.w),excluded:input.excluded.length};
  if(!isDeepStrictEqual(summary.layout,summary.candidateLayout)) {
    summary.error='incompatible layouts, skipped execution';
    process.exitCode=1;
  } else {
    const a=instance(base.w),b=instance(trial.w);
    if(route || fixed) summary.routeChecks=routeChecks(trial.w,a,b,fixed);
    if(stores) {
      assert.equal(trial.w.store_count(),0);
      trial.w.store_select(1);
    }
    summary.results=Object.entries(groups).map(([n,pcs])=>compare(pcs,Number(n),a,b));
    if(stores) {
      summary.storeCount=trial.w.store_count()>>>0;
      assert.equal(summary.storeCount,summary.results.reduce((n,r)=>n+r.checks,0));
    }
    if(route) {
      summary.routeCount=trial.w.route_count();
      assert.equal(summary.routeCount,summary.results.reduce((n,r)=>n+r.checks,summary.routeChecks));
    }
    if(copies) summary.fixedCopies=fixedCopies(base,trial,input.excluded);
    const guest=w=>Buffer.from(w.memory.buffer,w.guest(),w.capacity());
    summary.finalGuestFirstDiffPerPage=guestDiff(guest(base.w),guest(trial.w));
    if(summary.results.some(r=>r.mismatches.length || !r.complete) ||
       summary.finalGuestFirstDiffPerPage.length) process.exitCode=1;
  }
  console.log(JSON.stringify(summary));
}
