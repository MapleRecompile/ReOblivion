// Replay the five most frequent kernel32 imports from scene-blocks.json.
// Both routes enter the actual Wasm stubs and validate the stdcall frame.
import {readFile} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
import {criticalSections} from '../../web/host/critical.mjs';
import {threadLocals} from '../../web/host/locals.mjs';
import {startupHost} from '../../web/host/startup.mjs';

const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
const memory=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const lock=0x19000000,counter=lock+32,ret=0x6d22f1;
w.enter(ret);
const sp=cpu[4];
const locals=threadLocals(guest,layout);
locals.attach(1,0);
const critical=criticalSections(guest);
critical.call('InitializeCriticalSection',[lock],1);
const compareStops=process.argv.includes('--stop-views');
// A second checkout can supply the host dispatch under test. Both sides
// then see the same scalar providers, CPU state and live stop address.
const baseline=process.argv.indexOf('--baseline-host');
const previous=baseline<0?null:(await import(pathToFileURL(
  resolve(process.argv[baseline+1],'web/host/startup.mjs')))).startupHost;
assert.ok(!(previous && compareStops),'select one comparison');
const site=compareStops?new Uint32Array(w.memory.buffer,w.last_address(),1):null;
const generic=previous?previous(w,imports,{locals,critical}):compareStops
  ?startupHost({...w,stop_address:undefined},imports,{locals,critical})
  :startupHost(w,imports,{locals:{...locals,scalar:null},critical:{...critical,scalar:null}});
const scalar=startupHost(w,imports,{locals,critical});
const stub=name=>Number(imports.find(i=>i.name===name).stubVA);
const enter=stub('EnterCriticalSection'),leave=stub('LeaveCriticalSection');
const inc=stub('InterlockedIncrement'),dec=stub('InterlockedDecrement'),tid=stub('GetCurrentThreadId');
function arm(pc,arg) {
  cpu[4]=sp;
  cpu[8]=pc;
  memory.setUint32(sp,ret,true);
  memory.setUint32(sp+4,arg,true);
  if (w.run(1)!==2) throw Error('expected guest import');
}
function invoke(host,pc,arg,expected) {
  arm(pc,arg);
  if (compareStops && (host===generic?w.last()>>>0:site[0])!==0) throw Error('import site');
  const event=host.handle(1);
  if (!event.handled || event.eax!==expected || cpu[0]!==expected || cpu[8]!==ret ||
      cpu[4]!==sp+(pc===tid?4:8)) throw Error('unexpected import return');
}
// A contended Enter must retain the exact call until the owner releases it.
for (const host of [generic,scalar]) {
  invoke(host,enter,lock,1);
  arm(enter,lock);
  const before=cpu.slice();
  const result=host.handle(2);
  assert.deepEqual([result.reason,result.owner,result.address],['wait',1,lock]);
  assert.deepEqual(cpu,before);
  critical.call('LeaveCriticalSection',[lock],1);
  assert.equal(host.handle(2).eax,1);
  critical.call('LeaveCriticalSection',[lock],2);
}
const rounds=11,cycles=20000,times=[[],[]];
for (let r=-3;r<rounds;r++) for (const i of (r%2?[1,0]:[0,1])) {
  const host=i?scalar:generic;
  const start=performance.now();
  for (let j=0;j<cycles;j++) {
    invoke(host,enter,lock,1);
    invoke(host,tid,0,1);
    invoke(host,inc,counter,1);
    invoke(host,dec,counter,0);
    invoke(host,leave,lock,0);
  }
  const ms=performance.now()-start;
  if (r>=0) times[i].push(ms);
  assert.equal(memory.getUint32(counter,true),0);
  assert.equal(memory.getUint32(lock+4,true),0xffffffff);
}
const [genericMs,scalarMs]=times.map(list=>list.sort((a,b)=>a-b)[5]);
const timings=previous?{baselineMs:genericMs,currentMs:scalarMs}:compareStops?{exportsMs:genericMs,viewsMs:scalarMs}:{genericMs,scalarMs};
console.log(JSON.stringify({rounds,calls:cycles*5,...timings}));
