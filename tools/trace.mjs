import {imageProfile} from './profile_source.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../web/host/runtime.mjs';

const dir=new URL('../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const profile=process.env.REOBLIVION_IMAGE?await imageProfile(process.env.REOBLIVION_IMAGE):undefined;
const runtime=createRuntime(w,{profile,layout:await file('layout'),imports:await file('imports')});
const trail=[];
let stop;
for (let slice=0;slice<2048;slice++) {
  stop=runtime.run({limit:2048,observe(r){
    if (trail.length===12) trail.shift();
    trail.push(r);
  }});
  if (stop.reason==='io') { await stop.ready; continue; }
  if (!['budget','call-budget'].includes(stop.reason)) break;
  await new Promise(resolve=>setImmediate(resolve));
}
const stack=[];
for (let i=0;i<8 && stop.esp+4*i+4<=runtime.guest.length;i++)
  stack.push(runtime.view.getUint32(stop.esp+4*i,true));
console.log(JSON.stringify({stop,stack,profileIniBytes:runtime.profileIni()?.length,...runtime.stats(),trail},
  (key,v)=>Number.isInteger(v)&&v>=65536?'0x'+v.toString(16):v,2));
