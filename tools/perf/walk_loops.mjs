// Exercise the two measured exterior loops in complete Wasm snapshots.
// Every split checks the live exit, CPU flags, budget and writable bytes.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';

const prefix=process.argv.includes('--prefix');
const dirs=process.argv.slice(2).filter(arg=>arg!=='--prefix');
assert.equal(dirs.length,2,'provide the baseline and --walk-regions build directories');
const scan=0x459310,lookup=0x714c37,copy=0x691e70,base=0x9000000,src=base+2049,dst=base+4097,sp=base+0x28b;
const loops=prefix?[scan,lookup,copy]:[scan,copy];
function exitFor(pc,early=false) {
  if (pc===scan) return early?0x459386:0x45931c;
  if (pc===lookup) return early?0x714c48:0x714c46;
  return early?0x691e7a:0x691eab;
}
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
    } else if (pc===lookup) {
      regs[0]=0;
      regs[1]=src;
      regs[6]=sp;
      regs[7]=0xdeadbeef;
      put(sp+8,n);
      if (early>=0) put(src+4*early,regs[7]);
    } else {
      // With the source at the cursor itself, its low byte rolls over
      // on the first store. Bulk copying would read the old high byte.
      const from=alias==='cursor'?sp+0x74:src;
      regs[3]=alias===true?src+1:alias==='back'?src-1:dst;
      regs[4]=sp;
      regs[5]=0;
      put(sp+0x24,n);
      put(sp+0x74,from);
      put(sp+0x78,from+(early<0?n:early));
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
    const exit=exitFor(pc);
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
const copyModes=prefix?[false,true,'cursor','back']:[false,true];
let checks=0;
for (const pc of loops) for (const n of [1,2,7,31]) {
  for (const early of new Set([-1,0,n>>1,n-1])) for (const alias of pc===copy?copyModes:[false]) {
    const count=early<0?2*n:2*early+1;
    const exit=exitFor(pc,early>=0);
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
for (const pc of loops) for (const n of [8,256]) {
  const ms=[[],[]];
  for (let i=-3;i<rounds;i++) for (const k of i%2?[1,0]:[0,1]) {
    const t=(k?b:a).time(pc,n,reps);
    if (i>=0) ms[k].push(t);
  }
  times.push({pc:'0x'+pc.toString(16),n,medianMs:ms.map(x=>x.sort((u,v)=>u-v)[8])});
}
console.log(JSON.stringify({hashes:[a.hash,b.hash],checks,rounds,reps,times}));
