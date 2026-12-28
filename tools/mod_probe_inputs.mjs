// Read-only local fixture shared by the guest-facing Mod probes.
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {strict as assert} from 'node:assert';
import {imageProfile} from './profile_source.mjs';
import {scanModDirectory,verifyModDirectory} from '../web/vfs/mod_directory.mjs';

export const hash=data=>createHash('sha256').update(data).digest('hex');
export async function layer(id,path,data,lastModified) {
  const file=new File([data],path.split('/').at(-1),{lastModified});
  Object.defineProperty(file,'webkitRelativePath',{value:id+'/'+path});
  return verifyModDirectory(scanModDirectory(id,[file]),{createHash:()=>createHash('sha256')});
}

const root=new URL('../',import.meta.url),game='tes4-1.0.228-cb6aa2fb';
const json=async name=>JSON.parse(await readFile(new URL(name+'.json',root)));
export async function probeBase(input=process.env.REOBLIVION_IMAGE,options) {
  if (!input) throw Error('set REOBLIVION_IMAGE');
  const {files}=await json('profiles/'+game+'/inputs.lock');
  const {mount}=await imageProfile(input,options);
  const base={files:Object.values(files).filter(f=>f.role==='playerAssets'),async readAt(path,pos,size) {
    const h=mount.open(path);
    try {return await mount.readAt(h,pos,size);} finally {mount.close(h);}
  }};
  return {game,mount,base};
}

export async function probeInputs(input) {
  const {mount,base}=await probeBase(input);
  const imports=await json('profiles/'+game+'/imports'),{layout}=await json('generated/post/initializers/initializers');
  const raw=await readFile(new URL('build/post/oblivion.wasm',root)),wasmSha256=hash(raw);
  assert.equal(wasmSha256,(await json('build/post/objects')).wasm.sha256);
  const binary=await WebAssembly.compile(raw);
  return {game,mount,base,imports,layout,wasmSha256,binary};
}
