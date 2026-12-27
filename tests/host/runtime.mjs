import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../../web/host/runtime.mjs';

const dir=new URL('../../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
const layout=await file('layout'), imports=await file('imports');
const checkpoints={GetStartupInfoA:1,GetStringTypeW:4,GetSystemTimeAsFileTime:1};
let halt='GetStartupInfoA';
const checkpoint={
  mutableBindings:true,
  words:name=>name===halt?checkpoints[halt]:undefined,
  call:()=>({pending:'checkpoint'})
};
const runtime=createRuntime(w,{layout,imports,services:[checkpoint]});
const get=p=>runtime.view.getUint32(p,true);
assert.throws(()=>runtime.step(0),RangeError);
assert.throws(()=>runtime.run({limit:0}),RangeError);
assert.equal(runtime.registers.length,8);
const budgetStop=runtime.step(1);
assert.equal(budgetStop.reason,'budget');
assert.equal(budgetStop.pc,w.pc()>>>0);
assert.equal(runtime.run({limit:1}).reason,'call-budget');
const stop=runtime.run();
assert.equal(stop.reason,'checkpoint');
assert.equal(stop.pc,w.pc()>>>0);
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
halt='GetStringTypeW';
const locale=runtime.run();
assert.equal(locale.reason,'checkpoint');
assert.equal(get(locale.esp),0x96fd3b);
const after=runtime.stats();
assert.equal(after.calls['kernel32.dll!GetStdHandle'],3);
assert.equal(after.calls['kernel32.dll!WideCharToMultiByte'],2);
assert.equal(after.calls['kernel32.dll!FreeEnvironmentStringsW'],1);
assert.equal(after.virtual.allocations,1);
assert.equal(after.virtual.committed,4096);
console.log('CRT stdio and command line accepted, environment copy freed');
halt='GetSystemTimeAsFileTime';
const init=runtime.run();
assert.equal(init.reason,'checkpoint');
assert.equal(get(init.esp),0x963010);
assert.equal(get(init.esp+24),0x9603d7);
assert.equal(get(0xad3418),0x9610a4);
assert.equal(get(0xad3c70),0x9698dc);
assert.equal(get(0xb54438),0);
assert.equal(runtime.stats().calls['kernel32.dll!IsProcessorFeaturePresent'],1);
console.log('CRT floating point initializer returned to the C initializer table');
halt='SetUnhandledExceptionFilter';
checkpoints[halt]=1;
const filter=runtime.run();
assert.equal(filter.reason,'checkpoint');
assert.equal(get(filter.esp),0x96b7f1);
assert.equal(get(filter.esp+4),0x96b798);
assert.equal(runtime.stats().calls['x86!cpuid'],2);
assert.equal(get(0xb54960),1);
assert.equal(get(0xb5495c),1);
console.log('CRT CPU feature probes and SSE2 test returned');
const memory=until('GlobalMemoryStatus',1);
assert.equal(memory.reason,'checkpoint');
assert.equal(memory.site,0x4010b0);
assert.equal(get(memory.esp),0x4010cb);
assert.equal(get(memory.esp+8),0xaae8d0);
assert.equal(get(memory.esp+12),0xaa207c);
assert.equal(runtime.stats().exceptionFilter,0x96b798);
console.log('C++ initializer table entered the guest allocator at 004010B0');
function until(name,words) {
  halt=name;
  checkpoints[halt]=words;
  for (let i=0;i<2048;i++) {
    const result=runtime.run({limit:2048});
    if (['call-budget','budget'].includes(result.reason)) continue;
    assert.equal(result.reason,'checkpoint',JSON.stringify(result));
    return result;
  }
  assert.fail('checkpoint timeout '+name);
}
const log=until('DeleteFileA',1);
assert.equal(log.site,0x48cd26);
assert.equal(get(log.esp),0x48cd2f);
assert.equal(get(0xaae94c),0x10000000);
assert.equal(get(0xaae958),0x10000000);
assert.equal(runtime.stats().virtual.committed,0x10001000);
assert.equal(runtime.stats().calls['kernel32.dll!VirtualAlloc'],1);
console.log('256 MiB guest allocation succeeded and the log constructor ran');
const semaphore=until('CreateSemaphoreA',4);
assert.equal(semaphore.site,0x9b6700);
assert.equal(runtime.stats().calls['kernel32.dll!DeleteFileA'],3);
assert.deepEqual([1,2,3,4].map(i=>get(semaphore.esp+4*i)),[0,1,1,0]);
console.log('startup log cleanup reached the first unnamed semaphore');
const profile=until('GetPrivateProfileIntA',4);
const text=p=>new TextDecoder().decode(runtime.guest.subarray(p,p+96)).split('\0')[0];
assert.equal(profile.site,0x40dc7e);
assert.equal(text(get(profile.esp+4)),'General');
assert.equal(text(get(profile.esp+8)),'bUseMyGamesDirectory');
assert.equal(get(profile.esp+12),1);
assert.equal(text(get(profile.esp+16)),'.\\Oblivion.ini');
assert.equal(runtime.stats().semaphores,2);
for (let i=0;i<28;i++) assert.equal(get(0xae2160+16*i),0xa266c4);
console.log('C++ array initialized and CRT formatted the initial INI path');
