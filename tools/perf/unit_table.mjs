// Use deterministic, dispersed single-block RETs. Every entry runs the
// original function. Supply a baseline directory for standalone modules.
import {readFile,readdir} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const [directory,source,order='AB',baseline]=process.argv.slice(2);
assert.ok(['AB','BA'].includes(order));
const sp=0x9000000,count=65536;
async function load(dir) {
  const binary=await readFile(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(binary).digest('hex');
  assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  w.initialize_sections();
  w.bind_imports();
  const stack=new Uint32Array(w.memory.buffer,w.guest()+sp,count);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  return {w,hash,stack,cpu,regs};
}
const trial=await load(directory);
const reference=baseline?await load(baseline):trial;
if (baseline) {
  assert.deepEqual(Object.keys(trial.w).sort(),Object.keys(reference.w).sort());
  assert.equal(trial.w.run_prefix,undefined);
}
const {hash,stack}=trial;
const versions={A:reference,B:trial};
const calls={A:reference.w.run,B:baseline?trial.w.run:trial.w.run_prefix};
const pcs=new Set(JSON.parse(await readFile(join(source,'manifest.json'))).sceneRegions.map(Number));
const groups=new Set([...pcs].map(pc=>pc>>>9));
const hot=[],hole=[],cold=[];
for (const name of (await readdir(join(source,'src'))).sort()) {
  if (!name.endsWith('.cpp')) continue;
  const src=await readFile(join(source,'src',name),'utf8');
  const ret=/void fn_([a-f0-9]{8})\(X86 \*RECOMP_CTX c\) \{\n    c->eip = rd32\(c->r\[4\]\); c->r\[4\] \+= 4u; recomp_return\(c\); return;/g;
  for(const [,v] of src.matchAll(ret)) {
    const pc=parseInt(v,16);
    (pcs.has(pc)?hot:groups.has(pc>>>9)?hole:cold).push(pc);
  }
}
let seed=991;
function shuffle(list) {
  assert.ok(list.length);
  for (let i=list.length-1;i>0;i--) {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    const j=seed%(i+1);
    [list[i],list[j]]=[list[j],list[i]];
  }
}
const results={};
for(const [key,list] of Object.entries({hot,hole,cold})) {
  shuffle(list);
  const n=list.length;
  assert.ok(n<count);
  for(let i=0;i<count;i++) stack[i]=list[(i+1)%n];
  if (baseline) reference.stack.set(stack);
  function begin({w,regs}) {
    w.enter(list[0]);
    regs[4]=sp;
  }
  begin(reference);
  const saved=[];
  for(let i=0;i<n;i++) {
    assert.equal(calls.A(1),0);
    assert.equal(reference.w.last(),list[i]);
    saved.push(reference.cpu.slice());
  }
  begin(trial);
  for(let i=0;i<n;i++) {
    assert.equal(calls.B(1),0);
    assert.equal(trial.w.last(),list[i]);
    assert.deepEqual(trial.cpu,saved[i]);
  }
  const times={A:[],B:[]};
  for(let i=-6;i<21;i++) for(const label of i%2?order:[...order].reverse()) {
    const {w,regs}=versions[label];
    begin(versions[label]);
    const start=performance.now();
    const status=calls[label](count);
    const ms=performance.now()-start;
    assert.equal(status,0);
    assert.equal(regs[4],sp+4*count);
    assert.equal(w.pc(),list[count%n]);
    if(i>=0) times[label].push(ms);
  }
  results[key]={pcs:n,zones:new Set(list.map(pc=>pc>>>9)).size,
    ms:['A','B'].map(k=>+times[k].sort((a,b)=>a-b)[10].toFixed(6))};
}
console.log(JSON.stringify({hash,baseline:baseline?reference.hash:undefined,order,count,results}));
