// Exercise the two measured exterior loops in complete Wasm snapshots.
// Every split checks the live exit, CPU flags, budget and writable bytes.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide the baseline and --walk-regions build directories');
const scan=0x459310,copy=0x691e70,base=0x9000000,src=base+2049,dst=base+4097,sp=base+512;
async function load(dir) {
  const binary=await readFile(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(binary).digest('hex');
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,8192);
  const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.length);
  const put=(p,value)=>view.setUint32(p-base,value,true);
  w.initialize_sections();
  function reset(pc,n,early=-1,alias=false) {
    regs[8]=pc;
    if (pc===scan) {
      regs[0]=0;
      regs[1]=n;
      regs[2]=src;
      regs[3]=0xdeadbeef;
      if (early>=0) put(src+4*early,regs[3]);
    } else {
      regs[3]=alias?src+1:dst;
      regs[4]=sp;
      regs[5]=0;
      put(sp+0x24,n);
      put(sp+0x74,src);
      put(sp+0x78,src+(early<0?n:early));
    }
  }
  function init(...args) {
    w.enter(args[0]);
    for (let i=0;i<bytes.length;i++) bytes[i]=17*i+31;
    reset(...args);
  }
  function run(n) {
    return [w.run(n),w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,bytes];
  }
  function time(pc,n,reps) {
    init(pc,n);
    const exit=pc===scan?0x45931c:0x691eab;
    const start=performance.now();
    for (let i=0;i<reps;i++) {
      reset(pc,n);
      if (w.run(2*n)!==0 || regs[8]!==exit) throw Error('unexpected loop exit');
    }
    return performance.now()-start;
  }
  return {hash,init,run,time};
}
const a=await load(dirs[0]),b=await load(dirs[1]);
let checks=0;
for (const pc of [scan,copy]) for (const n of [1,2,7,31]) {
  for (const early of new Set([-1,0,n>>1,n-1])) for (const alias of pc===copy?[false,true]:[false]) {
    const count=early<0?2*n:2*early+1;
    const exit=pc===scan?(early<0?0x45931c:0x459386):(early<0?0x691eab:0x691e7a);
    for (let split=0;split<=count;split++) {
      a.init(pc,n,early,alias);
      b.init(pc,n,early,alias);
      for (const budget of [split,count-split]) {
        const actual=b.run(budget);
        assert.deepEqual(actual,a.run(budget));
        assert.equal(actual[0],0);
        checks++;
      }
      assert.equal(b.run(0)[1],exit);
    }
  }
}
const times=[],rounds=17,reps=1000;
for (const pc of [scan,copy]) for (const n of [8,256]) {
  const ms=[[],[]];
  for (let i=-3;i<rounds;i++) for (const k of i%2?[1,0]:[0,1]) {
    const t=(k?b:a).time(pc,n,reps);
    if (i>=0) ms[k].push(t);
  }
  times.push({pc:'0x'+pc.toString(16),n,medianMs:ms.map(x=>x.sort((u,v)=>u-v)[8])});
}
console.log(JSON.stringify({hashes:[a.hash,b.hash],checks,rounds,reps,times}));
