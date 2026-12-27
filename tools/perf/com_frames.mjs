// Exercise actual dynamic Wasm stubs, stdcall validation and D3D9 register
// banks. The display is only used to create the device, with no GPU work.
import {readFile} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';
import {startupHost} from '../../web/host/startup.mjs';

const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const hwnd=0x65000000,p=0x11000,out=0x12000,src=p+65;
const previous=process.argv.indexOf('--baseline-host');
const imports=previous<0?[]:JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
// Both implementations share one Wasm image and the same guest addresses,
// but own independent COM registries, shader banks and call counters.
function setup(createCom,createHost) {
  const com=createCom(guest,layout), {get,put}=com;
  const d3d=direct3D(com,undefined,new Map([[hwnd,{}]]));
  const table=dynamicImports(w,layout,imports,[com.provider]);
  com.bind(table);
  d3d.attach({resize:()=>0,clear:()=>0,present:()=>0,lost:()=>false,close(){}});
  const root=d3d.provider.call('Direct3DCreate9',[32]);
  [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+i*4,v));
  const create=table.find(slot=>slot.stubVA===get(get(root)+16*4));
  assert.equal(com.provider.call(create.name,[root,0,1,hwnd,0x54,p,out],1),0);
  const device=get(out),stub=i=>get(get(device)+i*4);
  const vs=stub(94),ps=stub(109),ret=0x6d22f1;
  const host=provider=>createHost(w,table,{services:[provider]});
  return {get,put,device,stub,vs,ps,ret,bound:host(com.provider),
    generic:()=>host({...com.provider,bindFrame:undefined})};
}
const current=setup(guestCom,startupHost);
const {get,put,device,stub,vs,ps,ret}=current;
let control;
if (previous<0) control=current.generic();
else {
  const load=name=>import(pathToFileURL(resolve(process.argv[previous+1],'web/host',name)));
  const old=setup((await load('com.mjs')).guestCom,(await load('startup.mjs')).startupHost);
  assert.deepEqual([old.device,old.vs,old.ps],[device,vs,ps]);
  control=old.bound;
}
const hosts=[control,current.bound];
w.enter(ret);
const sp=cpu[4]-20;
[ret,device,1,src,1].forEach((x,i)=>put(sp+i*4,x));
const words=[0,0x80000000,0x7f800012,0xffffffff];
words.forEach((x,i)=>put(src+i*4,x));
function invoke(host,pc) {
  cpu[4]=sp;
  cpu[8]=pc;
  if (w.run(1)!==2) throw Error('expected dynamic import');
  const event=host.handle();
  if (!event.handled || event.eax!==0 || cpu[8]!==ret || cpu[4]!==sp+20)
    throw Error('unexpected COM return');
}
const rounds=11,calls=100000,times=[[],[]];
for (let r=-3;r<rounds;r++) for (const i of (r%2?[1,0]:[0,1])) {
  const host=hosts[i],begin=performance.now();
  for (let j=0;j<calls;j++) invoke(host,j%2?vs:ps);
  const ms=performance.now()-begin;
  if (r>=0) times[i].push(ms);
  for (const slot of [95,110]) {
    put(sp+12,out+8);
    guest.fill(0,out+8,out+24);
    invoke(host,stub(slot));
    assert.deepEqual(words.map((_,k)=>get(out+8+4*k)),words);
    put(sp+12,src);
  }
}
assert.deepEqual(hosts[0].completed(),hosts[1].completed());
const [genericMs,boundMs]=times.map(a=>a.sort((a,b)=>a-b)[5]);
const timings=previous<0?{genericMs,boundMs}:{baselineMs:genericMs,currentMs:boundMs};
console.log(JSON.stringify({rounds,calls,...timings}));
