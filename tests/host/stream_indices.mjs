import {createRuntime} from '../../web/host/runtime.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
// The map compares names through the original CRT's thread-local locale.
const services=[{words:n=>n==='GetStartupInfoA'?1:undefined,call:()=>({pending:'crt-ready'})}];
const rt=createRuntime(w,{layout,imports,services});
assert.equal(rt.run().reason,'crt-ready');
const {view,registers:r}=rt;
const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
const map=0x19000000,bucket=map+32,first=map+64,second=map+80,out=map+96;
const key=map+128,other=map+160,duplicate=map+192;
for (const [p,s] of [[key,'NiTriShapeData'],[other,'NiSkinData'],[duplicate,'NiTriShapeData']])
  rt.guest.set(new TextEncoder().encode(s+'\0'),p);
w.enter(Number(imports.find(i=>i.name==='InitializeCriticalSection').stubVA));
put(r[4],0x86709e);
put(r[4]+4,0xad7f00);
assert.equal(rt.step(1).handled,true);
function run(pc,...args) {
  w.enter(pc);
  r[1]=map;
  const sp=r[4];
  args.forEach((v,i)=>put(sp+4+4*i,v));
  const stop=rt.run();
  assert.equal(stop.reason,'returned',JSON.stringify([stop.reason,w.pc().toString(16)]));
  assert.equal(r[4],sp+4+4*args.length);
  return r[0]&255;
}
// Force both keys into a single bucket, then replace one by string value.
put(map,0xa3c5a8);
put(map+4,1);
put(map+8,bucket);
put(0xad7ef0,first);
put(first,second);
put(out,0xabcd0000);
assert.equal(run(0x70d820,key,out),0);
run(0x6e3b90,key,0);
run(0x6e3b90,other,0xffff);
assert.deepEqual([get(bucket),get(second),get(first),get(map+12)],[second,first,0,2]);
run(0x6e3b90,duplicate,0x12348001);
assert.deepEqual([get(first+4),get(first+8),get(map+12)],[duplicate,0x8001,2]);
for (const [name,index] of [[key,0x8001],[other,0xffff]]) {
  assert.equal(run(0x70d820,name,out),1);
  assert.equal(get(out),0xabcd0000+index);
}
put(map,0xa3c42c);
run(0x860ee0);
assert.deepEqual([get(bucket),get(map+12),get(0xad7ef0),get(first),get(second)],[0,0,first,second,0]);
for (const p of [first,second]) assert.deepEqual([get(p+4),get(p+8)],[0,0]);
assert.deepEqual([get(0xad7f78),get(0xad7f7c),get(0xad7f08)],[0,0,0]);
console.log('type name collisions, replacement, 16-bit lookup and pooled cleanup passed');
