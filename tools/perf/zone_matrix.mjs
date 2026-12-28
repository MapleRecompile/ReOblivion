// Compare complete CPU images (including empty x87 slots) and overlapping outputs.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
const dir=process.argv[2];
const bytes=await readFile(join(dir,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
const view=new DataView(w.memory.buffer,w.regs(),cpu.length);
const base=0x9000000,mat=base+128,vec=base+256,sp=base+384,out=base+512;
const end=w.memory.buffer.byteLength-w.guest();
const data=new Uint8Array(w.memory.buffer,w.guest()+base,640);
const guest=new DataView(w.memory.buffer,w.guest());
const put=(a,x)=>guest.setUint32(a,x,true);
const pcs=[0x7170c0,0x717120];
const seeds=[0,0x80000000,0x7f7fffff,1,0x3f800001,0x3effffff,0xff7fffff,
  0x7fc00001,0x7f800001,0xff800000,0x7f800000];
function init(pc,cw,top,seed,dest,m,v,s) {
  w.enter(pc);
  cpu.fill(0x35,72,218);
  view.setUint32(208,top,true);
  view.setUint16(212,cw,true);
  view.setUint16(214,0x4000,true);
  data.fill(0x15);
  for (let i=0;i<9;i++) put(mat+i*4,((0x3fffffff-12345*i)^((i&1)<<31))>>>0);
  for (let i=0;i<3;i++) put(vec+i*4,0x40234789+i);
  put(mat+4*(top%8),seed);
  put(vec+8,0x7f7fffff);
  put(sp,pc);
  put(sp+4,dest);
  put(sp+8,v);
  put(sp+12,m);
  regs[4]=s;
  regs[1]=m;
}
function run(fn,args) {
  init(...args);
  assert.equal(fn(0),0);
  let status;
  try {status=fn(1)} catch(e){
    assert.ok(e instanceof WebAssembly.RuntimeError);
    status=e.message;
  }
  return [status,w.pc(),w.last(),w.stop_reason(),cpu.slice(),data.slice()];
}
let checks=0;
function check(...args) {
  const expected=run(w.run,args);
  assert.deepEqual(run(w.run_prefix,args),expected,'transform '+args.join(','));
  checks++;
}
for (const pc of pcs) {
  for (let top=0;top<8;top++) for(let mode=0;mode<16;mode++)
    for(const seed of seeds) for (const dest of [out,mat,mat+3,vec,sp,sp+4])
      check(pc,(mode<<8)|63,top,seed,dest,mat,vec,sp);
  for (const a of [base+129,mat,0xffff,end,end-3,0xffffffff]) {
    check(pc,0x37f,0,1,out,a,vec,sp);
    check(pc,0x37f,0,1,out,mat,a,sp);
    check(pc,0x37f,0,1,out,mat,vec,a);
  }
  check(pc,0x37f,0,1,end,mat,vec,sp);
  // Random finite mantissas and exponents, including overflow and
  // underflow after precision-control rounding. Keep all inputs local.
  let bits=31337;
  function random() {
    bits=(Math.imul(bits,1664525)+1013904223)>>>0;
    return bits;
  }
  for (let i=0;i<4096;i++) {
    const words=Array.from({length:12},()=>random()&0xff7fffff);
    const mode=random()>>>28,top=random()>>>29;
    const dest=[out,mat,mat+1,vec,sp,sp+4][i%6];
    const states=[w.run,w.run_prefix].map(fn=>{
      init(pc,(mode<<8)|63,top,1,dest,mat,vec,sp);
      words.forEach((v,j)=>put(j<9?mat+j*4:vec+(j-9)*4,v));
      return [fn(1),w.pc(),w.last(),cpu.slice(),data.slice()];
    });
    assert.deepEqual(states[0],states[1]);
    checks++;
  }
}
// Exercise transfer back to a translated RET, a host import and bad PCs.
// Test each possible cut of the combined two-block budget.
for (const pc of pcs) for (const target of [0x401027,w.dynamic_base(),0x401001,0x30000]) {
  for (let n=0;n<=2;n++) {
    const states=[w.run,w.run_prefix].map(fn=>{
      init(pc,0x37f,0,1,out,mat,vec,sp);
      put(sp,target);
      return [n,2-n].map(budget=>[fn(budget),w.pc(),w.last(),w.stop_reason(),cpu.slice(),data.slice()]);
    });
    assert.deepEqual(states[0],states[1]);
    checks++;
  }
}

// The placements below were checked against recomp_store_hooks in this
// specific module. Only touch control data in this disposable instance.
let hooks=0;
if (hash==='81406a61ef30bb229f02ff02eb7407c877b4c29270cf27b63c14a2a6128918c0') {
  const ctrl=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),8);
  for (const pc of pcs) for (const watch of [0,1]) for (const dirty of [0,1]) {
    const states=[w.run,w.run_prefix].map(fn=>{
      init(pc,0x37f,0,1,out,mat,vec,sp);
      ctrl.set([out+5,watch,dirty,0,out,12,0xffffffff,0]);
      // wrf32 updates dirty spans but never calls the integer watch trap.
      const code=fn(1);
      assert.equal(code,0);
      if (dirty) assert.deepEqual(Array.from(ctrl.slice(6)),[out,out+12]);
      const state=[code,w.pc(),w.last(),cpu.slice(),data.slice(),ctrl.slice()];
      ctrl.fill(0);
      return state;
    });
    assert.deepEqual(states[0],states[1]);
    hooks++;
  }
}
console.log(JSON.stringify({hash,checks,hooks}));

if (w.caller_count) {
  // Positive and negative controls for the independent coverage build.
  for (const [index,pc] of pcs.entries()) for (const finite of [true,false]) {
    const counts=()=>[0,1,2,3].map(i=>w.caller_count(i));
    const expected=counts();
    init(pc,0x37f,4,finite?0x3f800000:0x7fc00001,out,mat,vec,sp);
    assert.equal(w.run_prefix(0),0);
    assert.deepEqual(counts(),expected);
    assert.equal(w.run_prefix(1),0);
    expected[index+(finite?0:2)]++;
    assert.deepEqual(counts(),expected);
  }
}

const bench={};
for (const pc of pcs) {
  const n=65536,times=[[],[]];
  const versions=[w.run,w.run_prefix];
  const samples=[];
  for (let round=-6;round<21;round++) for (const side of round%2?[0,1]:[1,0]) {
    init(pc,0x37f,0,0x3f800000,out,mat,vec,sp);
    put(vec+8,0x403d47ab);
    const fn=versions[side];
    let status=0;
    const start=performance.now();
    for (let i=0;i<n;i++) {
      regs[4]=sp;
      regs[8]=pc;
      status|=fn(1);
    }
    const ms=performance.now()-start;
    assert.equal(status,0);
    assert.equal(w.last(),pc);
    assert.equal(w.pc(),pc);
    if (round>=0) times[side].push(ms);
    if (round===20) samples[side]=[cpu.slice(),data.slice()];
  }
  assert.deepEqual(...samples);
  bench[pc.toString(16)]=times.map(set=>set.sort((a,b)=>a-b)[10]);
}
console.log(JSON.stringify(bench));
