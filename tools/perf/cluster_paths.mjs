// Compare the six busiest merged transfers in walk-cluster.json, including
// a jump into a call, x87 operations and a comparison's alternate branch.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const base=0x9000000,sp=base+6144;
async function load(path) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(path,'oblivion.wasm')),{});
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const memory=new Uint8Array(w.memory.buffer,w.guest()+base,8192);
  const put=(a,v)=>guest.setUint32(a,v,true);
  function init(pc,seed) {
    w.enter(pc);
    memory.fill(0);
    regs[1]=base;
    regs[3]=seed;
    regs[4]=sp;
    regs[6]=base;
    put(sp,0x20000);
    put(sp+12,seed);
    put(base+0x100,seed);
    put(base+0x108,seed);
    guest.setUint16(0xae7150,seed%6,true);
  }
  function run(n) {
    return [w.run(n),w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,memory];
  }
  return {init,run};
}
const [baseline,candidate]=process.argv.slice(2);
assert.ok(candidate,'provide baseline and grouped builds');
const a=await load(baseline),b=await load(candidate);
const rows=[[0x6e03f0,0x6e0403],[0x70137d,0x6fd080],[0x41d410,0x41cd10],
  [0x4ce791,0x41d130,0x41cd10],[0x41d130,0x41cd10],[0x700bdb,0x749d40]];
let checks=0;
for (const path of rows) for (const seed of [0,1,2,3,4,5,18,0x3f800000,0x7fc00000,0xffffffff]) {
  for (let split=0;split<=path.length;split++) {
    for (const x of [a,b]) x.init(path[0],seed);
    for (const n of [split,path.length-split]) {
      const ref=a.run(n),actual=b.run(n);
      assert.deepEqual(actual,ref);
      assert.equal(actual[0],0);
      checks++;
    }
    const early=path[0]===0x6e03f0 && seed%6===5;
    assert.equal(b.run(0)[2],early?0x6e0446:path.at(-1));
  }
}
console.log(JSON.stringify({checks}));
