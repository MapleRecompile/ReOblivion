// Execute the guest size query against a loose mod, without fetching payload bytes.
import {createRuntime} from '../../web/host/runtime.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const mesh='Meshes/Characters/Imperial/HeadHuman.egm',path='Data/'+mesh;
const layer=(id,bytes)=>({id,source:{files:[{path,bytes}],readAt(){throw Error('payload read');}}});
const mount=mountReadOnly([layer('base',100),layer('mod',54321)],1);
const rt=createRuntime(w,{layout,imports,profile:{mount}});
const obj=0x9000000,str=obj+64,data=obj+128;
rt.view.setUint32(obj+8,str,true);
rt.view.setUint32(str,data,true);
for (const name of [mesh,path]) for (const length of [name.length,0xffff]) {
  rt.guest.set(new TextEncoder().encode(name+'\0'),data);
  rt.view.setUint16(str+4,length,true);
  w.enter(0x54ba40);
  const r=rt.registers,sp=r[4];
  r[1]=obj;
  assert.equal(rt.run().reason,'returned');
  assert.deepEqual([r[0],r[4]],[name===path?54321:0,sp+4]);
}
console.log('translated FaceGen size lookup respects loose overrides without payload reads');
