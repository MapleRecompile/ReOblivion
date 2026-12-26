// Invoke the guest comparison for all byte-sized form types. Equal keys
// stop at the secondary comparator, which needs live item metadata.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true),get=p=>mem.getUint32(p,true);
const list=0x19000000;
function node(index,type) {
  const p=list+256*(index+1);
  put(p,p+16);
  put(p+24,p+64);
  mem.setUint8(p+68,type);
  return p;
}
const keys=new Map([[0x13,4],[0x14,2],[0x15,8],[0x16,2],[0x19,6],[0x21,1],
  [0x22,1],[0x26,10],[0x27,9],[0x28,5],[0x2a,10]]);
const representatives=[0x21,0x14,0x13,0x28,0x19,0x15,0x27,0x26,0];
const rank=type=>keys.get(type)??11;
for (let i=0;i<256;i++) for (const j of representatives) {
  const a=node(0,i),b=node(1,j);
  w.enter(0x59c3e0);
  const sp=r[4];
  put(sp+4,a);
  put(sp+8,b);
  let status=0;
  for (let k=0;k<80 && !status && w.pc()!==0x577890;k++) status=w.run(1);
  const sign=Math.sign(rank(i)-rank(j));
  if (sign) assert.deepEqual([status,r[0]|0,r[4]],[1,sign,sp+4]);
  else assert.deepEqual([w.pc(),get(r[4]+4),get(r[4]+8)],[0x577890,a+16,b+16]);
}
// Drive the actual sort loop with all distinct ranks in several permutations.
for (let i=0;i<representatives.length;i++) {
  const order=representatives.map((_,j)=>representatives[(i+5*j)%representatives.length]);
  const pointers=order.map((type,index)=>node(index,type));
  pointers.forEach((p,j)=>put(list+j*4,p));
  put(list-4,123);
  const end=list+pointers.length*4;
  put(end,456);
  w.enter(0x4e4970);
  const sp=r[4];
  put(sp+4,list);
  put(sp+8,0x59c3e0);
  put(sp+12,pointers.length);
  let status=0;
  for (let k=0;k<100 && !status;k++) status=w.run(100);
  assert.deepEqual([status,r[4],get(list-4),get(end)],[1,sp+16,123,456]);
  assert.deepEqual(pointers.map((_,j)=>get(list+4*j)),
    representatives.map(type=>pointers[order.indexOf(type)]));
}
console.log('2304 inventory category comparisons and nine guest sort runs passed');
