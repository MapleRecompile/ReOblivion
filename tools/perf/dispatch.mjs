import {readFile} from 'node:fs/promises';
import assert from 'node:assert/strict';
import {performance} from 'node:perf_hooks';
import {join} from 'node:path';

// A translated scan loop with a predictable PC, register and memory state.
// Measure a fixed number of guest blocks, excluding Wasm instantiation and setup.
const n=1<<20,base=0x9000000,pc=0x42d4c0;
async function prepare(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const r=new Uint32Array(w.memory.buffer,w.regs(),8);
  const data=new Uint8Array(w.memory.buffer,w.guest()+base,n+1);
  data.fill(1);
  data[n]=0;
  return ()=>{
    w.enter(pc);
    r[0]=base;
    const begin=performance.now();
    const reason=w.run(n);
    const ms=performance.now()-begin;
    assert.deepEqual([reason,w.last(),w.pc(),r[0],r[2]],[0,pc,pc,base+n,1]);
    assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),r[0],r[2]],[pc+7,base+n+1,0]);
    return ms;
  };
}
const paths=process.argv.slice(2);
assert.equal(paths.length,2,'provide baseline and candidate build directories');
const tests=await Promise.all(paths.map(prepare)),times=[[],[]];
for (let i=0;i<14;i++) for(const index of (i%2?[1,0]:[0,1])) {
  const ms=tests[index]();
  if (i>=3) times[index].push(ms);
}
console.log(JSON.stringify({paths,blocks:n,rounds:times[0].length,
  medianMs:times.map(values=>values.sort((a,b)=>a-b)[5])}));
