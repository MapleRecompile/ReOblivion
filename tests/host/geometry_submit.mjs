// Exercise both real geometry wrappers up to the renderer call. The geometry
// and renderer memory are fixtures. Dispatch and state checks run in Wasm.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=a=>mem.getUint32(a,true),put=(p,v)=>mem.setUint32(p,v,true);
const geometry=0x9000000,renderer=geometry+2048;
put(renderer,0xa36bf0);
put(geometry+12,0);
put(geometry+0x200,0x12345678);
put(geometry+0x204,0x34567890);
let checks=0;
for (const strips of [false,true]) for (const second of [0,1]) {
  put(geometry,strips?0xa3e830:0xa3e100);
  const entry=get(get(geometry)+132+4*second);
  const submit=get(get(renderer)+0x160+8*second+(strips?4:0));
  assert.equal(submit,second?(strips?0x6ce2a0:0x6ce090):0x6cdf80);
  for (const a of [0,1,2]) for (const b of [0,1,2]) for (const enabled of [0,1,2]) {
    put(renderer+12,0);
    put(renderer+16,0);
    put(renderer+0x200,a);
    put(renderer+0x204,b);
    mem.setUint8(renderer+0x20c,enabled);
    w.enter(entry);
    const sp=regs[4];
    regs[1]=geometry;
    regs[6]=123;
    regs[7]=345;
    put(sp+4,renderer);
    let status=0;
    for (let step=0;step<30 && !status && w.pc()!==submit;step++) status=w.run(1);
    assert.deepEqual([get(renderer+12),get(renderer+16)],[0x12345678,0x34567890]);
    if ((a===1 || b===1) && enabled===1) {
      assert.deepEqual([status,w.pc(),regs[1],regs[4],get(regs[4]),get(regs[4]+4)],
        [0,submit,renderer,sp-16,entry+56,geometry]);
    } else assert.deepEqual([status,regs[4],regs[6],regs[7]],[1,sp+8,123,345]);
    checks++;
  }
}
console.log(checks,'translated triangle list and strip render gates passed');

// Both clone slots must allocate a fresh geometry of the same concrete
// type, then pass the new pointer and the original context to the copy.
for (const table of [0xa3e100,0xa3e830]) {
  const dest=geometry+4096,context=geometry+8192;
  put(geometry,table);
  w.enter(get(table+24));
  regs[1]=geometry;
  put(regs[4]+4,context);
  for (let i=0;i<10 && w.pc()!==0x401ea0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(regs[4]+4),regs[7]],[0x401ea0,0x280,geometry]);
  // Supply a synthetic allocation and verify the base constructor receiver.
  const frame=regs[4]+4;
  w.enter(get(frame-4));
  regs[4]=frame;
  regs[7]=geometry;
  regs[0]=dest;
  for (let i=0;i<10 && w.pc()!==0x741530;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),regs[1],regs[6]],[0x741530,dest,dest]);
  // Resume at the concrete vptr store after base construction.
  const after=regs[4]+4;
  w.enter(get(after-4));
  regs[4]=after;
  regs[6]=dest;
  regs[7]=geometry;
  for (let i=0;i<10 && w.pc()!==0x7718f0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(dest),regs[1],get(regs[4]+4),get(regs[4]+8)],
    [0x7718f0,table,geometry,dest,context]);
}
console.log('triangle clone allocator, constructor and copy arguments passed');

// Exercise the geometry data slot separately from the render wrappers.
// Compare all valid triangles, including odd-to-even strip boundaries.
const data=geometry+4096,lengths=data+128,indices=lengths+128,out=indices+1024;
let faces=0;
for (const strips of [false,true]) {
  const runs=[3,5,4,11,8];
  const values=Array.from({length:96},(_,i)=>(65535-i*1973)&65535);
  put(data,strips?0xa3e8d8:0xa3f038);
  put(data+0x48,strips?lengths:indices);
  put(data+0x4c,strips?indices:0);
  runs.forEach((n,i)=>mem.setUint16(lengths+i*2,n,true));
  values.forEach((n,i)=>mem.setUint16(indices+i*2,n,true));
  const triangles=[];
  if (strips) {
    let start=0;
    for (const size of runs) {
      for (let j=0;j<size-2;j++) {
        const [a,b,c]=values.slice(start+j,start+j+3);
        triangles.push(j%2?[b,a,c]:[a,b,c]);
      }
      start+=size;
    }
  } else for (let j=0;j<values.length;j+=3) triangles.push(values.slice(j,j+3));
  for (const [number,expected] of triangles.entries()) {
    w.enter(get(get(data)+96));
    const sp=regs[4];
    regs[1]=data;
    regs[3]=3;
    regs[6]=6;
    regs[7]=7;
    put(sp+4,number);
    for (let i=0;i<3;i++) {
      put(out+4*i,0xadadadad);
      put(sp+8+4*i,out+4*i);
    }
    let status=0;
    for (let i=0;i<32 && !status;i++) status=w.run(1);
    assert.deepEqual([status,regs[4],regs[3],regs[6],regs[7]],[1,sp+20,3,6,7]);
    assert.deepEqual([get(out),get(out+4),get(out+8)],expected.map(v=>0xadad0000+v));
    faces++;
  }
}
console.log(faces,'translated face triplets and strip winding passed');
