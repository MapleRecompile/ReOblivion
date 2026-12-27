// Exercise the CRT byte-string comparison that topped the menu CPU sample.
// Compare guest registers, flags and stack across every possible budget cut.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide expanded and --container-regions builds');
const base=0x9000000,pc=0x9694e0,sp=base+3800;
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,4096);
  const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
  function init(left,right) {
    w.enter(pc);
    bytes.fill(0);
    bytes.set(Buffer.from(left,'latin1'),1);
    bytes.set(Buffer.from(right,'latin1'),1027);
    mem.setUint32(sp,mem.getUint32(regs[4],true),true);
    mem.setUint32(sp+4,base+1,true);
    mem.setUint32(sp+8,base+1027,true);
    regs[4]=sp;
  }
  function run(n) {
    return [w.run(n),w.last(),w.pc(),w.stop_reason(),cpu,bytes];
  }
  function bench(calls) {
    init('container_menu.xml','Container_Menu.xml');
    const start=performance.now();
    for (let i=0;i<calls;i++) {
      regs[4]=sp;
      regs[8]=pc;
      if (w.run(256)!==1 || regs[0] || regs[4]!==sp+4) throw Error('comparison failed');
    }
    return performance.now()-start;
  }
  return {init,run,bench};
}
const variants=await Promise.all(dirs.map(load)),[a,b]=variants;
let checks=0;
for (const args of [['',''],['a',''],['','A'],['z','Z'],['abC','Abd'],['a','B'],['b','A'],
                    ['\x80','\xff'],['@','`'],['x'.repeat(128),'X'.repeat(128)]]) {
  a.init(...args);
  let blocks=0;
  while (a.run(1)[0]===0) assert.ok(++blocks<1024);
  for (let cut=0;cut<=blocks;cut++) {
    a.init(...args);
    b.init(...args);
    for (const n of [cut,blocks-cut,1]) {
      const original=a.run(n);
      assert.deepEqual(b.run(n),original);
      checks++;
    }
  }
}
const times=[[],[]],calls=10000,rounds=11;
for (let i=-3;i<rounds;i++) for (const side of (i%2?[0,1]:[1,0])) {
  const ms=variants[side].bench(calls);
  if (i>=0) times[side].push(ms);
}
const [originalMs,containerMs]=times.map(a=>a.sort((x,y)=>x-y)[5]);
console.log(JSON.stringify({checks,calls,rounds,originalMs,containerMs}));
