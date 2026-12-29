// Compare one charged entry at a time. Shuffle the held-out frequencies,
// omitting unknown edges and blocks that can write to guest memory.
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {fixedTrials,load} from './trial_wasm.mjs';

const args=process.argv.slice(2);
const fixed=args.length!==0;
if(fixed) assert.ok(args.length===3 && ['dynamic','direct'].includes(args[0]));
const [mode='rank',baseline='build/fps-cold-spike/candidate',candidate='build/fps-rank-dispatch/candidate']=args;
const {inventory,selected,total}=JSON.parse(execFileSync('.venv/bin/python',['-B','-c',String.raw`
from collections import Counter,defaultdict
import contextlib,io,json,re,sys
from tools.perf.virtual_calls import PROFILE,DIGEST,sha
from tools.perf.walk_cpu import graph
from tools.analyze.pe import ROOT
assert sha(PROFILE)==DIGEST
counts=Counter()
mode=sys.argv[1]
selected=[]
if mode=='rank':
    for group in json.loads(PROFILE.read_bytes())["edges"].values():
        for _,pc,_,n in group:
            if pc and n: counts[pc]+=n
else:
    from tools.perf.entry_hash import workloads
    with contextlib.redirect_stdout(io.StringIO()):
        slots,edges,bypass,direct=workloads(64)
    selected=sorted(slots.values())
    groups=[direct] if mode=='direct' else edges.values()
    for group in groups:
        for src,pc,_,n in group:
            if pc and n and pc>>9!=src>>9 and (mode=='direct' or (src,pc) not in bypass):
                counts[pc]+=n
    assert counts.total()==(87847 if mode=='direct' else 149774)
source=ROOT/'generated/post'
files=defaultdict(list)
for pc,row in graph(source,set(counts)).items():files[row['unit']].append((pc,row))
result=[]
for unit,entries in files.items():
    lines=(source/unit).read_text().splitlines()
    for pc,row in entries:
        start=row['line']
        body='\n'.join(lines[start:lines.index('}',start)])
        helpers=set(re.findall(r'\b(\w+)\(',body))
        if helpers-{'rd32','rd8','rd16','parity8','recomp_jump','recomp_return'}:continue
        if 'c->xmm' in body or 'c->st' in body:continue
        result.append([pc,counts[pc]])
print(json.dumps(dict(inventory=sorted(result),selected=selected,total=counts.total())))
`,mode]));
const ref=await load(baseline);
const trial=await load(candidate);
assert.equal(ref.hash,fixed?'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d':'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
if(fixed) assert.ok(Object.values(fixedTrials).includes(trial.hash),'unreviewed fixed driver');
else assert.equal(trial.hash,'f24bd45530ded5e0a12d0608de35cba0891887bb72f682ec86f5d78b0904732a');
const seed=0x9000000;
function prepare({w}) {
  const regs=new Uint32Array(w.memory.buffer,w.regs(),16);
  w.initialize_sections();
  w.bind_imports();
  w.enter(inventory[0][0]);
  new Uint32Array(w.memory.buffer,w.guest()+seed-4096,3072).fill(seed);
  const {run}=w;
  return pc=>{
    regs[0]=regs[1]=regs[2]=regs[3]=regs[5]=regs[6]=regs[7]=seed;
    regs[4]=seed+4096;
    regs[8]=pc;
    regs[9]=regs[10]=regs[11]=regs[12]=regs[13]=regs[14]=regs[15]=0;
    if(run(1)!==0) throw Error('unexpected stop at '+pc.toString(16));
    return regs[8];
  };
}
const tests=[prepare(ref),prepare(trial)];
const pcs=[];
let trapped=0,hits=0;
for(const [pc,n] of inventory) {
  const check=tests.map(step=>{
    try { return step(pc); }
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      return e.message;
    }
  });
  assert.equal(check[0],check[1]);
  if(typeof check[0]==='string') { trapped++; continue; }
  if(selected.includes(pc)) hits+=n;
  for(let i=0;i<n;i++) pcs.push(pc);
}
let state=1729;
for(let i=pcs.length-1;i>0;i--) {
  state=(Math.imul(1664525,state)+1013904223)>>>0;
  const j=Math.floor(state/2**32*(i+1));
  [pcs[i],pcs[j]]=[pcs[j],pcs[i]];
}
function time(step) {
  let checksum=0;
  const start=process.threadCpuUsage();
  for(let i=0;i<pcs.length;i++) checksum=(checksum+step(pcs[i]))|0;
  const {user,system}=process.threadCpuUsage(start);
  return {checksum,ns:(user+system)*1000/pcs.length};
}
const pairs=[];
for(let i=-10;i<24;i++) {
  const pair=[];
  for(const j of (i%2?[1,0]:[0,1])) pair[j]=time(tests[j]);
  assert.equal(pair[0].checksum,pair[1].checksum);
  if(i>=0) pairs.push(pair.map(r=>r.ns));
}
const median=xs=>{
  xs.sort((a,b)=>a-b);
  return (xs[11]+xs[12])/2;
};
console.log(JSON.stringify({baseline:ref.hash,candidate:trial.hash,
  ...(fixed?{mode,hits,total}:{}),
  entries:inventory.length-trapped,trapped,visits:pcs.length,pairs:pairs.length,
  baselineNs:median(pairs.map(r=>r[0])),candidateNs:median(pairs.map(r=>r[1])),
  savedNs:median(pairs.map(([x,y])=>x-y)),fasterPairs:pairs.filter(([x,y])=>y<x).length}));
