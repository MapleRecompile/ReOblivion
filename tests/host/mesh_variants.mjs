import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const path=0x9000000;
for (const value of [...Array(256).keys(),0xffffffff]) {
  w.enter(0x54ae69);
  const sp=r[4]-256;
  r[4]=sp;
  r[5]=123;
  r[7]=value;
  mem.setUint32(sp+0x38,path,true);
  const goal=value<3?0x54ae7d:value<7?0x54aebd:0x54b0a5;
  for (let i=0;i<5 && w.pc()!==goal;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[4],r[5]],[goal,sp,path]);
}
// Arriving after the first mesh handler must bypass the default EBP reload.
for (const loaded of [0,path]) {
  w.enter(0x54b0a5);
  r[3]=0;
  r[5]=123;
  r[6]=loaded;
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[5]],[loaded?0x54b0ad:0x54b345,123]);
}
console.log('259 translated mesh path and split join checks passed');
