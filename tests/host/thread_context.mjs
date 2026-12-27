import {createRuntime} from '../../web/host/runtime.mjs';
import {watchMenu} from '../../tools/menu_input.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const get=p=>view.getUint32(p,true), put=(p,v)=>view.setUint32(p,v,true);
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
// Bind the optional views once. Both must follow switches in place.
const last=w.last_address && new Uint32Array(w.memory.buffer,w.last_address(),1);
const reason=w.stop_address && new Uint32Array(w.memory.buffer,w.stop_address(),1);
function checkStop() {
  if (last) assert.equal(last[0],w.last()>>>0);
  if (reason) assert.equal(reason[0],w.stop_reason());
}
const object=0x9000000,entry=0x475d30,main=0xe00000,child=0xe10000;
w.initialize_sections();
w.bind_imports();
w.enter(0x74b960);
regs[6]=object;
put(object+0x1a4,object+0x400);
assert.equal(w.run(1),6); // Leave a real RDTSC continuation pending.
checkStop();
assert.equal(w.pc(),0x74b96c);
const site=w.last();
const tls=p=>get(get(p+0x2c));
put(tls(main),0xfeed);
put(main,regs[4]-8);
const saved=cpu.slice();
for (const [slot,pc] of [[0,entry],[32,entry],[1,entry+1],[1,0x42e310]])
  assert.equal(w.thread_prepare(slot,pc,object),0);
assert.equal(w.thread_switch(1),0);
assert.equal(w.thread_prepare(1,entry,object),child);
assert.equal(w.thread_prepare(1,entry,object),0);
assert.deepEqual(cpu,saved);
assert.equal(get(child),0xffffffff);
assert.notEqual(tls(child),tls(main));
assert.equal(get(tls(child)),get(0xb56000));
assert.equal(w.thread_switch(1),1);
checkStop();
assert.equal(regs[8],entry);
assert.equal(get(regs[4]),0x20000);
assert.equal(get(regs[4]+4),object);
assert.equal(w.flags(),0x202);
assert.equal(w.stop_reason(),0);
assert.equal(w.last(),0);
const sp=regs[4];
put(object,0x9f20fc);
put(object+0x28,0x60000000);
assert.equal(w.run(1),0);
assert.equal(w.pc(),0x42e310);
assert.equal(w.run(16),2);
checkStop();
assert.equal(w.pc(),get(0x9eb0b8));
assert.deepEqual([get(regs[4]),get(regs[4]+4),get(regs[4]+8)],[0x42e33f,0x60000000,0xffffffff]);
assert.equal(w.thread_retire(1),0);
// Cover all CPU bytes, including x87, flags, FS, MMX and XMM lanes.
const waiting=cpu.slice();
cpu.fill(0x5a);
assert.equal(w.thread_switch(0),1);
checkStop();
assert.equal(w.thread_retire(1),0);
assert.deepEqual(cpu,saved);
assert.equal(get(tls(main)),0xfeed);
assert.equal(get(main),regs[4]-8);
assert.equal(w.last(),site);
assert.equal(w.run(1),6);
assert.equal(w.resume_cpu(w.pc(),6),1);
checkStop();
assert.equal(w.thread_switch(1),1);
checkStop();
assert.ok(cpu.every(v=>v===0x5a));
assert.equal(w.stop_reason(),2);
cpu.set(waiting);
// Return at the real stdcall epilogue to check that the slot can be reused.
regs[8]=0x475d3c;
regs[4]=sp;
assert.equal(w.run(2),1);
checkStop();
assert.equal(regs[4],sp+8);
assert.equal(w.thread_switch(0),1);
checkStop();
assert.equal(w.pc(),0x74b96e);
assert.equal(w.thread_retire(1),1);
assert.equal(w.thread_switch(1),0);
assert.equal(w.thread_prepare(1,entry,0),child);
assert.equal(get(sp-4),0);
assert.equal(get(sp+4),0);
console.log('Thread thunk, initial wait, full context round trip, pending query and slot reuse verified');

const filter=new Uint8Array(w.memory.buffer,w.watch_filter(),4096);
const start=0x8be555,camera=object+0x800;
function startWatch() {
  w.enter(start);
  regs[6]=camera;
  put(camera+0x280,0);
}
filter[0x560]=1;
startWatch();
assert.equal(w.run_watched(12),0);
checkStop();
assert.equal(w.watch_left(),11);
assert.equal(w.pc(),0x8be560);
assert.equal(w.run_watched(1),0);
assert.equal(w.watch_left(),0);
assert.equal(w.pc(),0x8be567);
const snapshot=cpu.slice();
startWatch();
assert.equal(w.run(2),0);
assert.deepEqual(cpu,snapshot);
w.enter(0x74b960);
regs[6]=object;
assert.equal(w.run_watched(7),6);
checkStop();
assert.equal(w.pc(),0x74b96c);
assert.equal(w.watch_left(),6);
console.log('filtered Wasm scan preserves CPU, exact budget and RDTSC stop');

// The debug driver returns early at a watched PC. The runtime must expose
// that exact EIP and resume from the same CPU window after disabling it.
const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const watch=watchMenu(w,pc=>pc===0x8be560,[0x8be560]);
const rt=createRuntime(watch.driver,{layout,imports});
startWatch();
watch.enable(true);
const stopped=rt.step(12);
assert.equal(stopped.reason,'budget');
assert.deepEqual([stopped.pc,w.pc(),regs[8]],[0x8be560,0x8be560,0x8be560]);
watch.enable(false);
const resumed=rt.step(1);
checkStop();
assert.deepEqual([resumed.pc,w.pc(),regs[8]],[0x8be567,0x8be567,0x8be567]);
console.log('runtime and debug driver agree on watched and resumed EIP');

// Enter the same stdcall frame through both binding paths. The view path
// must not call back into Wasm to obtain an already exposed word.
if (last && reason) {
  const pc=Number(imports.find(i=>i.name==='GetCurrentThreadId').stubVA);
  function invoke(direct) {
    const unexpected=()=>assert.fail('redundant Wasm status query');
    const driver=direct?{...w,last:unexpected,pc:unexpected,stop_reason:unexpected}:
                        {...w,last_address:undefined,stop_address:undefined};
    const runtime=createRuntime(driver,{layout,imports});
    regs[8]=pc;
    put(regs[4],0x6d22f1);
    const event=runtime.step(1);
    checkStop();
    assert.equal(event.symbol,'kernel32.dll!GetCurrentThreadId');
    assert.equal(event.eax,1);
    return {event,cpu:cpu.slice()};
  }
  assert.deepEqual(invoke(true),invoke(false));
  const threaded=createRuntime(w,{layout,imports});
  const seen=[];
  for (const name of ['GetCurrentThreadId','GetCurrentProcessId']) {
    const stub=Number(imports.find(i=>i.name===name).stubVA);
    const esp=regs[4]-16;
    regs[4]=esp;
    regs[8]=stub;
    put(esp,0x6d22f1);
    const event=threaded.step(1);
    seen.push(event);
    assert.deepEqual(event,{handled:true,pc:stub,symbol:'kernel32.dll!'+name,esp,
      next:0x6d22f1,eax:1,site:w.last()>>>0,thread:1});
  }
  assert.notEqual(seen[0],seen[1]);
  assert.equal(seen[0].symbol,'kernel32.dll!GetCurrentThreadId');
  const single=createRuntime({...w,thread_prepare:undefined},{layout,imports});
  regs[8]=pc;
  put(regs[4],0x6d22f1);
  const event=single.step(1);
  assert.equal(event.site,w.last()>>>0);
  assert.equal('thread' in event,false);
  console.log('direct and legacy stop state agree at a stdcall boundary');
}

if (w.thread_prepare) {
  // Arm one real import frame after each scheduler decision so that both
  // threads use the live CPU window. Each successful return must charge
  // exactly one turn, including the import that creates the second task.
  let nextCall;
  const driver={...w,run(budget) {
    const [name,...args]=nextCall;
    const stub=Number(imports.find(i=>i.name===name).stubVA);
    regs[4]-=4*(1+args.length);
    regs[8]=stub;
    put(regs[4],0x6d22f1);
    args.forEach((value,i)=>put(regs[4]+4+i*4,value));
    return w.run(budget);
  }};
  const runtime=createRuntime(driver,{layout,imports});
  function invoke(thread,name,...args) {
    nextCall=[name,...args];
    const event=runtime.step(1);
    assert.equal(event.symbol,'kernel32.dll!'+name);
    assert.equal(event.thread,thread);
    assert.equal(event.next,0x6d22f1);
    if (name==='GetCurrentThreadId') assert.equal(event.eax,thread);
    return event;
  }
  const created=invoke(1,'CreateThread',0,0,entry,object,0,0);
  for (let i=0;i<32;i++) invoke(2,'GetCurrentThreadId');
  invoke(1,'GetCurrentThreadId');
  invoke(1,'Sleep',0);
  invoke(2,'GetCurrentThreadId');
  assert.equal(created.thread,1);
  assert.equal(runtime.stats().threads.switches,3);
  console.log('scheduled stdcall commits charge exactly one turn and yield on creation and sleep');
}
