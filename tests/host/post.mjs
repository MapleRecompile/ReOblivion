import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyArchive,meshes} from './archive.mjs';

const config=async file=>JSON.parse(await readFile(file));
const master=!process.argv.includes('--vanilla');
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance}=await WebAssembly.instantiate(await readFile('build/post/oblivion.wasm'),{});
const reads=[];
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE,{onRead:r=>reads.push(r)});
const result=await verifyArchive(instance.exports,layout,imports,mount,master);
assert.deepEqual(reads.map(r=>[r.name,r.offset,r.size]),[
  ...master?[['Data/Oblivion.esm',0,20],['Data/Oblivion.esm',20,744]]:[],
  ['Oblivion_default.ini',0,12766],[meshes,0,131072],[meshes,131072,131072]
]);
console.log(JSON.stringify(result));
