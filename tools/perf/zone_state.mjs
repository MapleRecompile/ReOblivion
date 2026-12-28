// A = run_prefix (trial), B = unmodified run. Compare every budget
// split before measuring the complete paths on the same compiled module.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';

const [directory,source]=process.argv.slice(2);
const bytes=await readFile(join(directory,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(directory,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const put=(a,v)=>view.setUint32(a,v,true);
const base=0x9000000,sp=base+0x1100;
const data=new Uint8Array(view.buffer,view.byteOffset+base,0x1200);
const lookup=0x6dff70,loop=0x6d8100,compare=0x6e0080;
function snapshot(status) {
  assert.equal(status,0);
  return [w.last(),w.pc(),w.stop_reason(),w.flags(),cpu.slice(),data.slice()];
}
function begin(pc) {
  w.enter(pc);
  data.fill(0);
  regs[1]=regs[5]=base;
  regs[4]=sp;
  regs[7]=0xf3;
  put(sp,pc);
  put(0xae7180,2);
}
let splits=0;
for (const [pc,n,setup] of [
  [lookup,5,()=>{}],[lookup,2,()=>put(0xae7180,8)],
  [lookup,2,()=>put(sp+12,1)],[lookup,3,()=>put(sp+16,1)],
  [loop,24,()=>{}],[loop,2,()=>put(base+0x5c,1)],
  [compare,2,()=>{}],[compare,1,()=>put(base+0xfa0,1)]
]) {
  for (let budget=1;budget<=n;budget++) {
    begin(pc);setup();
    const expected=snapshot(w.run(budget));
    begin(pc);setup();
    assert.deepEqual(snapshot(w.run_prefix(budget)),expected);
    splits++;
  }
}

// Only execute register-only bodies with synthetic register data.
const src=await readFile(join(source,'regions.cpp'),'utf8');
const safe=new Set();
for (const [,pc,body] of src.matchAll(/void hot_([a-f0-9]{8})\(X86 \*RECOMP_CTX c\) \{([\s\S]*?)\n\}/g))
  if ([...body.matchAll(/\b(\w+)\(/g)].every(([,s])=>s==='recomp_jump'||s==='parity8'))
    safe.add(parseInt(pc,16));
assert.ok(safe.size);
function execute(pc,seed,n,run) {
  w.enter(pc);
  regs.fill(seed,0,8);
  return snapshot(run(n));
}
let registerOnly=0;
for (const pc of safe) for (const seed of [0,1,0x7fffffff,0xffffffff]) {
  const expected=execute(pc,seed,1,w.run);
  assert.deepEqual(execute(pc,seed,1,w.run_prefix),expected);
  registerOnly++;
  if (safe.has(expected[1])) {
    assert.deepEqual(execute(pc,seed,2,w.run_prefix),execute(pc,seed,2,w.run));
    registerOnly++;
  }
}

const results={};
for (const [pc,length,stride] of [[lookup,5,20],[compare,2,12],[loop,24,0]]) {
  const n=stride?65536:16384;
  const times={A:[],B:[]};
  for (let round=-6;round<21;round++) for (const tag of round%2?'AB':'BA') {
    const run=tag==='A'?w.run_prefix:w.run;
    begin(pc);
    if (stride) {
      const words=new Uint32Array(view.buffer,view.byteOffset+sp,n*stride/4);
      words.fill(0);
      for (let j=0;j<words.length;j+=stride/4) words[j]=pc;
    }
    const start=performance.now();
    let status=0;
    if (stride) status=run(n*length);
    else for (let i=0;i<n;i++) {
      regs[8]=pc;regs[6]=0;regs[7]=0xf3;
      status|=run(length);
    }
    const ms=performance.now()-start;
    assert.equal(status,0);
    assert.equal(regs[8],stride?pc:0x6d813b);
    assert.equal(regs[4],sp+n*stride);
    if (round>=0) times[tag].push(ms);
  }
  const median=arr=>arr.toSorted((a,b)=>a-b)[10];
  const A=median(times.A),B=median(times.B);
  results[pc.toString(16)]={n,length,A,B,savedNsPerBlock:(B-A)*1e6/n/length};
}
console.log(JSON.stringify({hash,splits,registerOnly,results}));
