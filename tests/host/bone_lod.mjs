// Exercise the extra-data reader and the controller's link and post-link
// passes on synthetic buffers in guest memory.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const {createRuntime}=await import('../../web/host/runtime.mjs');
const json=async file=>JSON.parse(await readFile(file));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>view.getUint32(p,true),put=(p,v)=>view.setUint32(p,v,true);
const bound=0x19000000,nif=bound+128,io=nif+1024,buffer=io+128,ctrl=buffer+256;
function run(p,pc,...args) {
  w.enter(pc);
  const sp=r[4];
  r[1]=p;
  args.forEach((x,i)=>put(sp+4+4*i,x));
  const status=rt.run({blockBudget:5000}).reason;
  assert.deepEqual([status,r[4]],['returned',sp+4+4*args.length],'stop at '+w.pc().toString(16));
  return r[0];
}
const slot=(p,i,...args)=>run(p,get(get(p)+4*i),...args);
run(io,0x811150,0);
put(io+12,buffer);
put(io+20,28);
put(io+24,28);
put(nif,0xa3c538);
put(nif+0xd8,0x14000005);
put(nif+0x21c,io);
put(nif+0x220,io);
put(bound,0xa407b8);
assert.equal(slot(bound,1),0xb497a4);
const values=[-6.25,0.5,1024,1,2.5,0.125];
put(bound+36,0xbcabdaef);
put(buffer+28,0xddeeff00);
values.forEach((v,i)=>view.setFloat32(buffer+4+i*4,v,true));
slot(bound,7,nif);
assert.deepEqual([get(io+16),get(bound+8),get(bound+36)],[28,0,0xbcabdaef]);
assert.deepEqual(values.map((_,i)=>view.getFloat32(bound+12+i*4,true)),values);
for (let i=0;i<28;i+=4) put(buffer+i,0x12345678);
put(io+20,0);
slot(bound,10,nif);
assert.deepEqual([get(io+20),get(buffer),get(buffer+28)],[28,0,0xddeeff00]);
assert.deepEqual(values.map((_,i)=>view.getFloat32(buffer+4+i*4,true)),values);
console.log('BSBound center and half extents round trip passed');

const groups=ctrl+128,links=ctrl+512,objects=links+128,base=objects+128;
const node=i=>base+512*i;
put(ctrl+84,0x12345678);
assert.equal(run(ctrl,0x76f810),ctrl);
assert.deepEqual([get(ctrl),slot(ctrl,1),get(ctrl+60),get(ctrl+64),get(ctrl+72),get(ctrl+80),get(ctrl+84)],
  [0xa41cf8,0xb49df0,0xffffffff,0,0,0x10000,0x12345678]);
const choose=i=>run(ctrl,0x76f8a0,i)&255;
assert.equal(choose(0),0);
put(ctrl+64,4);
put(ctrl+72,groups);
put(ctrl+76,0x40004);
put(nif+0x224,links);
put(nif+0x1f0,objects);
put(links,0xffffffff);
put(links+4,0xffffffff);
let count=2;
for (let i=0;i<4;i++) {
  const group=groups+32+64*i;
  put(groups+4*i,group);
  put(group,group+16);
  put(group+4,3);
  put(group+8,3);
  put(group+28,0xfeedabcd);
  for (const index of [2*i,-1,2*i+1]) {
    put(links+4*count++,index);
    if (index>=0) put(objects+4*index,node(index));
  }
}
slot(ctrl,8,nif);
assert.equal(get(nif+0x230),count);
for (let i=0;i<4;i++) {
  const p=get(get(groups+4*i));
  assert.deepEqual([0,4,8,12].map(j=>get(p+j)),[node(i*2),0,node(i*2+1),0xfeedabcd]);
}
function check(level) {
  assert.equal(get(ctrl+60),level>>>0);
  for (let i=0;i<8;i++) {
    const enabled=level>=0 && i>=level*2;
    assert.equal(get(node(i)+256),enabled?0xfff0a5a7:0xfff0a5a5);
  }
}
for (let i=0;i<8;i++) put(node(i)+256,0xfff0a5a5);
put(ctrl+60,2);
slot(ctrl,15,nif);
check(2);
for (const level of [3,1,0,2,-1,0,3]) {
  assert.equal(choose(level),1);
  check(level);
  for (const invalid of [level,-2,4,0x7fffffff]) {
    assert.equal(choose(invalid),0);
    check(level);
  }
}
console.log('bone group links, null entries, post-link and LOD masks passed');
