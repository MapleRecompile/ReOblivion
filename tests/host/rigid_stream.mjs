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
function allocate(bytes,base,aligned=false) {
  const allocator=aligned?0x401db0:0x401ea0;
  for (let i=0;i<20 && w.pc()!==allocator;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(regs[4]+4)],[allocator,bytes]);
  if (aligned) assert.deepEqual([regs[1],get(regs[4]+8)],[0xaae940,1]);
  const saved=regs.slice();
  w.enter(get(regs[4]));
  regs.set(saved);
  regs[4]+=aligned?12:4;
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

// For the rigid body the guest places the alignment delta before the data.
const raw=obj+512,flag=obj+128,nif=obj+1024,stream=nif+1024,storage=stream+128;
const memory=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
w.enter(0x811150);
regs[1]=stream;
put(regs[4]+4,0);
finish(regs[4],1);
put(nif+0x21c,stream);
put(stream+12,storage);
for (const [index,size] of [48,28,224].entries()) {
  const table=classes[index][2],aligned=index===2;
  put(obj,table);
  put(obj+8,0);
  assert.equal(invoke(26),size);
  for (let offset=0;offset<(aligned?16:1);offset++) {
    const base=raw+offset,payload=aligned?raw+16:raw;
    put(obj+12,0);
    const alloc=size+(aligned?16:0);
    memory.fill(0xbc,base-4,base+alloc+4);
    put(flag,0xabababab);
    w.enter(get(table+29*4));
    regs[1]=obj;
    const sp=regs[4];
    put(sp+4,flag+1);
    allocate(alloc,base,aligned);
    assert.equal(finish(sp,1),payload);
    assert.deepEqual([get(obj+12),get(flag),get(base-4),get(base+alloc)],
      [payload,0xabab01ab,0xbcbcbcbc,0xbcbcbcbc]);
    if (aligned) assert.equal(memory[payload-1],16-offset);
    if (index===1) assert.deepEqual(Array.from({length:7},(_,i)=>get(payload+i*4)),
      [0,0,0,0x80000000,0,0,0x80000000]);
    assert.equal(invoke(29,flag+1),payload);
    assert.equal(get(flag),0xabab00ab);
  }
  const payload=get(obj+12);
  // Version 6 or newer selects the direct copy path in the rigid reader.
  for (const version of [6,11]) {
    put(nif+4,version);
    put(stream+16,0);
    put(stream+20,size+7);
    put(stream+24,size+7);
    const source=Uint8Array.from({length:size+7},(_,i)=>i*23+version);
    memory.set(source,storage);
    const prefix=get(payload-4);
    memory.fill(0x91,payload,payload+size+4);
    assert.equal(invoke(27,nif),size);
    assert.deepEqual([get(stream+16),get(payload-4),get(payload+size)],[size,prefix,0x91919191]);
    assert.deepEqual(memory.slice(payload,payload+size),source.slice(0,size));
  }
}
console.log('collision payload creation, alignment, cache and bounded NiStream reads passed');
