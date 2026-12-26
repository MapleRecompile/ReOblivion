// Run the complete reverse array walk with null allocations. Guard the
// first three words and padding of every element against stray writes.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>mem.getUint32(p,true),put=(p,v)=>mem.setUint32(p,v,true);
const obj=0x9000000;
const area=new Uint8Array(mem.buffer,mem.byteOffset+obj-4,0xc40);
const leaves=[];
for (const [base,count,stride,offsets] of [
  [0xa54,20,24,[0]],[0x4dc,25,56,[24,0]],[0x25c,20,32,[0]],[4,5,120,[96,72,48,24,0]]
]) for (let i=count-1;i>=0;i--) for (const j of offsets)
  leaves.push(obj+base+i*stride+j);
area.fill(0xad);
for (const p of leaves) put(p+12,0);
const expected=area.slice();
for (const p of leaves) expected.fill(0,p-obj+16,p-obj+28);
w.enter(0x546350);
const sp=r[4];
r[1]=obj;
const order=[];
let status=0;
for (let step=0;step<4000 && !status;step++) {
  if (w.pc()===0x546310) order.push(r[1]);
  status=w.run(1);
}
assert.deepEqual([status,r[4]],[1,sp+4]);
// The middle record in each five-part group is cleared inline.
assert.deepEqual(order,leaves.filter(p=>p>=obj+0x25c || (p-obj-4)%120!==48));
assert.deepEqual(area,expected);
put(obj+12,0x19000000);
w.enter(0x546310);
r[1]=obj;
for (let i=0;i<8 && w.pc()!==0x401ec0;i++) assert.equal(w.run(1),0);
assert.deepEqual([w.pc(),get(r[4]+4)],[0x401ec0,0x19000000]);
console.log(leaves.length,'face records cleared in reverse order, free argument checked');
