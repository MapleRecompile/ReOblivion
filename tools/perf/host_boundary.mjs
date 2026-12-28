// Per-family cost hints, not a browser timing or an estimate of C++ speedup.
// Use real PE / COM stubs, pre-built guest frames and one suspended peer.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {criticalSections} from '../../web/host/critical.mjs';
import {threadLocals} from '../../web/host/locals.mjs';
import {threadHandles} from '../../web/host/threads.mjs';
import {processClock} from '../../web/host/time.mjs';
import {scheduler} from '../../web/host/scheduler.mjs';
import {guestCom} from '../../web/host/com.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {d3dx} from '../../web/host/d3dx.mjs';
import {createRuntime} from '../../web/host/runtime.mjs';
import {startupHost} from '../../web/host/startup.mjs';

const json=async path=>JSON.parse(await readFile(path));
const profile='tes4-1.0.228-cb6aa2fb',reports='reports/'+profile;
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/'+profile+'/imports.json');
const steady=await json(reports+'/walk-steady.json');
const sample=(await json(reports+'/walk-costs.json')).runs.walk8;
const probes=sample.rows.filter(r=>r.stride===8);
const entries=probes.reduce((n,r)=>n+r.calls,0)/probes.length;
assert.equal(probes.length,21);
assert.equal(+entries.toFixed(2),sample.summary.probe.calls);
assert.equal(steady.calls.top.reduce((n,r)=>n+r.count,steady.calls.other),steady.calls.total);
const callsPerFrame=name=>{
  const row=steady.calls.top.find(r=>r.name.endsWith('!'+name)||r.name.endsWith('.'+name));
  assert.ok(row,name);
  return row.count*entries/steady.entries;
};

const build=process.argv[2]??'build/post';
const {instance:{exports:w},module}=await WebAssembly.instantiate(await readFile(join(build,'oblivion.wasm')),{});
const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const site=new Uint32Array(w.memory.buffer,w.last_address(),1);
const ret=0x6d22f1,hwnd=0x65000000,p=0x11000,out=0x12000,src=0x13001;
const lock=0x19000000,counter=lock+32;
const locals=threadLocals(guest,layout),critical=criticalSections(guest),time=processClock(guest);
const com=guestCom(guest,layout),{get,put}=com;
let ptr=0x19100000,draws=0;
const reserve=size=>{const start=ptr;ptr+=size;return {ptr:start,dispose(){}};};
const d3d=direct3D(com,undefined,new Map([[hwnd,{}]]),reserve);
const table=dynamicImports(w,layout,imports,[com.provider]);
com.bind(table);
w.enter(ret);
locals.attach(1,0);
const threads=threadHandles(w,guest,layout,locals,time);
assert.equal(threads.call('CreateThread',[0,0,0x475d30,0,4,0],1).eax,0x67000000);
const scheduling=scheduler(w,guest,locals,threads,critical,time);
const host=startupHost(w,table,{locals,critical,scheduling,services:[com.provider,d3dx(guest)]});
critical.call('InitializeCriticalSection',[lock],1);
d3d.attach({resize:()=>0,clear:()=>0,present:()=>0,lost:()=>false,close(){},
  createBuffer:()=>({upload(){},destroy(){}}),drawIndexed(){draws++;return 0;}});
const root=d3d.provider.call('Direct3DCreate9',[32]);
[640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+i*4,v));
const stub=(receiver,i)=>get(get(receiver)+i*4);
function setup(receiver,slot,...args) {
  const method=table.find(s=>Number(s.stubVA)===stub(receiver,slot));
  assert.equal(com.provider.call(method.name,[receiver,...args],1),0,method.name);
}
setup(root,16,0,1,hwnd,0x54,p,out);
const device=get(out);
setup(device,26,128,0,0x102,0,out,0);
setup(device,100,0,get(out),0,20);
setup(device,27,12,0,101,0,out,0);
setup(device,104,get(out));
setup(device,89,0x102);
setup(device,57,137,0);
setup(device,41);
for (let i=0;i<16;i++) put(src+i*4,i%5===0?0x3f800000:0);
let esp=cpu[4]-64;
function frame(name,eax,...args) {
  const pc=typeof name==='number'?stub(device,name):Number(imports.find(i=>i.name===name).stubVA);
  const words=typeof name==='number'?[ret,device,...args]:[ret,...args];
  esp-=64;
  words.forEach((v,i)=>put(esp+i*4,v));
  return {pc,esp,top:esp+words.length*4,eax};
}
const tid=frame('GetCurrentThreadId',1);
const entriesByFamily=[
  ['arm',[],[tid]],['stub',[],[tid]],
  ['interlocked',['InterlockedIncrement','InterlockedDecrement'],
    [frame('InterlockedIncrement',1,counter),frame('InterlockedDecrement',0,counter)]],
  ['critical',['EnterCriticalSection','LeaveCriticalSection'],
    [frame('EnterCriticalSection',1,lock),frame('LeaveCriticalSection',0,lock)]],
  ['thread',['GetCurrentThreadId'],[tid]],
  ['lastError',['GetLastError'],[frame('GetLastError',0)]],
  ['matrix',['D3DXMatrixMultiply'],[frame('D3DXMatrixMultiply',out,out,src,src)]],
  ['texture',['SetTexture'],[frame(65,0,0,0)]],
  ['sampler',['SetSamplerState'],[frame(69,0,0,5,2),frame(69,0,0,5,1)]],
  ['draw',['DrawIndexedPrimitive'],[frame(82,0,4,0,0,4,0,2)]],
  ['constants',['SetVertexShaderConstantF','SetPixelShaderConstantF'],
    Array.from({length:36},(_,i)=>frame(i<25?94:109,0,1,src,i===0?3:i<=5?4:1))]
];
const marker=Object.freeze({handled:true});
function run(family,frames,count) {
  const start=performance.now();
  for (let i=0;i<count;i++) {
    const f=frames[i%frames.length];
    cpu[4]=f.esp;
    cpu[8]=f.pc;
    if (family==='arm') continue;
    if (family==='stub') {
      if (w.run(65536)!==2) throw Error('expected import stop');
      continue;
    }
    if (scheduling.before() || w.run(65536)!==2) throw Error('unexpected scheduling or import stop');
    const event=host.handle(scheduling.current().id,site[0],marker);
    if (event!==marker || cpu[0]!==f.eax || cpu[8]!==ret || cpu[4]!==f.top)
      throw Error('invalid return from '+family);
  }
  return (performance.now()-start)*1e6/count;
}
const count=36000,rounds=11;
const times=new Map(entriesByFamily.map(([name])=>[name,[]]));
for (let r=-4;r<rounds;r++) {
  for (const [name,,frames] of r%2?entriesByFamily.toReversed():entriesByFamily) {
    const ns=run(name,frames,count);
    if (r>=0) times.get(name).push(ns);
  }
  assert.equal(draws,(r+5)*count);
  assert.equal(get(counter),0);
  assert.equal(get(lock+4),0xffffffff);
  assert.equal(scheduling.stats().switches,0);
  assert.equal([...host.completed().values()].reduce((n,x)=>n+x,0),(r+5)*count*(times.size-2));
}
const data=entriesByFamily.map(([family,names])=>{
  const ns=times.get(family).sort((a,b)=>a-b)[rounds>>1];
  const estimatedCalls=names.reduce((n,k)=>n+callsPerFrame(k),0);
  return {family,ns,estimatedCalls,estimatedMs:estimatedCalls*ns/1e6};
});
// Use the same prepared kernel32 frames with the real poll() loop on a
// fresh instance. This includes the runtime's stop routing and providers.
const second=(await WebAssembly.instantiate(module)).exports;
const rt=createRuntime(second,{layout,imports});
const regs=new Uint32Array(second.memory.buffer,second.regs(),9);
function initialize(name,args,expected) {
  const sp=regs[4]-64;
  [ret,...args].forEach((word,i)=>rt.view.setUint32(sp+4*i,word,true));
  regs[4]=sp;
  regs[8]=Number(imports.find(r=>r.name===name).stubVA);
  assert.ok(rt.poll(65536).handled);
  assert.equal(regs[0],expected);
}
initialize('InitializeCriticalSection',[lock],1);
initialize('CreateThread',[0,0,0x475d30,0,4,0],0x67000000);
const staticCases=entriesByFamily.filter(([family])=>
  ['interlocked','critical','thread','lastError','matrix'].includes(family));
for (const [,,frames] of staticCases) for (const f of frames)
  rt.guest.set(guest.subarray(f.esp,f.top),f.esp);
rt.guest.set(guest.subarray(src,src+64),src);
const polled=new Map(staticCases.map(([k])=>[k,[]]));
function measure(frames) {
  const start=performance.now();
  for (let i=0;i<count;i++) {
    const f=frames[i%frames.length];
    regs[4]=f.esp;
    regs[8]=f.pc;
    const event=rt.poll(65536);
    if (!event.handled || regs[0]!==f.eax || regs[8]!==ret || regs[4]!==f.top)
      throw Error('poll return mismatch');
  }
  return (performance.now()-start)*1e6/count;
}
for (let r=-4;r<rounds;r++) {
  for (const [name,,frames] of r%2?staticCases.toReversed():staticCases) {
    const ns=measure(frames);
    if (r>=0) polled.get(name).push(ns);
  }
  const stats=rt.stats();
  assert.equal(stats.threads.switches,0);
  assert.equal(rt.view.getUint32(counter,true),0);
  assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
  assert.equal(Object.values(stats.calls).reduce((n,x)=>n+x,0),2+(r+5)*count*staticCases.length);
}
for (const row of data) {
  if (!polled.has(row.family)) continue;
  row.pollNs=polled.get(row.family).sort((a,b)=>a-b)[rounds>>1];
  row.pollMs=row.pollNs*row.estimatedCalls/1e6;
}
console.log(JSON.stringify({wasm:(await json(join(build,'objects.json'))).wasm.sha256,count,rounds,entries,data}));
