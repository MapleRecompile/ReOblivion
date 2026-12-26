// Full NiMorphData stream round trip. Supply a guarded block only at each
// original allocator call. The controller resolves names through its vtable.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const v=new DataView(w.memory.buffer,w.guest(),w.capacity());
const bytes=new Uint8Array(v.buffer,v.byteOffset,v.byteLength);
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>v.getUint32(p,true),put=(p,x)=>v.setUint32(p,x,true);
const obj=0x19000000,ctrl=obj+128,nif=ctrl+128,stream=nif+1024,src=stream+128,dest=src+2048;
let allocations=[];
function invoke(p,pc,...args) {
  w.enter(pc);
  const sp=r[4];
  r[1]=p;
  args.forEach((x,i)=>put(sp+4+i*4,x));
  let status=0;
  for (let i=0;i<5000 && !status;i++) {
    if (w.pc()===0x401ea0) {
      const [addr,size]=allocations.shift();
      assert.equal(get(r[4]+4),size);
      bytes.fill(0xcd,addr-4,addr+size+4);
      const saved=r.slice();
      w.enter(get(r[4]));
      r.set(saved);
      r[4]+=4;
      r[0]=addr;
    }
    status=w.run(1);
  }
  assert.deepEqual([status,r[4]],[1,sp+4+args.length*4],'stop '+w.pc().toString(16));
  return r[0];
}
const slot=(p,i,...args)=>invoke(p,get(get(p)+4*i),...args);
put(nif,0xa3c538);
put(nif+4,11);
put(nif+0xd8,0x14000005);
put(nif+0x21c,stream);
put(nif+0x220,stream);
put(ctrl,0xa3e478);
assert.equal(slot(ctrl,29),0);
put(ctrl+80,obj);
const table=dest+2048;
for (const [count,vertices] of [[1,1],[3,7],[4,17]]) for (const relative of [0,1]) {
  invoke(stream,0x811150,0);
  const blocks=[[table,4+count*12]];
  put(src,count);
  put(src+4,vertices);
  bytes[src+8]=relative;
  let pos=src+9;
  for (let j=0;j<count;j++) {
    const name='test'+j;
    put(pos,name.length);
    bytes.set(new TextEncoder().encode(name),pos+4);
    pos+=4+name.length;
    const label=table+256+512*j;
    blocks.push([label,name.length+1],[label+64,12*vertices]);
    for (let i=0;i<vertices*3;i++,pos+=4) v.setFloat32(pos,(i-j*47)/16,true);
  }
  const size=pos-src;
  put(stream+12,src);
  put(stream+16,0);
  put(stream+20,size);
  put(stream+24,size);
  put(obj,0xa42b10);
  allocations=blocks.slice();
  slot(obj,7,nif);
  assert.equal(allocations.length,0);
  assert.deepEqual([get(stream+16),get(obj+8),get(obj+12),get(obj+16),bytes[obj+20]],
    [size,count,vertices,table+4,relative]);
  assert.equal(slot(ctrl,29)&65535,count);
  for (let j=0;j<count;j++) {
    const name=slot(ctrl,30,j);
    assert.equal(name,blocks[1+2*j][0]);
    assert.equal(new TextDecoder().decode(bytes.subarray(name,name+6)),'test'+j+'\0');
    assert.equal(get(table+4+j*12),name+64);
  }
  bytes.fill(0x93,dest-4,dest+size+4);
  put(stream+12,dest);
  put(stream+20,0);
  slot(obj,10,nif);
  assert.deepEqual([get(dest-4),get(stream+20),get(dest+size)],[0x93939393,size,0x93939393]);
  assert.deepEqual(bytes.subarray(dest,dest+size),bytes.subarray(src,src+size));
  for (const [addr,n] of blocks) assert.deepEqual([get(addr-4),get(addr+n)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('six morph data round trips, relative flags, names and vertex storage passed');
