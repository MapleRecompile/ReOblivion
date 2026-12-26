// Exercise the translated factory on both sides of the allocator call.
// Model allocation with a guarded payload or a null return.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../../web/host/runtime.mjs';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
const {view,registers:r}=rt;
const get=p=>view.getUint32(p,true);
const obj=0x9000000;
for (const [factory,size,table,fields] of [
  [0x767ee0,44,0xa2499c,[8,12,16,20,28,32,36,40]],
  [0x76ad80,72,0xa41880,[8,68]],
  [0x768860,16,0xa417e8,[12]]
]) for (const result of [obj,0]) {
  rt.guest.fill(0xad,obj-4,obj+size+4);
  w.enter(factory);
  const sp=r[4],live=get(0xb493c8);
  r[6]=61;
  r[7]=71;
  for (let i=0;i<10 && w.pc()!==0x401ea0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(r[4]+4)],[0x401ea0,size]);
  const resume=get(r[4]),frame=r[4]+4;
  w.enter(resume);
  r[4]=frame;
  r[0]=result;
  r[7]=71;
  assert.equal(rt.run().reason,'returned');
  assert.deepEqual([r[0],r[4],r[6],r[7]],[result,sp+4,61,71]);
  assert.equal(get(0xb493c8),live+Number(!!result));
  assert.deepEqual([get(obj-4),get(obj+size)],[0xadadadad,0xadadadad]);
  if (!result) assert.ok(rt.guest.subarray(obj,obj+size).every(b=>b===0xad));
  else {
    assert.equal(get(obj),table);
    for (const off of [4,...fields]) assert.equal(get(obj+off),0);
    if (size===44) assert.equal(get(obj+24),0xffffffff);
  }
}
console.log('skin instance, data and partition factories passed');
