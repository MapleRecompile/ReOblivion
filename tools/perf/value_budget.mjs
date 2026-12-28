// Exercise actual one-block RETs across hot hits, holes inside known zones
// and cold pages. Both paths execute in the same private Wasm.
import {readFile,readdir} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const [directory,source,order='AB']=process.argv.slice(2);
assert.ok(['AB','BA'].includes(order));
const bytes=await readFile(join(directory,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(directory,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();

const regions=await readFile(join(source,'regions.cpp'),'utf8');
const known=new Set([...regions.matchAll(/void hot_([a-f0-9]{8})\(/g)].map(m=>parseInt(m[1],16)));
const zones=new Set([...known].map(pc=>pc>>>9));
function returns(src) {
  const ret=/void (?:fn|hot)_([a-f0-9]{8})\(X86 \*RECOMP_CTX c\) \{\n    c->eip = rd32\(c->r\[4\]\); c->r\[4\] \+= 4u; recomp_return\(c\); return;/g;
  return [...src.matchAll(ret)].map(m=>parseInt(m[1],16));
}
const hot=returns(regions),hole=[],cold=[];
for (const name of (await readdir(join(source,'src'))).sort()) {
  if (!name.endsWith('.cpp')) continue;
  for (const pc of returns(await readFile(join(source,'src',name),'utf8'))) {
    if (known.has(pc)) continue;
    const list=zones.has(pc>>>9)?hole:cold;
    if (list.length<12) list.push(pc);
  }
  if (hole.length===12 && cold.length===12) break;
}
assert.ok(hot.length>=12 && cold.length===12 && hole.length===12);
const mixed=hole.flatMap((pc,i)=>[hot[i],pc,cold[i]]);
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
const sp=0x9000100,count=65536;
const stack=new Uint32Array(guest.buffer,guest.byteOffset+sp,count);
const run={A:w.run,B:w.run_prefix};
let checks=0;
function init(pcs,n,target) {
  w.enter(pcs[0]);
  const sentinel=guest.getUint32(regs[4],true);
  regs[4]=sp;
  for (let i=0;i<n;i++) stack[i]=pcs[(i+1)%pcs.length];
  stack[n-1]=target??sentinel;
}
function state(pcs,key,budgets,target) {
  init(pcs,pcs.length,target);
  return budgets.map(n=>[run[key](n),w.pc(),w.last(),w.stop_reason(),cpu.slice(),stack.slice(0,pcs.length)]);
}
const results={};
for (const [name,pcs] of Object.entries({hot,hole,cold,mixed})) {
  for (const [target,reason] of [[undefined,1],[w.dynamic_base(),2],[0x401001,3],[0x30000,4]]) {
    for (let i=0;i<=pcs.length;i++) {
      const budgets=[i,pcs.length-i,1];
      const baseline=state(pcs,'A',budgets,target);
      assert.deepEqual(state(pcs,'B',budgets,target),baseline);
      assert.equal(baseline[1][0],0);
      assert.equal(baseline[1][2],pcs.at(-1));
      assert.equal(baseline[2][0],reason);
      checks+=3;
    }
  }
  const baseline=state(pcs,'A',[0xffffffff]);
  assert.equal(baseline[0][0],1);
  assert.deepEqual(state(pcs,'B',[0xffffffff]),baseline);
  checks++;

  const times={A:[],B:[]};
  for (let i=-6;i<21;i++) for (const key of i%2?order:[...order].reverse()) {
    init(pcs,count);
    const start=performance.now();
    const status=run[key](count);
    const elapsed=performance.now()-start;
    assert.equal(status,0);
    assert.equal(regs[4],sp+4*count);
    assert.equal(w.last(),pcs[(count-1)%pcs.length]);
    if (i>=0) times[key].push(elapsed);
  }
  results[name]={pcs:pcs.length,zones:new Set(pcs.map(pc=>pc>>>9)).size,
    ms:['A','B'].map(k=>+times[k].sort((a,b)=>a-b)[10].toFixed(6))};
}
console.log(JSON.stringify({hash,order,checks,count,results}));
