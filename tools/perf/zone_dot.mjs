// Compare two entries in a paired Wasm or the normal entries of two builds.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

async function load(dir) {
  const binary=await readFile(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(binary).digest('hex');
  assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  return {hash,w};
}
const matrix=0x716f30,length=0x749d40;
const base=0x9000000,left=base+128,right=base+256,out=base+384,sp=base+640;
const normal=Array.from({length:18},(_,i)=>0x3f123456+0x11023*i);
let checks=0;
function context(w) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const state=new DataView(cpu.buffer,cpu.byteOffset,cpu.length);
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,17);
  const end=w.memory.buffer.byteLength-w.guest();
  const guest=new DataView(w.memory.buffer,w.guest());
  const data=new Uint8Array(guest.buffer,guest.byteOffset+base,1024);
  const put=(a,v)=>guest.setUint32(a,v,true);
  function init({pc,words=normal,a=left,b=right,dst=out,top=0,cw=0x37f,target=pc,df=0}) {
    w.enter(pc);
    data.fill(0x25);
    cpu.fill(0x55,72,218);
    state.setUint32(208,top,true);
    state.setUint16(212,cw,true);
    state.setUint16(214,0x4000,true);
    regs[1]=a;
    regs[4]=sp;
    regs[6]=0x12345678;
    regs[7]=0xfacedead;
    regs[15]=df;
    words.forEach((v,i)=>put((i<9?left:right)+4*(i%9),v));
    put(sp,target);
    put(sp+4,pc===matrix?dst:b);
    put(sp+8,b);
  }
  function execute(fn,row,budgets) {
    init(row);
    const result=[];
    for(const n of budgets) {
      let status;
      try {status=fn(n)} catch(e){
        assert.ok(e instanceof WebAssembly.RuntimeError);
        assert.match(e.message,/out of bounds/);
        status='trap';
      }
      result.push([status,w.last(),w.pc(),w.stop_reason(),cpu.slice(),data.slice()]);
      if(status==='trap') break;
    }
    return result;
  }
  return {init,execute,end,cpu,data,regs,put};
}
const {hash,w}=await load(process.argv[2]);
const first=context(w);
const {init,cpu,data,regs,put,end}=first;
const other=process.argv[3]?await load(process.argv[3]):undefined;
const second=other?context(other.w):first;
const candidate=other?other.w.run:w.run_prefix;
assert.equal(typeof candidate,'function');
assert.equal(second.end,end);
if (other) {
  assert.notEqual(hash,other.hash);
  assert.equal(w.dynamic_base(),other.w.dynamic_base());
  assert.equal(w.cpu_bytes(),other.w.cpu_bytes());
}
function check(row,budgets=[1]) {
  const expected=first.execute(w.run,row,budgets);
  assert.deepEqual(second.execute(candidate,row,budgets),expected,'mismatch '+JSON.stringify(row));
  checks++;
  return expected;
}
const cases=[0,0x80000000,1,0x80000001,0x7f7fffff,0xff7fffff,0x7f800000,0xff800000,
  0x7fc12345,0xffc12345,0x7f800001,0xff800001,0x3f800001,0xbeaaaaab];
let seed=3578;
const next=()=>seed=(Math.imul(1664525,seed)+1013904223)>>>0;
for (const pc of [matrix,length]) {
  for(let mode=0;mode<16;mode++) for(let top=0;top<8;top++) {
    const cw=63|(mode<<8);
    for(const x of cases) {
      const words=normal.map((y,i)=>i%3===0?x:i%3===1?x^0x80000000:y);
      check({pc,words,top,cw});
    }
    for(let i=0;i<64;i++) {
      const words=Array.from({length:18},next);
      const layout=[{},{a:right},{a:left+1,b:right+2},{a:sp-36},{b:sp-36},{a:sp-35,b:sp-32},
        {dst:left+2},{dst:sp},{dst:right},{dst:sp-32},{dst:sp-40},{b:sp-24}][i%12];
      check({pc,words,top,cw,df:i%7===0?1:0,...layout});
    }
  }
  for (const address of [0xffff,end-16,end-3,end,0xffffffff]) {
    check({pc,a:address});
    check({pc,b:address});
  }
  for (const target of [w.dynamic_base(),0x401001,0x30000,0x401027])
    for(let n=0;n<=2;n++) check({pc,target},[n,2-n]);
}
assert.equal(check({pc:matrix,dst:end})[0][0],'trap');
console.log(JSON.stringify({hash,candidate:other?.hash,checks}));

// Checked against recomp_store_hooks in this exact private module.
let watches=0;
if (!other && hash==='0089467e7a850bbd82f7de3725d0626baa20563855d61c01972a2d5987869c7d') {
  const ctrl=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),20);
  for (const pc of [matrix,length]) for (const dirty of [0,1])
    for (const address of [0,sp-1,pc===matrix?sp-40:sp-32,out]) {
      const states=[w.run,w.run_prefix].map(fn=>{
        init({pc});
        ctrl.fill(0);
        ctrl.set([address,Number(!!address),dirty,0,base,1024,0xffffffff,0]);
        let code;
        try {code=fn(1)} catch(e){
          assert.ok(e instanceof WebAssembly.RuntimeError);
          assert.match(e.message,/unreachable/);
          code='watch';
        }
        // Floating stores report dirty ranges but only integer writes trap.
        if (address===0) {
          assert.equal(code,0);
          if (dirty) assert.ok(ctrl[6]<ctrl[7]);
        }
        if (address===(pc===matrix?sp-40:sp-32)) assert.equal(code,'watch');
        const state=[code,cpu.slice(),data.slice(),ctrl.slice()];
        ctrl.fill(0);
        return state;
      });
      assert.deepEqual(states[0],states[1]);
      watches++;
    }
}
const bench={};
for (const pc of [matrix,length]) {
  const n=65536,times=[[],[]],samples=[];
  const versions=[w.run,candidate];
  for(let round=-6;round<21;round++) for(const side of round%2?[0,1]:[1,0]){
    const {init,cpu,data,regs,put}=side?second:first;
    init({pc});
    const fn=versions[side];
    let status=0;
    const start=performance.now();
    for(let i=0;i<n;i++){
      if(pc===length) put(sp+4,right);
      regs[1]=left;
      regs[4]=sp;
      regs[8]=pc;
      status|=fn(1);
    }
    const ms=performance.now()-start;
    assert.equal(status,0);
    assert.equal((side && other?other.w:w).last(),pc);
    if (round>=0) times[side].push(ms);
    if (round===20) samples[side]=[cpu.slice(),data.slice()];
  }
  assert.deepEqual(...samples);
  bench[pc.toString(16)]=times.map(set=>set.sort((a,b)=>a-b)[10]);
}
console.log(JSON.stringify({watches,bench}));
