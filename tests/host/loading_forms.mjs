// Loading screen predicate. Drive all type bytes with a one-element
// form-ID list. Stop before helpers that require a live world or cell.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true);
const owner=0x9000000,form=owner+128,record=form+128;
put(owner+0x2c,record);
put(owner+0x30,0);
put(record,12345);
function check(type,id) {
  mem.setUint8(form+4,type);
  put(form+12,id);
  w.enter(0x4efb70);
  const sp=regs[4];
  regs[1]=owner;
  regs[3]=31;
  regs[5]=51;
  regs[6]=61;
  regs[7]=71;
  put(sp+4,form);
  const helper=type===0x30?0x4c0680:type>=0x31 && type<=0x33?0x4a7af0:0;
  let status=0;
  for (let step=0;step<40 && !status && w.pc()!==helper;step++) status=w.run(1);
  if (helper) {
    assert.deepEqual([status,w.pc(),regs[1],regs[4]],[0,helper,form,sp-24]);
  } else {
    assert.deepEqual([status,regs[0]&255,...regs.slice(3)],
      [1,+(type===0x35 && id===12345),31,sp+8,51,61,71]);
  }
}
for (let type=0;type<256;type++) check(type,12345);
check(0x35,23456);
console.log('257 translated loading form dispatch checks passed');
