// Exercise the same real Wasm CPU window and thread switches for two JS hosts.
// Arm the synthetic stdcall only after scheduler.before has selected its task.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

const [build='build/post',base='.',trial='.']=process.argv.slice(2);
const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const wasm=await WebAssembly.compile(await readFile(join(build,'oblivion.wasm')));
const stubs=new Map(imports.map(row=>[row.name,Number(row.stubVA)]));
async function prepare(directory) {
  const {createRuntime}=await import(pathToFileURL(resolve(directory,'web/host/runtime.mjs')));
  const w=(await WebAssembly.instantiate(wasm)).exports;
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
  const last=new Uint32Array(w.memory.buffer,w.last_address(),1);
  let command,now=0,serial=0;
  const driver={...w,run(budget) {
    const [name,...args]=command;
    if (name!=='retry') {
      // Distinct sites, stack tops and continuations make stale snapshots visible.
      serial++;
      last[0]=0x480000+serial;
      cpu[8]=stubs.get(name);
      cpu[4]-=4*(1+args.length)+4*(serial%3);
      rt.view.setUint32(cpu[4],0x500000+serial,true);
      args.forEach((arg,i)=>rt.view.setUint32(cpu[4]+4+i*4,arg,true));
    }
    return w.run(budget);
  }};
  const rt=createRuntime(driver,{layout,imports,clock:{now:()=>now}});
  return (mode,advance,request)=>{
    command=request;
    now+=advance;
    const event=rt[mode](65536);
    const {threads,calls}=rt.stats();
    return {event,cpu:[...cpu],last:last[0],threads,calls};
  };
}
const runA=await prepare(base),runB=await prepare(trial);
let count=0;
function check(thread,request=['GetCurrentThreadId'],advance=0) {
  const mode=++count%3?'poll':'step';
  const a=runA(mode,advance,request),b=runB(mode,advance,request);
  assert.deepEqual(b,a,'different snapshot at '+count+' for '+request[0]);
  assert.equal(a.threads.active,thread);
  if (request[0]==='GetCurrentThreadId') assert.equal(a.cpu[0],thread);
  const active=a.threads.tasks.find(t=>t.id===thread);
  assert.deepEqual([active.pc,active.esp,active.site],[a.cpu[8],a.cpu[4],a.last]);
  return a;
}
const h=check(1,['CreateThread',0,0,0x475d30,0,4,0]).cpu[0];
for (let i=0;i<66;i++) check(1);
check(1,['ResumeThread',h]);
for (let i=0;i<32;i++) check(2);
check(1,['SetThreadPriority',h,-15]);
check(1,['Sleep',0]);
// -15 clamps to a four-turn quantum.
for (let i=0;i<4;i++) check(2);
check(1,['Sleep',0]);
const blocked=check(2,['Sleep',5]);
assert.equal(blocked.event.blocked,'wait');
for (let i=0;i<67;i++) check(1);
check(1,['Sleep',0]);
const retry=check(2,['retry'],5);
assert.equal(retry.event.handled,true);
check(1,['SuspendThread',h]);
for (let i=0;i<34;i++) check(1);
check(1,['ResumeThread',h]);
for (let i=0;i<4;i++) check(2);
const last=check(1);
assert.equal(last.threads.switches,10);
assert.ok(last.threads.tasks.every(t=>!t.wait && !t.suspended));
console.log(JSON.stringify({count,switches:last.threads.switches}));
