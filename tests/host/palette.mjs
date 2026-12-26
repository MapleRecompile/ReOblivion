// The synthetic palette borrows keys so collision/replacement checks do
// not depend on an initialized game allocator. All lookups run in Wasm.
import {createRuntime} from '../../web/host/runtime.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
// Let the CRT initialize its thread-local locale before strcmp.
const services=[{dll:'kernel32.dll',words:n=>n==='GetPrivateProfileIntA'?4:undefined,
  call:()=>({pending:'profile checkpoint'})}];
const rt=createRuntime(w,{layout,imports,services});
let checkpoint;
for (let n=0;n<2048;n++) {
  const r=rt.run({blockBudget:65536});
  if (!['budget','call-budget'].includes(r.reason)) {checkpoint=r;break;}
}
assert.equal(checkpoint?.reason,'profile checkpoint');
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true);
const get=p=>mem.getUint32(p,true);
const p=0x25000000,buckets=p+32,first=p+256,second=p+272;
put(p,0xa3b270);
put(p+8,0xa3b238);
put(p+12,37);
put(p+16,buckets);
put(p+20,2);
// ASCII A and f differ by 37, so the second lookup must traverse a link.
const a=p+320,f=p+336,alias=p+352,missing=p+368;
put(a,65); put(f,102); put(alias,102); put(missing,97);
put(buckets+4*(65%37),first);
put(first,second); put(first+4,a); put(first+8,p+512);
put(second+4,f); put(second+8,p+640);
function call(offset,...args) {
  w.enter(get(get(p)+offset));
  const sp=r[4];
  r[1]=p;
  args.forEach((v,i)=>put(sp+4*(i+1),v));
  const end=rt.run({blockBudget:512});
  assert.equal(end.reason,'returned','palette stop '+w.pc().toString(16)+' '+end.symbol);
  assert.equal(r[4],sp+4*(args.length+1));
  return r[0];
}
assert.equal(call(0x4c,missing),0);
assert.equal(call(0x4c,a),p+512);
assert.equal(call(0x4c,alias),p+640);
call(0x50,alias,p+768);
assert.equal(call(0x4c,f),p+768);
assert.equal(call(0x4c,a),p+512);
assert.deepEqual([get(p+20),get(first),get(second+8)],[2,second,p+768]);
console.log('translated palette miss, collision and replacement passed');
