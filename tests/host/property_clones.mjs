// Supply the allocation and constructor result. Run the real clone entry,
// concrete field copies and return path around the shared object copy.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=a=>mem.getUint32(a,true),put=(p,v)=>mem.setUint32(p,v,true);
const src=0x9000000,dest=src+512,context=dest+512;
function until(pc) {
  for (let i=0;i<16 && w.pc()!==pc;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),pc);
}
function resume(args=0) {
  const sp=r[4],esi=r[6],edi=r[7];
  w.enter(get(sp));
  r[4]=sp+4+args;
  r[6]=esi;
  r[7]=edi;
  r[0]=dest;
}
for (const [table,ctor,copy] of [
  [0xa3ae20,0x6ffd60,0x6ffeb0],[0xa3a690,0x6fa150,0x6fb4d0],
  [0x9eb78c,0x6f1dd0,0x6f0fa0],[0x9eb83c,0x6f1dd0,0x6f0fa0],
  [0x9f9294,0x6f1dd0,0x6f0fa0],[0x9f93dc,0x6f1dd0,0x6f0fa0]
]) {
  put(src,table);
  for (let i=0x100;i<0x140;i+=4) {
    put(src+i,0x13572000+i);
    put(dest+i,0xadadadad);
  }
  put(dest,copy===0x6f0fa0?0:table);
  w.enter(get(table+24));
  const sp=r[4];
  r[1]=src;
  put(sp+4,context);
  until(0x401ea0);
  assert.deepEqual([get(r[4]+4),r[7]],[384,src]);
  resume();
  until(ctor);
  assert.equal(r[1],dest);
  resume();
  until(copy);
  assert.deepEqual([get(dest),r[1],get(r[4]+4),get(r[4]+8)],[table,src,dest,context]);
  if (copy===0x6ffeb0) until(0x6f0fa0);
  resume(8);
  let status=0;
  for (let i=0;i<16 && !status;i++) status=w.run(1);
  assert.deepEqual([status,r[0],r[4]],[1,dest,sp+8]);
  if (copy===0x6ffeb0) {
    for (let i=0x104;i<0x13c;i+=4) assert.equal(get(dest+i),get(src+i));
    assert.equal(get(dest+0x13c),0xadadadad);
  } else if (copy===0x6f0fa0) {
    assert.equal(get(dest+0x100),table===0x9f9294?0xad572100:0xadad2100);
    if (table===0x9f93dc) for (const i of [0x104,0x108]) assert.equal(get(dest+i),get(src+i));
  }
}
console.log('six property clone slots, flags and material fields passed');
