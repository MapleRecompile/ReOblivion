// Exercise the original CRT getter and the normal runtime/scheduler loop.
// Count guest work, excluding Wasm compilation, TLS allocation and setup.
import {readFile} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import {performance} from 'node:perf_hooks';
import assert from 'node:assert/strict';
import {createRuntime} from '../../web/host/runtime.mjs';

const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const worker=process.argv.includes('--worker');
const [dir='build/post',baseline]=process.argv.slice(2).filter(arg=>arg!=='--worker');
const module=await WebAssembly.compile(await readFile(join(dir,'oblivion.wasm')));
const iterations=100000,rounds=baseline?17:11;
async function probe(runtime) {
  const w=(await WebAssembly.instantiate(module)).exports;
  const rt=runtime(w,{layout,imports});
  const get=p=>rt.view.getUint32(p,true),put=(p,x)=>rt.view.setUint32(p,x,true);
  // enter() resets the whole TEB. Re-arm only the return frame and PC so
  // every call observes the same live TLS value and last error.
  w.enter(0x968038);
  const stack=rt.registers[4]-(worker?64:0),sentinel=get(rt.registers[4]);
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
  // Keep one additional task in the scheduler without letting a worker
  // perturb the CRT test stack. Retain events like the bounded trace history.
  const history=new Array(128);
  let serial=0;
  function observe(event) {
    if (event.thread!==1 || !Number.isInteger(event.site)) throw Error('unexpected event');
    history[serial++%history.length]=event;
  }
  if (worker) {
    assert.ok(service('CreateThread',0,0,0x475d30,0,4,0));
    assert.deepEqual(rt.stats().threads.tasks.map(t=>t.suspended),[0,1]);
  }
  const samples=[];
  function measure(round) {
    const begin=performance.now();
    for (let i=0;i<iterations;i++) {
      reset(0x968038);
      if (rt.run(worker?{limit:4,observe}:{limit:4}).reason!=='returned' || rt.registers[0]!==value)
        throw Error('CRT TLS lookup failed');
    }
    const elapsed=performance.now()-begin;
    if (round>=0) samples.push(elapsed);
    return elapsed;
  }
  function verify() {
    if (worker) {
      assert.equal(serial,(rounds+3)*iterations*4);
      assert.equal(new Set(history).size,history.length);
      assert.deepEqual(history.slice(0,4).map(e=>e.symbol),
        ['kernel32.dll!GetLastError','kernel32.dll!TlsGetValue','kernel32.dll!SetLastError',undefined]);
    }
    const calls=rt.stats().calls;
    for (const name of ['GetLastError','TlsGetValue','SetLastError'])
      assert.equal(calls['kernel32.dll!'+name],(rounds+3)*iterations+Number(name==='SetLastError'));
    assert.equal(service('GetLastError'),0x12345678);
  }
  return {samples,measure,verify};
}

// Optional baseline is a second checkout with its own web/host modules.
// Alternate first position while sharing compilation, never the guest memory.
const runs=[];
if (baseline) runs.push(await probe((await import(pathToFileURL(resolve(baseline,'web/host/runtime.mjs')))).createRuntime));
runs.push(await probe(createRuntime));
const ratios=[];
for (let r=-3;r<rounds;r++) {
  const times=[];
  for (const k of baseline?(r%2?[1,0]:[0,1]):[0]) times[k]=runs[k].measure(r);
  if (baseline && r>=0) ratios.push(times[1]/times[0]);
}
for (const run of runs) run.verify();
const median=values=>values.sort((a,b)=>a-b)[Math.floor(values.length/2)];
console.log(JSON.stringify({iterations,rounds,...(worker?{worker:true}:{}),medianMs:median(runs.at(-1).samples),
  ...(baseline?{baselineMs:median(runs[0].samples),pairedRatio:median(ratios)}:{})}));
