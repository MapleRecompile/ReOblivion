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

// The scene path uses the same helper on a five-element stack array.
// Enter at the actual push sequence so a wrong count or stride is visible.
w.enter(0x4db846);
const sp=regs[4]-256;
regs[4]=sp;
const area=new Uint8Array(w.memory.buffer,w.guest()+sp+0x40,56);
area.fill(0xad);
const expected=area.slice(),words=new DataView(expected.buffer);
for (let i=0;i<5;i++) {
  words.setUint32(8+8*i,0,true);
  words.setUint32(12+8*i,0x7f7fffff,true);
}
for (let i=0;i<48 && w.pc()!==0x4db861;i++) assert.equal(w.run(1),0);
assert.deepEqual([w.pc(),regs[4],view.getUint32(sp+0x1c,true)],[0x4db861,sp,0x7f7fffff]);
assert.deepEqual(area,expected);
console.log('five translated candidate pairs preserve stack guards');

// NiTriShapeData initializes only the count and pointer, leaving two
// bytes of padding untouched even on the observed 1472-element stream.
for (const count of [0,1,1472,65535]) {
  const area=new Uint8Array(w.memory.buffer,w.guest()+base-8,8*count+16);
  area.fill(0xad);
  const expected=area.slice();
  for (let i=8;i<8+8*count;i+=8) {
    expected.fill(0,i,i+2);
    expected.fill(0,i+4,i+8);
  }
  w.enter(0x401080);
  const sp=regs[4];
  [base,8,count,0x73d740].forEach((v,i)=>view.setUint32(sp+4+i*4,v,true));
  assert.equal(w.run(32+count*8),1);
  assert.equal(regs[4],sp+20);
  assert.deepEqual(area,expected);
}
console.log('translated triangle shape array padding and bounds passed');
