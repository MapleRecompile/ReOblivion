// Exercise NiStream's real memory callbacks with a fixed-size guest buffer.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const bytes=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=a=>mem.getUint32(a,true),put=(p,v)=>mem.setUint32(p,v,true);
const stream=0x9000000,storage=stream+64,dest=storage+128,source=dest+128;
function call(pc,pop,...args) {
  w.enter(pc);
  const sp=r[4];
  r[1]=stream;
  args.forEach((v,i)=>put(sp+4+4*i,v));
  let status=0;
  for (let i=0;i<2000 && !status;i++) status=w.run(1);
  assert.deepEqual([status,r[4]],[1,sp+4+pop]);
  return r[0];
}
call(0x811150,4,0);
const read=get(stream+4),write=get(stream+8);
assert.deepEqual([read,write],[0x811070,0x811090]);
put(stream+12,storage);
bytes.fill(0xad,storage-4,dest+100);
assert.equal(call(0x70c580,4,0xa3c510),0);
assert.equal(get(stream+20),0);
const header=bytes.slice(0xa3c510,bytes.indexOf(0,0xa3c510));
put(stream+24,header.length+13);
assert.equal(call(0x70c580,4,0xa3c510),header.length);
const tail=Uint8Array.from({length:13},(_,i)=>i*19);
bytes.set(tail,source);
assert.equal(call(write,0,stream,source,tail.length,0,0),tail.length);
const expected=Uint8Array.from([...header,...tail]);
assert.equal(get(stream+20),expected.length);
assert.equal(get(stream+16),0);
assert.deepEqual(bytes.slice(storage,storage+expected.length),expected);
assert.equal(call(read,0,stream,dest,3,0,0),3);
assert.equal(call(read,0,stream,dest+3,100,0,0),expected.length-3);
assert.equal(call(read,0,stream,dest,1,0,0),0);
assert.equal(get(stream+16),expected.length);
assert.deepEqual(bytes.slice(dest,dest+expected.length),expected);
for (const p of [storage,dest]) {
  assert.equal(get(p-4),0xadadadad);
  assert.equal(get(p+expected.length),0xadadadad);
}
console.log('native stream header, exact fill, short read and EOF passed');

// Run the actual material writer, including the base name length, extra
// object count and null controller link, using a real NiStream vtable.
const nif=stream+1024,material=nif+1024;
put(nif,0xa3c538);
put(nif+0x220,stream);
put(material,0xa3ae20);
for (let i=0;i<14;i++) mem.setFloat32(material+0x104+i*4,(i+1)/16,true);
for (const name of ['', 'skin']) {
  bytes.set(new TextEncoder().encode(name+'\0'),source);
  put(material+8,name?source:0);
  put(stream+20,0);
  const length=12+name.length+56;
  put(stream+24,length);
  bytes.fill(0xad,storage,storage+length+4);
  w.enter(get(get(material)+40));
  const sp=r[4];
  r[1]=material;
  put(sp+4,nif);
  let status=0;
  for (let i=0;i<2000 && !status;i++) status=w.run(1);
  assert.deepEqual([status,r[4],get(stream+20)],[1,sp+8,length]);
  assert.equal(get(storage),name.length);
  assert.deepEqual(bytes.slice(storage+4,storage+4+name.length),bytes.slice(source,source+name.length));
  assert.equal(get(storage+4+name.length),0);
  assert.equal(get(storage+8+name.length),0xffffffff);
  assert.deepEqual(bytes.slice(storage+12+name.length,storage+length),
    bytes.slice(material+0x104,material+0x13c));
  assert.equal(get(storage+length),0xadadadad);
}
console.log('material name, links, colors and scalar serialization passed');
