import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../../web/host/runtime.mjs';

const dir=new URL('../../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const layout=await file('layout'), imports=await file('imports');
const checkpoint={
  words:name=>name==='GetStartupInfoA'?1:undefined,
  call:()=>({pending:'checkpoint'})
};
const runtime=createRuntime(w,{layout,imports,services:[checkpoint]});
const get=p=>runtime.view.getUint32(p,true);
assert.throws(()=>runtime.step(0),RangeError);
assert.throws(()=>runtime.run({limit:0}),RangeError);
assert.equal(runtime.step(1).reason,'budget');
assert.equal(runtime.run({limit:1}).reason,'call-budget');
const stop=runtime.run();
assert.equal(stop.reason,'checkpoint');
assert.equal(get(stop.esp),0x96c221);
assert.deepEqual(runtime.step(),stop);
const state=runtime.stats();
assert.equal(state.criticalSections,14);
for (const symbol of ['TlsAlloc','TlsSetValue','GetCurrentThreadId'])
  assert.equal(state.calls['kernel32.dll!'+symbol],1);
const index=get(0xad3c4c);
assert.equal(index,0);
const ptr=runtime.locals.call('TlsGetValue',[index],1).eax;
assert.ok(ptr>Number(layout.regions.heap.startVA) && ptr<Number(layout.regions.heap.endVA));
assert.equal(get(ptr),1);
console.log('CRT main thread local storage initialized, checked pending call and budget resume');
