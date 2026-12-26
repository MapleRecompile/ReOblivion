import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {imageProfile} from '../../tools/profile_source.mjs';
import {verifyWinMain} from './winmain.mjs';

const dir=new URL('../../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const profile=await imageProfile(process.env.REOBLIVION_IMAGE);
console.log(JSON.stringify(await verifyWinMain(w,await file('layout'),await file('imports'),
  profile,profile.mount.stat('Oblivion_default.ini').sha256)));
