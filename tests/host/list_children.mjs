// Execute the Havok list population, key iteration and destructor on
// a borrowed child array. Child pointers and filters occupy adjacent words.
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
const list=0x19000000,pairs=list+128,children=pairs+1024,filters=children+512,base=filters+512;
function call(pc,...args) {
  w.enter(pc);
  r[1]=list;
  const sp=r[4];
  args.forEach((v,i)=>put(sp+4+i*4,v));
  const status=w.run(4096);
  assert.deepEqual([status,r[4]],[1,sp+4+args.length*4],'stop '+w.pc().toString(16));
  return r[0];
}
const slot=(i,...args)=>call(get(get(list)+4*i),...args);
for (const n of [0,1,2,9,64]) for (const useFilters of [false,true]) {
  assert.equal(call(0x7b6090,0,0),list);
  assert.equal(get(list),0xa4b0ac);
  assert.equal(slot(2),12);
  put(list+16,pairs);
  put(list+24,0x80000000+n);
  put(pairs-4,0xdeadbeef);
  put(pairs+8*n,0xbaadf00d);
  for (let i=0;i<n;i++) {
    const p=base+i*32;
    put(children+4*i,p);
    put(filters+4*i,0xf9000000+i*19);
    put(p+4,i%2?0x10020:0x10000);
  }
  call(0x7b5f60,children,n,useFilters?filters:0);
  assert.equal(get(list+20),n);
  let key=slot(8);
  for (let i=0;i<n;i++) {
    assert.equal(key,i);
    const p=base+i*32;
    assert.equal(slot(10,key,0),p);
    assert.equal(get(p+4),i%2?0x20020:0x10000);
    assert.equal(slot(11,key),useFilters?get(filters+4*i):0);
    call(0x7b5f40,key,0x85000000+i);
    assert.equal(slot(11,key),0x85000000+i);
    assert.equal(slot(10,key,0),p);
    key=slot(9,key);
  }
  if (n) assert.equal(key,0xffffffff);
  assert.equal(slot(9,n),0xffffffff);
  slot(0,0);
  for (let i=0;i<n;i++) assert.equal(get(base+32*i+4),i%2?0x10020:0x10000);
  assert.deepEqual([get(pairs-4),get(pairs+8*n)],[0xdeadbeef,0xbaadf00d]);
}
console.log('shape list keys, filter pairs, child retain and destructor passed');
