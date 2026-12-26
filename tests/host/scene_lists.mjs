// Run both embedded list release methods with the real shared free list.
// For the last reference, inspect the deleting destructor call before entry.
import {createRuntime} from '../../web/host/runtime.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
const {view,registers:r}=rt;
const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
const list=0x9000000,node=list+64,payload=list+128;
w.enter(Number(imports.find(i=>i.name==='InitializeCriticalSection').stubVA));
const resume=0x86709e;
put(r[4],resume);
put(r[4]+4,0xad7f00);
assert.equal(rt.step(1).handled,true);
assert.equal(w.pc(),resume);
for (const table of [0xa58d98,0xa58db0]) for (const refs of [0,2,1]) {
  put(list,table);
  put(node,123);
  put(node+4,456);
  put(node+8,refs?payload:0);
  put(payload,0xa58d98);
  put(payload+4,refs);
  put(0xad7ef0,node+32);
  w.enter(get(get(list)+8));
  const sp=r[4];
  r[1]=list;
  put(sp,resume);
  put(sp+4,node);
  for (let i=0;i<50 && w.pc()!==get(get(payload)) && w.pc()!==resume;i++) {
    const stop=rt.step(1);
    assert.ok(stop.handled || stop.reason==='budget',stop.reason);
  }
  assert.equal(get(payload+4),Math.max(0,refs-1));
  if (refs===1) {
    assert.deepEqual([w.pc(),r[1],get(r[4]),get(r[4]+4)],[0x8671c0,payload,0x86a45a,1]);
    assert.equal(get(0xad7ef0),node+32);
  } else {
    assert.equal(w.pc(),resume);
    assert.deepEqual([get(0xad7ef0),get(node),get(node+4),get(node+8),r[4]],[node,node+32,0,0,sp+8]);
    assert.deepEqual([get(0xad7f78),get(0xad7f7c),get(0xad7f08)],[0,0,0]);
  }
}
console.log('translated scene list release, destructor dispatch and pool links passed');
