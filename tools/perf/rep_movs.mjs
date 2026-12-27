// Compare the real translated texture row loop. Destructive overlap must
// preserve x86 element order, which can differ from a snapshot copy.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide --no-bulk-movs and --bulk-movs builds');
const pc=0x6dbb70,base=0x9000000,sp=base+4000;
const seed=Uint8Array.from({length:4096},(_,i)=>(i*197+Math.floor(i/7)*31)&255);
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),16);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,seed.length);
  w.initialize_sections();
  function init(src,dst,length,df,n) {
    w.enter(pc);
    regs[0]=dst;
    regs[2]=src;
    regs[3]=length;
    regs[4]=sp;
    regs[15]=df;
    assert.equal((w.flags()>>>10)&1,df);
    mem.setUint32(sp+0x1c,length,true);
    mem.setUint32(sp+0x24,n,true);
  }
  function test(src,dst,length,df,cut) {
    bytes.set(seed);
    init(src,dst,length,df,3);
    assert.equal(w.run(cut),0);
    assert.equal(w.pc(),cut===3?0x6dbb97:pc);
    const partial=[w.last(),cpu.slice(),bytes.slice()];
    assert.equal(w.run(3-cut),0);
    assert.equal(w.pc(),0x6dbb97);
    return [partial,w.last(),cpu,bytes];
  }
  const origin=base+8192;
  new Uint8Array(w.memory.buffer,w.guest()+origin,1<<23).fill(19);
  function bench(length) {
    const n=Math.floor((1<<22)/length);
    init(origin,origin+(1<<22),length,0,n);
    const start=performance.now();
    const stop=w.run(n);
    const cost=performance.now()-start;
    assert.deepEqual([stop,w.pc(),regs[2]],[0,0x6dbb97,origin+n*length]);
    return cost;
  }
  return {test,bench};
}
const [a,b]=await Promise.all(dirs.map(load));
let checks=0;
for (const length of [0,1,3,4,7,28,31,32,33,34,35,36,52,64,127,128,257])
  for (const df of [0,1]) for (const align of [0,1,2,3])
    for (const delta of [-512,-31,-4,-1,0,1,2,3,4,31,32,128,1536])
      for (let cut=0;cut<=3;cut++) {
        const src=base+1024+align,args=[src,src+delta,length,df,cut];
        assert.deepEqual(b.test(...args),a.test(...args));
        checks++;
      }
const results=[];
for (const length of [32,36,52,64,128,256,1024,4096,65536]) {
  const times=[[],[]];
  for (let r=-3;r<11;r++) for (const i of r%2?[1,0]:[0,1]) {
    const ms=(i?b:a).bench(length);
    if (r>=0) times[i].push(ms);
  }
  results.push({length,medianMs:times.map(t=>t.sort((a,b)=>a-b)[5])});
}
console.log(JSON.stringify({dirs,checks,results}));
