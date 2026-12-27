// Compare complete and abbreviated turns on the same real Wasm import stubs.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';
import {createRuntime} from '../../web/host/runtime.mjs';

const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const module=await WebAssembly.compile(await readFile(join(process.argv[2]??'build/post','oblivion.wasm')));
const ready=Promise.resolve(),ret=0x6d22f1;
async function check(mode) {
  const w=(await WebAssembly.instantiate(module)).exports;
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  let request;
  // Arm each import after scheduler.before() selects the active stack.
  const driver={...w,run(budget) {
    const [name,...args]=request;
    if (typeof name==='number') regs[8]=name;
    else {
      regs[8]=Number(imports.find(i=>i.name===name).stubVA);
      regs[4]-=4*(1+args.length);
      rt.view.setUint32(regs[4],ret,true);
      args.forEach((x,i)=>rt.view.setUint32(regs[4]+4+i*4,x,true));
    }
    return w.run(budget);
  }};
  let pending=true;
  const service={words:name=>name==='Sleep'?1:undefined,
    call:()=>pending?{pending:'io',ready}:0};
  const rt=createRuntime(driver,{layout,imports,services:[service]});
  const next=rt[mode];
  assert.throws(()=>next(0),/block budget/);
  request=[0xffffffff];
  const stop=next(1);
  assert.ok(!stop.handled && stop.reason && stop.pc===request[0]);
  assert.equal(stop.site,w.last()>>>0);
  request=['Sleep',0];
  const io=next(1);
  assert.equal(io.reason,'io');
  assert.equal(io.site,w.last()>>>0);
  assert.equal(io.ready,ready);
  assert.equal(io.symbol,'kernel32.dll!Sleep');
  assert.equal(io.esp,regs[4]);
  assert.equal(io.thread,1);
  assert.equal(rt.stats().calls[io.symbol],undefined);
  pending=false;
  // Retry the pending frame without pushing a second copy.
  request=[io.pc];
  const retry=next(1);
  assert.equal(retry.handled,true);
  assert.equal(regs[8],ret);
  const frames=[];
  function invoke(name,...args) {
    request=[name,...args];
    const event=next(1);
    if (mode==='poll') {
      assert.equal(event,retry);
      assert.deepEqual(event,{handled:true});
      assert.ok(Object.isFrozen(event));
    } else {
      assert.equal(event.symbol,'kernel32.dll!'+name);
      assert.equal(event.next,ret);
      assert.equal(event.site,w.last()>>>0);
    }
    frames.push([...regs,w.last()]);
  }
  const tid='GetCurrentThreadId';
  request=[tid];
  const events=[];
  assert.equal(rt.run({limit:2,observe:r=>events.push(r)}).reason,'call-budget');
  assert.notEqual(events[0],events[1]);
  assert.equal(rt.run({limit:1}).reason,'call-budget');
  invoke('CreateThread',0,0,0x475d30,0x9000000,0,0);
  for (let i=0;i<32;i++) {
    invoke(tid);
    assert.equal(regs[0],2);
  }
  invoke(tid);
  assert.equal(regs[0],1);
  invoke('Sleep',0);
  invoke(tid);
  assert.equal(regs[0],2);
  assert.equal(events[0].symbol,'kernel32.dll!'+tid);
  assert.equal(events[0].thread,1);
  assert.equal(events[0].eax,1);
  const {threads,calls}=rt.stats();
  assert.equal(threads.switches,3);
  assert.equal(calls[io.symbol],2);
  return {frames,stop,io,events,threads,calls};
}
assert.deepEqual(await check('poll'),await check('step'));
console.log('poll preserves guest state, scheduler turns, observed events and stops');
