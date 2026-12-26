// Run the original stream walk, geometry thunks and recursive field visit.
// The stream's insert method uses translated constant true/false leaves.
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
const stream=0x9000000,table=stream+1024,list=table+64,obj=list+64,child=obj+256;
put(stream,table);
put(stream+0x208,list);
put(obj+0x34,child);
put(child,0xa417e8);
for (const type of [0xa3f038,0xa3e8d8,0xa49800]) for (const count of [0,1,2]) {
  put(obj,type);
  put(list,obj);
  put(list+4,obj);
  put(stream+0x210,count);
  put(table+32,0x41ca28);
  w.enter(0x70dbf0);
  const sp=r[4];
  r[1]=stream;
  r[6]=66;
  r[7]=77;
  const visits=[];
  let status=0;
  for (let i=0;i<100 && !status;i++) {
    if (w.pc()===0x41ca28 || w.pc()===0x401500) {
      assert.equal(r[1],stream);
      visits.push(get(r[4]+4));
      // Reject the repeated parent. Its child should only be seen once.
      if (visits.length===2) put(table+32,0x401500);
    }
    status=w.run(1);
  }
  assert.deepEqual([status,r[4],r[6],r[7]],[1,sp+4,66,77]);
  assert.deepEqual(visits,[[],[obj,child],[obj,child,obj]][count]);
}
console.log('stream registration order and repeated object rejection passed');
