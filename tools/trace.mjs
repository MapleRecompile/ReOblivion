import {imageProfile} from './profile_source.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../web/host/runtime.mjs';

const dir=new URL('../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const profile=process.env.REOBLIVION_IMAGE?await imageProfile(process.env.REOBLIVION_IMAGE):undefined;
const imports=await file('imports');
const layout=process.argv[3]?JSON.parse(await readFile(process.argv[3])).layout:await file('layout');
const runtime=createRuntime(w,{profile,layout,imports});
const pools=[];
let failedReservations=0;
const trail=[];
let stop;
for (let slice=0;slice<2048;slice++) {
  try {
    stop=runtime.run({limit:2048,observe(r){
      if (trail.length===12) trail.shift();
      if (r.symbol==='kernel32.dll!VirtualAlloc') {
        r.args=[1,2,3,4].map(i=>runtime.view.getUint32(r.esp+4*i,true));
        if (r.site===0x402323) {
          if (!r.eax) failedReservations++;
          else pools.push({base:r.eax,size:r.args[1]});
        }
      }
      trail.push(r);
    }});
  } catch (e) {
    process.exitCode=1;
    const pc=w.pc()>>>0;
    stop={reason:e.message,pc,symbol:imports.find(i=>Number(i.stubVA)===pc)?.name,
      site:w.last()>>>0,esp:runtime.registers[4],registers:[...runtime.registers]};
    break;
  }
  if (stop.reason==='io') { await stop.ready; continue; }
  if (!['budget','call-budget'].includes(stop.reason)) break;
  await new Promise(resolve=>setImmediate(resolve));
}
const stack=[];
for (let i=0;i<8 && stop.esp+4*i+4<=runtime.guest.length;i++)
  stack.push(runtime.view.getUint32(stop.esp+4*i,true));
console.log(JSON.stringify({stop,stack,pools,failedReservations,guestBytes:layout.guestBytes,profileIniBytes:runtime.profileIni()?.length,...runtime.stats(),trail},
  (key,v)=>Number.isInteger(v)&&v>=65536?'0x'+v.toString(16):v,2));
