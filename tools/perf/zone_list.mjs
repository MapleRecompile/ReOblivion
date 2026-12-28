// Exercise only the list and its exit up to the next call. No game input
// or external imports are required. Use independent memories for faults.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const base=0x9000000,head=0x86cc50;
function setup(w,run) {
  w.initialize_sections();
  w.bind_imports();
  const m=new DataView(w.memory.buffer,w.guest()),cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),16),area=new Uint8Array(m.buffer,m.byteOffset+base,8192);
  const put=(addr,x)=>m.setUint32(addr,x,true);
  function reset(start,key,edx) {
    w.enter(head);
    regs.set([start,0x9898,edx,0,base+7000,0,key,0]);
    regs.fill(1,9,15);
  }
  function chain(count,offset,key,mode) {
    area.fill(0x52);
    const start=base+offset,invalid=m.byteLength+100;
    for(let i=0;i<count;i++) {
      const node=start+16*i,obj=node+12,last=i===count-1;
      put(node,last?(mode==='cycle'?start:mode==='badNext'?invalid:0):node+16);
      put(node+8,last&&mode==='badValue'?invalid:obj);
      put(obj,last&&mode==='hit'?key:key-1);
    }
    return mode==='badHead'?invalid:start;
  }
  return {
    execute(count,offset,key,mode,n) {
      const p=chain(count,offset,key,mode);
      reset(p,key,mode==='busy'?1:0);
      let result;
      try {result=run(n);}
      catch(e) {if(!(e instanceof WebAssembly.RuntimeError)) throw e; result=e.message;}
      return {result,last:w.last(),pc:w.pc(),stop:w.stop_reason(),cpu,area};
    },
    bench(count,mode,repeats) {
      const addr=chain(count,0,16,mode);
      reset(addr,16,0);
      let total=0;
      const t=process.threadCpuUsage();
      for(let i=0;i<repeats;i++) {
        regs[8]=head;
        regs[0]=addr;
        regs[2]=0;
        // Include one further block, so the final iteration has enough
        // budget to try the guard even on a one-element chain.
        total+=run(count*4+1);
      }
      const {user,system}=process.threadCpuUsage(t);
      assert.equal(total,0);
      assert.equal(w.last(),mode==='hit'?head:0x86cc65);
      assert.equal(w.pc(),mode==='hit'?0x86cc73:0x86cc94);
      return (user+system)/1000;
    }
  };
}

const baseModule=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(baseModule.hash,pins['stack-single']);
assert.notEqual(baseModule.hash,trial.hash);
const a=setup(baseModule.w,baseModule.w.run),b=setup(trial.w,trial.w.run_prefix??trial.w.run);
let checks=0,traps=0;
for (const mode of ['miss','hit','busy','cycle','badHead','badNext','badValue']) {
  for(const count of [1,2,4,13]) for(const offset of [0,1,2,3]) for(const key of [0,1,16,0x80000000,0xffffffff]) {
    const end=mode==='busy'?1:mode==='badHead'?2:count*4;
    for(let n=0;n<=end+2;n++) {
      const ref=a.execute(count,offset,key,mode,n);
      const candidate=b.execute(count,offset,key,mode,n);
      assert.deepEqual(candidate,ref,JSON.stringify({mode,count,offset,key,n}));
      if(typeof ref.result==='string') traps++;
      checks++;
    }
  }
}
assert.ok(traps);
console.log(JSON.stringify({checks,traps,hash:trial.hash}));
if(process.argv.includes('--bench')) {
  const median=xs=>xs.sort((x,y)=>x-y)[xs.length>>1];
  for(const count of [1,4,16,128]) for(const mode of ['hit','miss']) {
    const ref=[],fast=[];
    for(let j=0;j<19;j++) {
      for(const arm of j%2?[a,b]:[b,a]) {
        const ms=arm.bench(count,mode,262144/count);
        if(j>=4) (arm===a?ref:fast).push(ms);
      }
    }
    console.log(JSON.stringify({count,mode,ref:median(ref),fast:median(fast)}));
  }
}
