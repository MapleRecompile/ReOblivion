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

// Forward construction receives exactly three vectors. Only the allocation
// result is supplied by the test. The CRT iterator and byte copy run in Wasm.
const src=obj+0x2000,dst=src+128,payload=dst+128,copy=payload+512;
for (const sizes of [[0,0,0],[0,1,31],[17,0,5]]) {
  for (const [i,n] of sizes.entries()) {
    const p=src+i*16,start=payload+i*128;
    put(p+4,n?start:0);
    put(p+8,n?start+n:0);
    put(p+12,n?start+96:0);
    for (let j=0;j<n;j++) mem.setUint8(start+j,j*13+i);
  }
  const bytes=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
  bytes.fill(0xad,dst-4,dst+52);
  bytes.fill(0xad,copy-4,copy+384);
  w.enter(0x9639ca);
  const frame=r[4];
  [dst,src,16,3,0x54c2c0,0x94fba0].forEach((v,i)=>put(frame+4+i*4,v));
  let status=0,index=-1;
  for (let step=0;step<1024 && !status;step++) {
    if (w.pc()===0x54c2c0) {
      index++;
      assert.deepEqual([r[1],get(r[4]+4)],[dst+index*16,src+index*16]);
    }
    if (w.pc()===0x401ea0) {
      const saved=r.slice();
      assert.ok(sizes[index]);
      assert.equal(get(r[4]+4),sizes[index]);
      w.enter(get(r[4]));
      r.set(saved);
      r[4]+=4;
      r[0]=copy+index*128;
    }
    status=w.run(1);
  }
  assert.deepEqual([status,index,r[4]],[1,2,frame+28]);
  assert.deepEqual([get(dst-4),get(dst+48)],[0xadadadad,0xadadadad]);
  for (const [i,n] of sizes.entries()) {
    const p=dst+i*16,from=payload+i*128,to=copy+i*128;
    assert.deepEqual([get(p),get(p+4),get(p+8),get(p+12)],
      [0xadadadad,n?to:0,n?to+n:0,n?to+n:0]);
    const expected=bytes.slice(from,from+n);
    bytes.fill(0xff,from,from+n);
    assert.deepEqual(bytes.slice(to,to+n),expected);
    assert.deepEqual([get(to-4),get(to+n)],[0xadadadad,0xadadadad]);
  }
}
console.log('three-vector copy order, lengths and independent storage passed');
