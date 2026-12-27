// Differential checks for the private dual-entry performance build.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const module=await WebAssembly.compile(await readFile(join(process.argv[2],'oblivion.wasm')));
const base=0x9000000,sp=base+3072;
async function setup(method) {
  const w=(await WebAssembly.instantiate(module)).exports;
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const stack=new Uint8Array(w.memory.buffer,w.guest()+base,4096);
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const put=(p,v)=>mem.setUint32(p,v,true);
  w.initialize_sections();
  w.bind_imports();
  function init(pc,target) {
    stack.fill(0);
    w.enter(pc);
    regs[4]=sp;
    // Supply the indirect receiver and slot. Force the early return from
    // 0x6e03f0, then allow the caller's loop to advance one iteration.
    put(0xae71d4,base);
    put(base,base+128);
    put(base+128+0xd0,target);
    put(0xae716c,0);
    put(0xae7150,5);
    put(sp+4,target);
  }
  function run(n) {
    return [w[method](n),w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,stack];
  }
  return {init,run,stub:w.dynamic_base()};
}
const a=await setup('run'),b=await setup('run_edges');
let checks=0;
for (const [pc,dst,n,reason] of [
  [0x6d817d,0x6e03f0,4,0],[0x6e0446,0x6d8197,2,0],
  [0x6d817d,0x401027,2,0],[0x6e0446,0x4714a2,1,0],
  [0x6d817d,a.stub,2,2],[0x6e0446,a.stub,2,2],
  [0x6e0446,0xfffffff0,2,4],[0x6d817d,0xfffffff0,2,4]
]) {
  for (let i=0;i<=n;i++) {
    for (const test of [a,b]) test.init(pc,dst);
    for (const [index,cut] of [i,n-i,0].entries()) {
      const actual=b.run(cut);
      assert.deepEqual(actual,a.run(cut));
      if (!index && i===1) assert.deepEqual(actual.slice(0,3),[0,dst,pc]);
      if (cut===n) assert.equal(actual[0],reason);
      checks++;
    }
  }
}
console.log({checks});
