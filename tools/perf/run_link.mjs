import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

const modules=['engine','side','local'].map(name=>
  new WebAssembly.Module(readFileSync(join(process.argv[2],name+'.wasm'))));
const [engine,side,local]=modules;
const mem={module:'env',name:'memory',kind:'memory'};
assert.deepEqual(WebAssembly.Module.imports(engine),[]);
assert.deepEqual(WebAssembly.Module.imports(side),[mem,{module:'env',name:'run',kind:'function'}]);
assert.deepEqual(WebAssembly.Module.imports(local),[]);

const regs=0x2000,guest=0x4000,sp=0x12000,target=0x402020,dst=0x13000;
function instance(cross) {
  // One ordinary Memory per variant. Both cross-instance participants see
  // that same memory, with the Wasm export bound directly, no JS wrapper.
  const host=new WebAssembly.Instance(cross?engine:local).exports;
  const {memory,run}=host;
  const w=cross?new WebAssembly.Instance(side,{env:{memory,run}}).exports:host;
  const bytes=new Uint8Array(memory.buffer),words=new Uint32Array(memory.buffer);
  const cpu=new Uint32Array(memory.buffer,regs,15);
  w.setup(guest,bytes.length-guest,regs,regs+36,regs+40,0x400000,0x600000,
          0xc00190,0xc001a0,0xc002f0,0xc00300,0xc00310,0xc00320,0xc00330,0xc00340);
  const stats=()=>Array.from({length:5},(_,i)=>Number(w.stats(i)));
  function measure(mode,n,timed=false) {
    bytes.fill(0);
    cpu[8]=target;
    words[(guest+sp)>>2]=target;
    words[(guest+sp+4)>>2]=dst;
    words[(guest+dst)>>2]=47;
    const before=stats();
    const start=timed && process.threadCpuUsage();
    const result=w.drive(mode,n)>>>0;
    const elapsed=timed && process.threadCpuUsage(start);
    const delta=stats().map((v,i)=>v-before[i]);
    assert.equal(cpu[11],n);
    assert.equal(cpu[14],0);
    assert.equal(cpu[8],target);
    assert.equal(cpu[12],mode===1?0:n);
    assert.equal(cpu[13],mode===1?0:Math.ceil(n/32));
    assert.equal(result,mode===1?(n*(n+1)/2)>>>0:n);
    const adds=mode===3?Math.ceil(n/2):0,subs=mode===3?Math.floor(n/2):0;
    assert.equal(words[(guest+dst)>>2],47+adds-subs);
    assert.deepEqual(delta,[adds,subs,mode===2?n:0,0,0]);
    if(mode!==1 && n) {
      assert.equal(cpu[0],mode===2?7:47+adds-subs);
      assert.equal(cpu[4],sp+(mode===2?4:8));
      assert.equal(cpu[9],target-5);
      assert.equal(cpu[10],2);
      assert.deepEqual([w.previous(),w.eip(),w.esp(),w.count()],
                       [cpu[9],target,cpu[4],n%32||32]);
    }
    return timed?(elapsed.user+elapsed.system)*1000/n:bytes.slice();
  }
  return measure;
}
const variants=[instance(true),instance(false)];
const modes=['','minimal','thread','refcount'];
let checks=0;
for(const mode of [1,2,3])for(const n of [0,1,2,3,31,32,33,63,64,65,257,22494]) {
  assert.deepEqual(variants[0](mode,n),variants[1](mode,n));
  checks++;
}
console.log({checks,node:process.version,v8:process.versions.v8});
if(process.argv.includes('--bench')) {
  function median(a) {
    const b=a.slice().sort((x,y)=>x-y);
    return (b[(b.length-1)>>1]+b[b.length>>1])/2;
  }
  for(const mode of [1,2,3]) {
    const pairs=[],turns=262144;
    for(let i=0;i<24;i++) {
      const row=[];
      for(const j of i%2?[1,0]:[0,1])row[j]=variants[j](mode,turns,true);
      if(i>=6)pairs.push(row);
    }
    const delta=pairs.map(([a,b])=>a-b);
    console.log(JSON.stringify({mode:modes[mode],turns,pairs:pairs.length,
      importNs:median(pairs.map(a=>a[0])),localNs:median(pairs.map(a=>a[1])),
      deltaNs:median(delta),localWins:delta.filter(x=>x>0).length,
      equivalentMs:median(delta)*22494/1e6}));
  }
}
