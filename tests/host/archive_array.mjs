// Run the guest array helper and its indirect constructor, including the
// observed folder count. Keep the two hash words and both guard areas intact.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const base=0x9000000;
for (const count of [0,1,2,524,4096]) {
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base-16,32+16*count);
  bytes.fill(0xad);
  const expected=bytes.slice();
  for (let i=0;i<count;i++) expected.fill(0,24+i*16,32+i*16);
  w.enter(0x401080);
  const sp=regs[4];
  [base,16,count,0x42a4e0].forEach((n,i)=>view.setUint32(sp+4+i*4,n,true));
  regs[3]=31;
  regs.set([51,61,71],5);
  assert.equal(w.run(32+count*8),1);
  assert.deepEqual([...regs.slice(3)],[31,sp+20,51,61,71]);
  assert.deepEqual(bytes,expected);
}
console.log('BSA array constructor preserves hash words, stack, saved registers and guards');
