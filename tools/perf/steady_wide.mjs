// Run genuine register-only blocks with synthetic registers. A second step
// is safe only after checking the baseline's observed PC is also eligible.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const [base,dir,source,report]=process.argv.slice(2);
assert.ok(report,'provide baseline build, wide build, generated wide source, and selection report');
const extra=new Set(JSON.parse(await readFile(report)).selection.added.map(Number));
const src=await readFile(join(source,'regions.cpp'),'utf8');
const safe=new Set(),all=new Set();
for (const [,pc,body] of src.matchAll(/void hot_([a-f0-9]{8})\(X86 \*RECOMP_CTX c\) \{([\s\S]*?)\n\}/g)) {
  const va=parseInt(pc,16);
  all.add(va);
  if ([...body.matchAll(/\b(\w+)\(/g)].every(([,s])=>s==='recomp_jump'||s==='parity8')) safe.add(va);
}
assert.ok([...extra].every(pc=>all.has(pc)));
const zones=[...new Set([...all].map(n=>n>>>9))].sort((a,b)=>a-b);
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  return (pc,seed,n)=>{
    w.enter(pc);
    regs.fill(seed,0,8);
    assert.equal(w.run(n),0);
    return [w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu];
  };
}
const baseline=await load(base),trial=await load(dir);
let singles=0,doubles=0,wide=0;
for (const pc of safe) for (const seed of [0,1,0x7fffffff,0xffffffff]) {
  const a=baseline(pc,seed,1);
  if (extra.has(pc)) {
    assert.deepEqual(trial(pc,seed,1),a);
    singles++;
    if (zones.indexOf(pc>>>9)>=255) wide++;
  }
  const next=a[0];
  if (!safe.has(next) || (next>>>9)!==(pc>>>9) || (!extra.has(pc)&&!extra.has(next))) continue;
  assert.deepEqual(trial(pc,seed,2),baseline(pc,seed,2));
  doubles++;
}
assert.ok(wide && doubles);
console.log(JSON.stringify({singles,doubles,wide,eligible:[...safe].filter(pc=>extra.has(pc)).length}));
