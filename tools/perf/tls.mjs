// Exercise the original CRT getter and the normal runtime/scheduler loop.
// Count guest work, excluding Wasm compilation, TLS allocation and setup.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {performance} from 'node:perf_hooks';
import assert from 'node:assert/strict';
import {createRuntime} from '../../web/host/runtime.mjs';

const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const rt=createRuntime(w,{layout,imports});
const get=p=>rt.view.getUint32(p,true),put=(p,x)=>rt.view.setUint32(p,x,true);
// enter() resets the whole TEB. Re-arm only the return frame and PC so
// every call observes the same live TLS value and last error.
w.enter(0x968038);
const stack=rt.registers[4],sentinel=get(stack);
const cpu=new DataView(w.memory.buffer,w.regs(),36);
function reset(pc) {
  rt.registers[4]=stack;
  put(stack,sentinel);
  cpu.setUint32(32,pc,true);
}
function service(name,...args) {
  const slot=imports.find(x=>x.name===name);
  reset(Number(slot.stubVA));
  const sp=rt.registers[4];
  put(sp,0x968040);
  args.forEach((x,i)=>put(sp+4+i*4,x));
  const r=rt.step();
  assert.ok(r.handled && r.symbol==='kernel32.dll!'+name);
  assert.equal(rt.registers[4],sp+4*(args.length+1));
  return rt.registers[0];
}
const slot=service('TlsAlloc'),value=0x87654321;
assert.equal(service('TlsSetValue',slot,value),1);
service('SetLastError',0x12345678);
put(0xad3c4c,slot);
put(0xb54658,get(0x9eb1e0));
const rounds=11,iterations=100000,samples=[];
for (let round=-3;round<rounds;round++) {
  const begin=performance.now();
  for (let i=0;i<iterations;i++) {
    reset(0x968038);
    if (rt.run({limit:4}).reason!=='returned' || rt.registers[0]!==value)
      throw Error('CRT TLS lookup failed');
  }
  const elapsed=performance.now()-begin;
  if (round>=0) samples.push(elapsed);
}
const calls=rt.stats().calls;
for (const name of ['GetLastError','TlsGetValue','SetLastError'])
  assert.equal(calls['kernel32.dll!'+name],(rounds+3)*iterations+Number(name==='SetLastError'));
assert.equal(service('GetLastError'),0x12345678);
console.log(JSON.stringify({iterations,rounds,medianMs:samples.sort((a,b)=>a-b)[5]}));
