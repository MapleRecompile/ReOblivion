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
  [0x72d440,20,0xa120c4,0xb48dc8],
  [0x766c10,20,0xa21dec,0xb49cd4],
  [0x792d10,16,0xa44e10,0xb4ba7c],
  [0x75a3d0,16,0xa12684,0xb4983c],
  [0x791ef0,16,0xa44cd8,0xb4ba70],
  [0x790490,16,0xa44980,0xb4ba40],
  [0x756c60,20,0xa11e3c,0xb497f4],
  [0x79a300,20,0xa458e8,0xb4bb10],
  [0x733e50,20,0xa21bb4,0xb492e0],
  [0x793ad0,16,0xa45030,0xb4ba94],
  [0x791b10,16,0xa44c20,0xb4ba64],
  [0x797390,20,0xa45690,0xb4bae4],
  [0x7662d0,20,0xa21b14,0xb49cc8]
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
  if (bytes>16) assert.equal(get(obj+16),0);
  if (bytes===28) assert.equal(get(obj+24),0);
}
console.log(classes.length,'ordinary collision factory layouts passed');

// For the rigid body the guest places the alignment delta before the data.
const raw=obj+512,flag=obj+128,nif=obj+1024,stream=nif+1024,storage=stream+128;
const memory=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
w.enter(0x811150);
regs[1]=stream;
put(regs[4]+4,0);
finish(regs[4],1);
put(nif+0x21c,stream);
put(stream+12,storage);
for (const [index,size] of [[0,48],[1,28],[2,224],[4,32],[9,8],[10,80],[11,80],[14,48],[15,16]]) {
  const table=classes[index][2],aligned=[2,4,10,11,14].includes(index);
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
    if (index===14) {
      assert.equal(get(payload+8),0xa45730);
      for (const k of [32,36,40]) assert.equal(get(payload+k),0x3f800000);
    }
    if (size===80) {
      assert.equal(payload%16,0);
      for (let i=0;i<16;i++)
        assert.equal(get(payload+16+4*i),[0,5,10].includes(i)?0x3f800000:0);
    }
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

// Drive LoadBinary and LinkObject on the original collision object. Its
// two references are queued around a two-byte flags field in the stream.
const links=storage+384,objects=links+64,node=objects+64,body=node+512;
put(nif+0xd8,0x14000005);
put(nif+0x224,links);
put(nif+0x228,2);
put(nif+0x1f0,objects);
put(objects+4,node);
put(objects+12,body);
put(body,classes[2][2]);
put(body+8,0);
put(obj,classes[3][2]);
put(obj+16,0);
put(body+4,3);
for (const [parent,target] of [[1,3],[1,3],[0xffffffff,0xffffffff]]) {
  put(nif+0x22c,0);
  put(nif+0x230,0);
  put(stream+16,0);
  put(stream+20,10);
  put(stream+24,10);
  put(storage,parent);
  mem.setUint16(storage+4,0xa541,true);
  put(storage+6,target);
  put(obj+12,0xabbc0000);
  put(node+0x100,0xabcd0091);
  put(links+8,0xfeedface);
  invoke(7,nif);
  assert.deepEqual([get(stream+16),get(obj+12),get(nif+0x22c),get(links),get(links+4),get(links+8)],
    [10,0xabbca541,2,parent,target,0xfeedface]);
  invoke(8,nif);
  const attached=target!==0xffffffff;
  assert.deepEqual([get(nif+0x230),get(obj+8),get(obj+16),get(body+4),get(node+0x100)],
    [2,attached?node:0,attached?body:0,attached?4:3,attached?0xabcd0087:0xabcd0091]);
}
console.log('collision flags, node links and rigid body retain, repeat and release passed');

// The six constraint payloads have separate vtables preceding the pointer.
for (const [index,vptr] of [[5,0xa44ea4],[6,0xa127a0],[7,0xa44d6c],[8,0xa44a14],
                            [12,0xa450c4],[13,0xa44cb4]]) {
  memory.fill(0xbc,raw-4,raw+24);
  put(obj,classes[index][2]);
  put(obj+8,0);
  put(obj+12,0);
  put(raw-4,42);
  put(raw+20,43);
  put(flag,0xabababab);
  assert.equal(invoke(26),20);
  w.enter(get(get(obj)+29*4));
  regs[1]=obj;
  const before=regs[4];
  put(before+4,flag+1);
  allocate(20,raw);
  assert.equal(finish(before,1),raw+4);
  assert.deepEqual([get(flag),get(obj+12)],[0xabab01ab,raw+4]);
  assert.deepEqual(Array.from({length:7},(_,i)=>get(raw-4+4*i)),[42,vptr,0,1,0,0,43]);
  assert.equal(invoke(29,flag+1),raw+4);
  assert.equal(get(flag),0xabab00ab);
}

// Supply all possible residues at allocation. Stop before the guest heap
// deallocates our synthetic block and verify the original pointer argument.
for (let shift=0;shift<16;shift++) {
  const p=raw+shift,aligned=raw+16;
  memory.fill(0xbc,p-4,p+84);
  w.enter(0x76ee60);
  const sp=regs[4];
  allocate(80,p,true);
  assert.equal(finish(sp),aligned);
  assert.equal(memory[aligned-1],16-shift);
  assert.deepEqual([get(aligned),get(aligned+8),get(aligned+12),get(aligned+24)],[0xa41bc8,0,0,0]);
  w.enter(get(get(aligned)));
  regs[1]=aligned;
  put(regs[4]+4,1);
  for (let i=0;i<256 && w.pc()!==0x401dd0;i++) {
    const step=rt.step(1);
    assert.ok(step.handled || step.reason==='budget','stop '+w.pc().toString(16)+' '+step.reason);
  }
  assert.deepEqual([w.pc(),get(regs[4]),regs[1],get(regs[4]+4)],[0x401dd0,0x76e8a6,0xaae940,p]);
  assert.deepEqual([get(p-4),get(p+80)],[0xbcbcbcbc,0xbcbcbcbc]);
}
console.log('constraint backing pointer and all 16 rigid body aligned releases passed');

// bhkTransformShape consumes the link before its 80-byte payload. Stop at
// native construction to inspect the resolved Havok child, not its wrapper.
function until(pc) {
  for (let i=0;i<512 && w.pc()!==pc;i++) {
    const step=rt.step(1);
    assert.ok(step.handled || step.reason==='budget','stop '+w.pc().toString(16)+' '+step.reason);
  }
  assert.equal(w.pc(),pc);
}
function startSlot(index,arg) {
  w.enter(get(get(obj)+index*4));
  regs[1]=obj;
  put(regs[4]+4,arg);
}
put(obj,0xa21bb4);
put(obj+8,0);
put(objects+4,node);
put(node+8,body);
const payload=raw+16;
for (const [index,material] of [[1,20],[0xffffffff,31]]) {
  put(obj+12,payload);
  put(nif+0x22c,0);
  put(nif+0x230,0);
  put(stream+16,0);
  put(stream+20,84);
  put(stream+24,84);
  put(storage,index);
  put(storage+4,material);
  put(storage+8,0xdeadbeef);
  put(links+4,0xabababab);
  for (let i=0;i<18;i++) put(storage+12+4*i,0xabc00000+i);
  invoke(7,nif);
  assert.deepEqual([get(stream+16),get(nif+0x22c),get(links),get(links+4)],[84,1,index,0xabababab]);
  assert.deepEqual([get(obj+16),get(payload),get(payload+4)],[material<31?material:0,0,0]);
  assert.deepEqual(memory.slice(payload+8,payload+80),memory.slice(storage+12,storage+84));
  startSlot(8,nif);
  until(0x734340);
  assert.deepEqual([regs[1],get(regs[4]+4),get(nif+0x230),get(payload+4)],
    [obj,payload,1,index===1?body:0]);
}
for (let shift=0;shift<16;shift++) {
  put(obj+12,0);
  startSlot(29,flag);
  const sp=regs[4];
  allocate(96,raw+shift,true);
  assert.equal(finish(sp,1),payload);
  invoke(25,0);
  assert.equal(get(obj+12),payload);
  startSlot(25,1);
  until(0x401dd0);
  assert.deepEqual([regs[1],get(regs[4]+4)],[0xaae940,raw+shift]);
}
console.log('transform shape child links, material bounds, payload and release passed');
