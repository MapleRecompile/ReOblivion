// Exercise new region entries through actual Wasm. Compare the CPU and
// writable guest bytes at every possible yield, then resume to the side exit.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide narrow and expanded builds');
const base=0x9000000,list=0x57d444,lookup=0x933a40,call=0x6c4571;
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,4096);
  const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const set=(p,v)=>mem.setUint32(p,v,true);
  w.initialize_sections();
  w.bind_imports();
  function init(pc,mode,n) {
    w.enter(pc);
    bytes.fill(0);
    regs[4]=base+3072;
    if (pc===list) {
      regs[0]=base;
      for (let i=0;i<n;i++) {
        const p=base+64*i;
        set(p,i+1<n?p+64:0);
        set(p+8,p+16);
        mem.setUint16(p+40,i+1<n?i:mode,true);
      }
    } else if (pc===lookup) {
      regs[6]=base;
      regs[0]=2;
      set(base+16,base+64);
      set(base+72,mode===0?0:base+128);
      set(base+136,mode===1?0:1);
      set(base+156,mode===2?0xffffffff:123);
      set(base+148,mode===3?0x20000000:0x40000000);
    } else {
      // Dynamic host stub. No internal edge may consume the return PC.
      set(0xae69d8,base+32);
      set(base+32,base+128);
      set(base+128+0xc8,w.dynamic_base());
      regs[3]=33;
      regs[6]=66;
    }
  }
  function run(count) {
    const status=w.run(count);
    return [status,w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,bytes];
  }
  return {init,run,stub:w.dynamic_base()};
}
const [a,b]=await Promise.all(dirs.map(load));
let checks=0;
function compare(pc,mode,n,blocks,exit,reason=0) {
  for (let cut=0;cut<=blocks;cut++) {
    for (const m of [a,b]) m.init(pc,mode,n);
    for (const count of [cut,blocks-cut]) {
      const row=b.run(count);
      assert.deepEqual(row,a.run(count));
      checks++;
    }
    // Always inspect the final PC, even if the last call had zero budget.
    const row=b.run(0);
    assert.deepEqual(row,a.run(0));
    assert.equal(row[1],exit);
    if (reason) {
      const stop=b.run(1);
      assert.deepEqual(stop,a.run(1));
      assert.equal(stop[0],reason);
      assert.equal(stop[2],pc);
    }
  }
}
for (const n of [1,2,7,31]) {
  compare(list,0xfc7,n,3*n,0x57d461);
  compare(list,0xfc8,n,3*n-2,0x57d466);
  compare(list,0xfc9,n,3*n-1,0x57d52f);
}
for (const [i,[blocks,exit]] of [[1,0x933bf9],[2,0x933c0e],[3,0x933a65],[4,0x933a81],[4,0x933ab4]].entries())
  compare(lookup,i,0,blocks,exit);
compare(call,0,0,1,a.stub,2);
console.log(JSON.stringify({checks,dirs}));
