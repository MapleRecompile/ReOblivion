// Measure the JS section of the existing Wasm constant callback. No PE,
// scheduler, GPU or outer Wasm dispatch is included in these measurements.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {fileURLToPath,pathToFileURL} from 'node:url';
import {dynamicImports} from '../../web/host/modules.mjs';

export const sp=0x11001,src=0x12001,output=0x13005;
export async function setup(root,offset=0) {
  const load=file=>import(pathToFileURL(resolve(root,'web/host',file+'.mjs')));
  const [{guestCom},{direct3D},{startupHost}]=await Promise.all(['com','d3d9','startup'].map(load));
  const guest=new Uint8Array(new ArrayBuffer(0x90000+offset),offset);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const com=guestCom(guest,layout),{get,put}=com;
  const hwnd=0x65000000,d3d=direct3D(com,undefined,new Map([[hwnd,{}]]));
  const cpu=new Uint32Array(guest.buffer,32,9);
  const w={memory:guest,guest:()=>offset,capacity:()=>guest.length,regs:()=>32,cpu_bytes:()=>36,
    module_count:()=>1,module_table:()=>128,dynamic_base:()=>0x30000};
  const pe={name:'Static',dll:'kernel32.dll',stubVA:0x20000};
  const table=dynamicImports(w,layout,[pe],[com.provider]);
  com.bind(table);
  const host=(services=[com.provider])=>startupHost(w,table,{services});
  const actual=host(),slots=actual.constantSlots(com.provider);
  const display={offline:false,resize:()=>0,clear:()=>0,present:()=>0,close(){}};
  Object.defineProperty(display,'lost',{value(){return this.offline;}});
  d3d.attach(display);
  const owner=d3d.provider.call('Direct3DCreate9',[32]);
  const call=(ptr,index,...args)=>{
    const row=table.find(slot=>slot.stubVA===get(get(ptr)+4*index));
    return com.provider.call(row.name,[ptr,...args],1);
  };
  const create=()=>{
    const p=0x10000;
    [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+i*4,v));
    assert.equal(call(owner,16,0,1,hwnd,0x54,p,output),0);
    return get(output);
  };
  const device=create();
  function banks(ptr=device) {
    const bytes=[];
    for (const [slot,count] of [[95,256],[110,224]]) {
      assert.equal(call(ptr,slot,0,output,count),0);
      bytes.push(guest.slice(output,output+count*16));
    }
    return bytes;
  }
  for (let i=0;i<64;i++) put(src+i*4,[0x80000000,0x7f800031,0xffffffff,i][i%4]);
  [0x933ae5,device,0,src,1].forEach((v,i)=>put(sp+i*4,v));
  return {slots,guest,actual,display,cpu,device,com,call,create,host,banks};
}

function measure({slots,com:{put},cpu},direct,calls) {
  const begin=process.threadCpuUsage();
  // Per 36 measured outdoor writes, 19 VS singles, 11 PS singles,
  // 1 VS triple and 5 VS quads. Source offsets and order are synthetic.
  for (let j=0;j<calls;j++) {
    const k=j%36,index=+(k>=25),slot=slots[index],ret=index?0x933b19:0x933ae5;
    put(sp,ret);
    put(sp+8,k);
    put(sp+12,src+(j&7));
    put(sp+16,k===0?3:k<=5?4:1);
    const ok=direct?slot.commitDirect(sp,ret):slot.commitConstant(1,sp,ret);
    if (ok!==true || cpu[0]!==0 || cpu[4]!==sp+20 || cpu[8]!==ret) throw Error('bad commit');
  }
  const {user,system}=process.threadCpuUsage(begin);
  return (user+system)*1000/calls;
}

if (process.argv[1] && resolve(process.argv[1])===fileURLToPath(import.meta.url)) {
  const [, ,root,reverse]=process.argv;
  const a=await setup(root),b=await setup(root),times=[[],[]],ratios=[];
  const calls=108000,rounds=15,median=a=>a.sort((x,y)=>x-y)[a.length>>>1];
  for (let i=-5;i<rounds;i++) {
    const pair=[];
    for (const side of ((i&1)^Number(reverse)?[1,0]:[0,1]))
      pair[side]=measure(side?b:a,!!side,calls);
    assert.deepEqual(a.banks(),b.banks());
    assert.deepEqual(a.actual.completed(),b.actual.completed());
    if (i>=0) {
      for (let k=0;k<2;k++) times[k].push(pair[k]);
      ratios.push(pair[1]/pair[0]);
    }
  }
  console.log(JSON.stringify({calls,rounds,reverse:!!Number(reverse),
    baseNs:median(times[0]),directNs:median(times[1]),paired:median(ratios)}));
}
