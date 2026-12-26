// Enter the original NiStream factories. Supply only the storage requested
// at the common allocator and verify the completed object's final table.
import {createRuntime} from '../../web/host/runtime.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true),get=p=>mem.getUint32(p,true);
const obj=0x19000000;
function finish(sp,words=0) {
  const stop=rt.run({blockBudget:512});
  assert.equal(stop.reason,'returned','unexpected stop at '+w.pc().toString(16));
  assert.equal(regs[4],sp+4*(words+1));
  return regs[0];
}
function allocate(bytes,base) {
  for (let i=0;i<20 && w.pc()!==0x401ea0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(regs[4]+4)],[0x401ea0,bytes]);
  const saved=regs.slice();
  w.enter(get(regs[4]));
  regs.set(saved);
  regs[4]+=4;
  regs[0]=base;
}
function invoke(slot,...args) {
  w.enter(get(get(obj)+slot*4));
  regs[1]=obj;
  const sp=regs[4];
  args.forEach((v,i)=>put(sp+4+i*4,v));
  return finish(sp,args.length);
}
const classes=[
  [0x75e000,20,0xa21c54,0xb49848],
  [0x733280,20,0xa3d030,0xb492d4],
  [0x736280,28,0xa12154,0xb492fc],
  [0x72d440,20,0xa120c4,0xb48dc8]
];
for (const [entry,bytes,table,descriptor] of classes) {
  for (let i=-4;i<=bytes;i+=4) put(obj+i,0xabababab);
  w.enter(entry);
  const sp=regs[4];
  allocate(bytes,obj);
  assert.equal(finish(sp),obj);
  assert.deepEqual([get(obj-4),get(obj),get(obj+bytes)],[0xabababab,table,0xabababab]);
  assert.equal(invoke(1),descriptor);
  assert.equal(get(obj+8),0);
  if (table===0xa120c4) assert.equal(mem.getUint16(obj+12,true),0x41);
  else assert.equal(get(obj+12),0);
  assert.equal(get(obj+16),0);
  if (bytes===28) assert.equal(get(obj+24),0);
}
console.log('capsule, list, rigid body and collision object factory layouts passed');
