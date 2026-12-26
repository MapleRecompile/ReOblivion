import {previewPlugins} from '../web/vfs/plugins.mjs';
import {imageProfile} from './profile_source.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../web/host/runtime.mjs';

const dir=new URL('../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const readStats={};
const profile=process.env.REOBLIVION_IMAGE?await imageProfile(process.env.REOBLIVION_IMAGE,{
  onRead({name,size}) {
    const row=readStats[name]??={reads:0,bytes:0,max:0};
    row.reads++;
    row.bytes+=size;
    row.max=Math.max(row.max,size);
  }
}):undefined;
if (process.argv[4]==='--master') profile.pluginPlan=await previewPlugins(profile.mount,['Oblivion.esm']);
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
if (stop.reason==='unmapped') {
  stop.registers=[...runtime.registers];
  const ptr=runtime.registers[6];
  if (ptr>65536 && ptr+8<=runtime.guest.length) {
    const base=runtime.view.getUint32(ptr,true);
    if (base>0x9eb000 && base<0xaa1580) stop.receiver={ptr,base,slot:runtime.view.getUint32(base+56,true)};
  }
}
const stack=[];
for (let i=0;i<(stop.symbol==='user32.dll!CreateWindowExA'?13:8) && stop.esp+4*i+4<=runtime.guest.length;i++)
  stack.push(runtime.view.getUint32(stop.esp+4*i,true));
if (['kernel32.dll!GetFileAttributesA','kernel32.dll!CreateFileA','kernel32.dll!FindFirstFileA',
     'kernel32.dll!CreateDirectoryA'].includes(stop.symbol)) {
  const data=runtime.guest.subarray(stack[1],stack[1]+260);
  const end=data.indexOf(0);
  if (end>0) stop.path=new TextDecoder().decode(data.subarray(0,end));
}
if (stop.symbol==='advapi32.dll!RegOpenKeyExA') {
  const name=runtime.guest.subarray(stack[2],stack[2]+260);
  const end=name.indexOf(0);
  if (end>0) stop.subkey=new TextDecoder().decode(name.subarray(0,end));
}
if (stop.symbol?.includes('PrivateProfile')) {
  const read=p=>{
    const s=runtime.guest.subarray(p,p+260);
    const end=s.indexOf(0);
    return end<0?undefined:new TextDecoder().decode(s.subarray(0,end));
  };
  stop.ini=[1,2,stop.symbol.endsWith('IntA')?4:6].map(i=>read(stack[i]));
}
console.log(JSON.stringify({stop,stack,readStats,pools,failedReservations,guestBytes:layout.guestBytes,profileIniBytes:runtime.profileIni()?.length,...runtime.stats(),trail},
  (key,v)=>Number.isInteger(v)&&v>=65536?'0x'+v.toString(16):v,2));
