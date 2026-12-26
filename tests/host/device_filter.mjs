// Exercise the original EnumDevices callback for the two devices we expose.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
for (const type of [0x413,0x212]) {
  const data=0x9000000;
  w.enter(0x403ad0);
  const sp=regs[4];
  mem.setUint32(sp+4,data,true);
  mem.setUint32(sp+8,0,true);
  mem.setUint32(data,580,true);
  mem.setUint32(data+36,type,true);
  assert.equal(w.run(100),1);
  assert.equal(regs[4],sp+12);
  assert.equal(regs[0],1);
}
console.log('Original EnumDevices filter returns DIENUM_CONTINUE for both keyboard and mouse');
