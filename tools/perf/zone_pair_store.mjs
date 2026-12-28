// Compare full hot entries through the paired module or two ordinary builds.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const base=0x9000000,left=base+512,right=base+1024,out=base+1536,sp=base+2304;
const pcs=[0x4b5f50,0x5323ce,0x6c6580,0x717040,0x7595c0,0x773950,0x7a9120,0x87194d,0x8af1cd,0x8b84fd];
const selected=[0x6c6580,0x717040,0x87194d];
function context(w) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const state=new DataView(cpu.buffer,cpu.byteOffset,cpu.length);
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,17);
  const guest=new DataView(w.memory.buffer,w.guest());
  const data=new Uint8Array(guest.buffer,guest.byteOffset+base,3072);
  const end=w.memory.buffer.byteLength-w.guest();
  const put=(a,v)=>guest.setUint32(a,v,true);
  const words=new Uint32Array(data.buffer,data.byteOffset,data.length/4);
  function init({pc,mode=3,top=0,x=0x3f400001,dst=out,src=left,target=pc}) {
    w.enter(pc);
    cpu.fill(0x55,72,218);
    state.setUint32(208,top,true);
    state.setUint16(212,(mode<<8)|63,true);
    state.setUint16(214,0x4000,true);
    words.fill(left);
    regs.fill(left,0,8);
    regs[4]=sp;
    if (pc===0x6c6580 || pc===0x717040) {
      regs[1]=src;
      put(sp,target);
      put(sp+4,dst);
      put(sp+8,pc===0x717040?x:src);
      put(sp+12,right);
      put(sp+16,x);
      for (let i=0;i<12;i++) put(left+4*i,i%3===0?x:i%3===1?0x3f400001:x^0x80000000);
    }
    if(pc===0x87194d) for(let i=0;i<12;i++) put(sp+0x88+4*i,i%2?x:0x3f400001);
  }
  return {w,cpu,data,regs,init,end};
}

const {hash,w}=await load(process.argv[2]);
const first=context(w);
const {init,cpu,data,end}=first;
const dir=process.argv[3];
const other=dir && dir!=='--hooks-only'?await load(dir):undefined;
const second=other?context(other.w):first;
if (other) {
  assert.notEqual(hash,other.hash);
  assert.equal(w.dynamic_base(),other.w.dynamic_base());
  assert.equal(w.cpu_bytes(),other.w.cpu_bytes());
  assert.equal(first.end,second.end);
}
const versions=[w.run,other?other.w.run:w.run_prefix];
assert.equal(typeof versions[1],'function');
const contexts=[first,second];

// llvm-objdump of recomp_store_hooks for this build places the watch
// base at 1080994624 and the first dirty descriptor 16 bytes later.
let hooks=0;
if (!other && hash==='740fac6b6dfc9e303fa687ea8611dd4aaf34dea4dbe5bffbb18e0dcc0b71f19c') {
  assert.equal(w.guest()+w.capacity(),1080994624);
  const ctrl=new Uint32Array(w.memory.buffer,1080994624,20);
  for (const pc of selected) for(const watch of [0,1]) for(const dirty of [0,1]) {
    const sides=[w.run,w.run_prefix].map(fn=>{
      init({pc});
      const address=pc===0x87194d?sp+0xe4:out+5;
      ctrl.set([address,watch,dirty,0,base,data.length,0xffffffff,0]);
      let code;
      try {code=fn(1)} catch(e) {
        assert.ok(e instanceof WebAssembly.RuntimeError);
        assert.match(e.message,/unreachable/);
        code='watch';
      }
      // Only the final integer REP MOVSD in 717040 triggers this watch.
      assert.equal(code,watch && pc===0x717040?'watch':0);
      if (dirty && !code) assert.ok(ctrl[6]<ctrl[7]);
      const result=[code,w.pc(),w.last(),cpu.slice(),data.slice(),ctrl.slice()];
      ctrl.fill(0);
      return result;
    });
    assert.deepEqual(...sides);
    hooks++;
  }
}
console.log({hooks});
if (process.argv.includes('--hooks-only')) {
  assert.equal(hooks,12);
  process.exit(0);
}
let checks=0;
function check(row,budgets=[1]){
  const sides=versions.map((fn,i)=>{
    const {init,w,cpu,data}=contexts[i];
    init(row);
    const states=[];
    for(const n of budgets){
      let status;
      try{status=fn(n)} catch(e){
        assert.ok(e instanceof WebAssembly.RuntimeError);
        assert.match(e.message,/out of bounds/);
        status='trap';
      }
      states.push([status,w.last(),w.pc(),w.stop_reason(),cpu.slice(),data.slice()]);
      if(status==='trap') break;
    }
    return states;
  });
  assert.deepEqual(...sides);
  checks++;
  return sides[0];
}
for (const pc of pcs) for(let mode=0;mode<16;mode++) for(let top=0;top<8;top++){
  const [row]=check({pc,mode,top});
  assert.equal(row[0],0,pc.toString(16));
}
for(const pc of selected) for(let mode=0;mode<16;mode++) for (let top=0;top<8;top++){
  for (const x of [0,0x80000000,1,0x7f7fffff,0x7f800000,0xffc01002,0x7f800001,0x3f800001])
    for(const dst of [out,left,left+1,sp+12])
      check({pc,mode,top,x,dst});
}
for (const pc of selected.slice(0,2)) {
  for(const src of [end,end-12,end-24,0xffffffff,0xffff]) check({pc,src});
  for (const target of [0x401027,0x401001,0x30000,w.dynamic_base()]) for(let cut=0;cut<=2;cut++) check({pc,target},[cut,2-cut]);
}
console.log({hash,candidate:other?.hash,checks});
const bench={};
for (const pc of selected) {
  const times=[[],[]],results=[];
  for(let r=-6;r<21;r++)for(const side of r%2?[0,1]:[1,0]){
    const {init,regs,w,cpu,data}=contexts[side];
    init({pc});
    let code=0;
    const fn=versions[side];
    const start=performance.now();
    for(let i=0;i<65536;i++){
      regs[1]=left;
      regs[4]=sp;
      regs[8]=pc;
      code|=fn(1);
    }
    const ms=performance.now()-start;
    assert.equal(code,0);
    assert.equal(w.last(),pc);
    if (r>=0) times[side].push(ms);
    if (r===20) results[side]=[cpu.slice(),data.slice()];
  }
  assert.deepEqual(...results);
  bench[pc.toString(16)]=times.map(samples=>+samples.sort((a,b)=>a-b)[10].toFixed(6));
}
console.log(JSON.stringify(bench));
