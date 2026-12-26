// Verify both register cleanup paths and x87 defaults. For class-specific
// forms, check the exact arguments before entering the game's RTTI helper.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const form=0x9000000;
const casts=new Map([[0x14,0xaafd90],[0x16,0xab23cc],[0x21,0xaafcf8],[0x22,0xab23b4]]);
for (let type=-1;type<256;type++) {
  mem.setUint8(form+4,type);
  w.enter(0x50f8e0);
  const sp=r[4];
  mem.setUint32(sp+4,type<0?0:form,true);
  r[3]=31;
  r.set([51,61,71],5);
  let status=0;
  for (let i=0;i<24 && w.pc()!==0x96183e && !status;i++) status=w.run(1);
  if (casts.has(type)) {
    assert.deepEqual([status,w.pc()],[0,0x96183e]);
    assert.deepEqual(Array.from({length:5},(_,i)=>mem.getUint32(r[4]+4+4*i,true)),
      [form,0,0xaaf688,casts.get(type),0]);
  } else {
    assert.deepEqual([status,w.st0(),...r.slice(3)],[1,type===0x1a?100:0,31,sp+8,51,61,71]);
  }
}
console.log('257 translated equipment dispatch checks passed');
