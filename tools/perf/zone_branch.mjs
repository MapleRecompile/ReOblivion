import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const entry=0x4d826b,base=0x9000000;
function setup(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=new DataView(w.memory.buffer,w.guest()),cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const reg=new Uint32Array(w.memory.buffer,w.regs(),16);
  const bad=mem.byteLength+100;
  function seed(mode,offset,value,count) {
    const a=base+offset,p=a+0x300,q=a+0x400;
    mem.setUint16(a+0x20a,mode==='empty'?0:count,true);
    mem.setUint32(a+0x204,mode==='badP'?bad:p,true);
    mem.setUint32(p,mode==='badQ'?bad:mode==='null'?0:q,true);
    mem.setUint32(q+12,value,true);
    w.enter(entry);
    reg.set([mode==='zero'?0:mode==='badA'?bad:a,1,2,3,base+6000,0xffee,6,7]);
    reg.fill(1,9,15);
  }
  return {
    run(mode,offset,value,count,n) {
      seed(mode,offset,value,count);
      let result;
      try {result=w.run(n);}
      catch(e) {if(!(e instanceof WebAssembly.RuntimeError)) throw e;result=e.message;}
      return {cpu,result,pc:w.pc(),last:w.last(),stop:w.stop_reason()};
    },
    bench() {
      seed('normal',0,0,1);
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<262144;i++) {
        reg[8]=entry;
        reg[0]=base;
        status+=w.run(4);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(w.last(),0x4d8292);
      assert.equal(w.pc(),0x4d8322);
      return (user+system)/1000;
    }
  };
}

const orig=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(orig.hash,pins['stack-single']);
assert.notEqual(orig.hash,trial.hash);
const a=setup(orig.w),b=setup(trial.w);
let checks=0,traps=0;
for (const [mode,max] of Object.entries({zero:1,empty:2,null:3,badA:4,badP:4,badQ:4,normal:4})) {
  for(const offset of [0,1,2,3]) for(const count of [1,0x8000,0xffff])
    for(const value of [0,1,0x7fffffff,0x80000000,0xffffffff]) for(let n=0;n<=max;n++) {
      const ref=a.run(mode,offset,value,count,n);
      assert.deepEqual(b.run(mode,offset,value,count,n),ref,JSON.stringify({mode,offset,value,count,n}));
      if (typeof ref.result==='string') traps++;
      checks++;
    }
}
assert.ok(traps);
console.log({checks,traps,hash:trial.hash});
if (process.argv.includes('--bench')) {
  const ref=[],fast=[];
  for(let i=0;i<19;i++) for(const arm of i%2?[a,b]:[b,a]) {
    const ms=arm.bench();
    if(i>=4) (arm===a?ref:fast).push(ms);
  }
  const median=a=>a.sort((x,y)=>x-y)[7];
  console.log({ref:median(ref),fast:median(fast)});
}
