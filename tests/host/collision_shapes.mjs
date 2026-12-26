// Exercise the original shape constructors and cached backing-store paths.
// The two synthetic backing stores avoid any dependency on Havok allocation.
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
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
const obj=0x9000000,payload=obj+128,flag=obj+256;
function invoke(pc,args=[]) {
  w.enter(pc);
  regs[1]=obj;
  const sp=regs[4];
  args.forEach((v,i)=>put(sp+4+i*4,v));
  assert.equal(rt.run({blockBudget:256}).reason,'returned','shape stop '+w.pc().toString(16));
  assert.equal(regs[4],sp+4+4*args.length);
  return regs[0];
}
for (const [ctor,table,desc,size] of [[0x799830,0xa45840,0xb4bb04,32],[0x7568e0,0xa11dac,0xb497e8,96]]) {
  put(obj+20,0xccbbaa99);
  assert.equal(invoke(ctor),obj);
  assert.equal(get(obj),table);
  assert.equal(get(obj+20),0xccbbaa99);
  assert.equal(invoke(get(table+4)),desc);
  assert.equal(invoke(get(table+26*4)),size);
  assert.equal(get(obj+12),0);
  put(obj+12,payload);
  put(flag,0xabababab);
  assert.equal(invoke(get(table+29*4),[flag+1]),payload);
  assert.equal(get(flag),0xabab00ab);
}
console.log('translated bhk final tables, type, size and cached buffer flag passed');
