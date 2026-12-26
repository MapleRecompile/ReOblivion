// Enter the guest motion selector and aligned heap adapter. Supply storage
// only at the common allocator. No motion methods are replaced.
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
const floats=(p,v)=>v.forEach((x,i)=>mem.setFloat32(p+i*4,x,true));
const read=(p,n=3)=>Array.from({length:n},(_,i)=>mem.getFloat32(p+i*4,true));
const word=x=>new Uint32Array(new Float32Array([x]).buffer)[0];
const heap=0x19000000,pos=heap+64,rotation=pos+16,tensor=pos+32,center=pos+96;
const raw=heap+512,obj=raw+16;
put(0xb49468,heap);
put(heap,0xa39ea0);
floats(pos,[3,-2,8,0]);
floats(rotation,[0,0,0,1]);
floats(center,[0.5,2,-1,0]);
function check(kind,table,diag,mass) {
  const sphere=table===0xa406b0 || table===0xa40728;
  const size=sphere?240:256;
  const [x,y,z]=diag;
  floats(tensor,[x,0,0,0,0,y,0,0,0,0,z,0]);
  for (let i=-4;i<=size;i+=4) put(obj+i,0xabababab);
  w.enter(0x750ef0);
  const sp=r[4];
  [kind,pos,rotation,word(mass),tensor,center,word(7),word(13)].forEach((v,i)=>put(sp+4+i*4,v));
  for (let i=0;i<30 && w.pc()!==0x401db0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(r[4]),get(r[4]+4),get(r[4]+8),get(r[4]+20)],
    [0x401db0,0x6f45a4,size+16,1,43]);
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=12;
  r[0]=raw;
  const status=w.run(5000);
  assert.deepEqual([status,r[0],r[4]],[1,obj,sp+4],'motion '+kind+' stop '+w.pc().toString(16));
  assert.deepEqual([get(obj-4),get(obj),get(obj+4),get(obj+size)],[0x10ababab,table,0x10000+size,0xabababab]);
  assert.deepEqual(read(obj+0xb4,2),[7,13]);
  assert.equal(mem.getUint16(obj+0xbe,true),20);
  assert.deepEqual(read(obj+0xd0,8),Array(8).fill(0));
  if (kind===6) return;
  assert.deepEqual(read(obj+0x90),read(center));
  for (const at of [0x50,0x60]) assert.deepEqual(read(obj+at),[3.5,0,7]);
  const inv=Math.fround(1/mass);
  assert.equal(read(obj+0xc0,1)[0],inv);
  if (sphere) assert.equal(read(obj+0xc4,1)[0],Math.fround(1/Math.max(...diag)));
  else assert.deepEqual(read(obj+0xf0,4),[...diag.map(x=>Math.fround(1/x)),inv]);
}
for (const mass of [0.25,1,3,13]) {
  for (const [k,t] of [[1,0xa4bd28],[2,0xa406b0],[3,0xa40728],[4,0xa4bd28],[5,0xa4bcb0],[6,0xa4bc00]]) {
    for (const d of [[2,5,9],[5,9,2],[9,2,5]]) check(k,t,d,mass);
  }
  check(1,0xa406b0,[4,4,4],mass);
}
console.log('76 motion selections, center offsets, inverse mass and inertia checks passed');
