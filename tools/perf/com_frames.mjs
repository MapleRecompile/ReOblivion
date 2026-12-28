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
const countFlag=process.argv.indexOf('--registers');
const mixed=countFlag>=0 && process.argv[countFlag+1]==='mixed';
const registers=countFlag<0?1:mixed?4:Number(process.argv[countFlag+1]);
assert.ok(Number.isInteger(registers) && registers>=1 && registers<=223);
const imports=previous<0?[]:JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
// Both implementations share one Wasm image and the same guest addresses,
// but own independent COM registries, shader banks and call counters.
function setup(createCom,createHost,deviceFactory=direct3D) {
  const com=createCom(guest,layout), {get,put}=com;
  const d3d=deviceFactory(com,undefined,new Map([[hwnd,{}]]));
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
  const old=setup((await load('com.mjs')).guestCom,(await load('startup.mjs')).startupHost,
    (await load('d3d9.mjs')).direct3D);
  assert.deepEqual([old.device,old.vs,old.ps],[device,vs,ps]);
  control=old.bound;
}
const hosts=[control,current.bound];
w.enter(ret);
const sp=cpu[4]-20;
[ret,device,1,src,registers].forEach((x,i)=>put(sp+i*4,x));
const words=Array.from({length:registers},(_,i)=>[i,0x80000000+i,0x7f800012+i,0xffffffff-i]).flat();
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
  // Approximate the short uploads in the outdoor trace per 36 calls.
  // VS writes one 3-row, five 4-row and 19 single registers. PS writes 11 singles.
  if (mixed) for (let j=0;j<calls;j++) {
    const k=j%36;
    put(sp+16,k===0?3:k<=5?4:1);
    invoke(host,k<25?vs:ps);
  } else for (let j=0;j<calls;j++) invoke(host,j%2?vs:ps);
  const ms=performance.now()-begin;
  if (r>=0) times[i].push(ms);
  for (const slot of [95,110]) {
    const count=mixed && slot===110?1:registers;
    put(sp+16,count);
    put(sp+12,out+8);
    guest.fill(0,out+8,out+8+4*words.length);
    invoke(host,stub(slot));
    const expected=words.slice(0,4*count);
    assert.deepEqual(expected.map((_,k)=>get(out+8+4*k)),expected);
    put(sp+12,src);
  }
}
assert.deepEqual(hosts[0].completed(),hosts[1].completed());
const [genericMs,boundMs]=times.map(a=>a.sort((a,b)=>a-b)[5]);
const timings=previous<0?{genericMs,boundMs}:{baselineMs:genericMs,currentMs:boundMs};
console.log(JSON.stringify({rounds,calls,registers:mixed?'mixed':registers,...timings}));
