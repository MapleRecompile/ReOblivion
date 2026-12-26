// Execute the original selector, cache and reference increment with a
// synthetic texture returned at the allocation helper boundary.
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
const callback=0xacf760,cache=0xae7d8c,arg=0x19000000;
const colors=['10111011','00111101','01011001','01111101','10011101',
              '10111011','01110111','01011101','01011011','01010111'];
const rgba=p=>[0,4,8,12].map(i=>view.getFloat32(p+i,true));
function start(id) {
  w.enter(0x6f2e90);
  put(r[4]+4,arg);
  put(r[4]+8,id);
  return r[4];
}
function until(addr) {
  for (let i=0;i<32 && w.pc()!==addr;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),addr);
}
function finish(sp,result) {
  assert.equal(rt.run().reason,'returned');
  assert.deepEqual([r[4],r[0]],[sp+4,result]);
}
put(callback,0);
for (const id of [0,5,0x7fffffff]) finish(start(id),0);
assert.equal(get(callback),0);
put(callback,0x401500);
start(0x80000005);
until(0x401500);
assert.deepEqual([get(r[4]),get(r[4]+4),get(r[4]+8),get(callback)],
  [0x6f2eb6,arg,0x80000005,0x401500]);
put(callback,0);
for (const [i,pair] of colors.entries()) {
  const id=0x80000000+i,texture=arg+256*(i+1);
  const sp=start(id);
  until(0x6f2750);
  assert.deepEqual([get(callback),r[6],get(r[4]+12),get(r[4]+16)],
    [0x6f2a60,cache+4*i,0xae7dc0,[2,7,8,9].includes(i)?6:1]);
  assert.deepEqual([...rgba(get(r[4]+4)),...rgba(get(r[4]+8))],Array.from(pair,Number));
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=4;
  r[0]=texture;
  finish(sp,texture);
  assert.equal(get(cache+4*i),texture);
  finish(start(id),texture);
  assert.equal(get(texture+4),1);
}
for (const id of [0x8000000a,0xffffffff]) finish(start(id),0);
console.log('texture callback, ten color pairs, cache references and range checks passed');
