// Only run on fresh instances of the two builds with verified observer offsets.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const base=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(base.hash,'d8300c31d25649b5425a759a1aaa6086d89ab307fa9ce464c9de91ad1e7a110e');
assert.equal(trial.hash,'739b67c41f4440ee4225e31b53a89df9bd8e73fe5380088236bc0eb7d6062dd8');
const area=0x9000000;
const words=[0,0x80000000,1,0x807fffff,0x3f800000,0xbf800000,0x7f800000,0xff800000,
  0x7fc01234,0xffa04321,0x7f800001,0x7f7fffff];
function prepare(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer;
  assert.equal(w.guest()+w.capacity(),1080994624);
  const controls=new Uint32Array(mem,w.guest()+w.capacity(),8);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes());
  const regs=new DataView(mem,w.regs(),w.cpu_bytes());
  const data=new Uint8Array(mem,w.guest()+area,4096);
  const put=(addr,x)=>new DataView(mem,w.guest()+addr,4).setUint32(0,x,true);
  return (run,{pc,top,cw,seed,off,alias=0,fault=0,watch=0},budgets)=>{
    const sp=area+256+off,m=area+512+off,v=area+768+off,out=area+1024+off;
    const bad=0x70000000,dst=[out,m,v,sp,m+1][alias];
    w.enter(pc);
    cpu.fill((seed*31+top+15)&255,72,218);
    data.fill(0);
    regs.setUint32(208,top,true);
    regs.setUint16(212,cw,true);
    regs.setUint32(4,fault===1?bad:m,true);
    regs.setUint32(12,m-0x108,true);
    regs.setUint32(16,fault===2?bad:sp,true);
    regs.setUint32(28,fault===1?bad:v+4,true);
    put(sp,w.dynamic_base());
    put(sp+4,fault===3?bad:dst);
    put(sp+8,fault===4?bad:v);
    put(sp+12,fault===5?bad:m);
    for(const addr of [m,v,out]) for(let i=0;i<9;i++)
      put(addr+4*i,seed===12?0x3f840001+0x143*i:words[(seed+i)%words.length]);
    controls.set([dst,watch&1,(watch>>1)&1,0,area,data.length,0xffffffff,0]);
    const frames=[];
    try {
      for(const budget of budgets) {
        let status;
        try {status=run(budget);} catch(error) {
          if(!(error instanceof WebAssembly.RuntimeError)) throw error;
          status=error.message;
        }
        frames.push({status,last:w.last(),pc:w.pc(),reason:w.stop_reason(),
          cpu:cpu.slice(),data:data.slice(),dirty:controls.slice(6)});
        if(status) break;
      }
    } finally {controls.fill(0);}
    return frames;
  };
}
const ref=prepare(base.w),candidate=prepare(trial.w);
let checks=0,traps=0,dirty=0,splits=0;
const reached=new Set();
function check(args,budgets) {
  const expected=ref(base.w.run,args,budgets);
  for(const fn of [trial.w.run,trial.w.run_prefix]) {
    const actual=candidate(fn,args,budgets);
    assert.deepEqual(actual,expected,JSON.stringify({args,budgets}));
  }
  checks++;
  const last=expected.at(-1);
  if(typeof last.status==='string') traps++;
  if(last.dirty[0]<last.dirty[1]) dirty++;
  return last;
}
for(const pc of [0x708901,0x4763a0,0x7170c0,0x717120]) {
  const row={pc,top:0,cw:0x23f,seed:12,off:0};
  for(let top=0;top<8;top++) for(let mode=0;mode<16;mode++)
    check({...row,top,cw:63|(mode<<8)},[1]);
  for(let seed=0;seed<=12;seed++) for(let off=0;off<4;off++) {
    const test={...row,seed,off};
    for(let alias=0;alias<5;alias++) check({...test,alias},[0,1]);
    for(let fault=1;fault<=5;fault++) check({...test,fault},[1]);
    for(let watch=1;watch<4;watch++) check({...test,watch},[1]);
    const one=check(test,[1]);
    assert.equal(one.status,0);
    assert.equal(one.last,pc);
    if(pc===0x4763a0) continue;
    if(pc===0x708901) {
      assert.ok([0x708935,0x70895d].includes(one.pc));
      reached.add(one.pc);
    } else assert.equal(one.pc,base.w.dynamic_base());
    assert.deepEqual(check(test,[1,1]),check(test,[2]));
    splits++;
  }
}
assert.ok(traps && dirty && splits);
console.log({checks,traps,dirty,splits,successors:[...reached].map(pc=>pc.toString(16))});
