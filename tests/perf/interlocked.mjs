// The Wasm trial needs run_interlocked_v1. The JS-only binding trial uses
// an existing unmodified Wasm module with a private host tree.
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import test from 'node:test';
import assert from 'node:assert/strict';
import {createRuntime as control} from '../../web/host/runtime.mjs';

const js=process.env.REOBLIVION_BOUND_REFS;
const directory=js??process.env.REOBLIVION_INTERLOCKED;
test(js?'bound JS Interlocked arithmetic':'experimental one-turn Interlocked arithmetic', {
  skip:directory?false:'requires REOBLIVION_INTERLOCKED or REOBLIVION_BOUND_REFS'
}, runTrial);

async function runTrial() {
  const host=resolve(directory,js?'web/host':'host/web/host');
  const {createRuntime}=await import(pathToFileURL(resolve(host,'runtime.mjs')));
  const proof=js?await import(pathToFileURL(resolve(host,'locals.mjs'))):null;

  const source=js?'generated/post':resolve(directory,'source');
  const build=js?(process.env.REOBLIVION_REF_BUILD??'build/post'):resolve(directory,'build');
  const {layout}=JSON.parse(await readFile(resolve(source,'initializers/initializers.json')));
  const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
  const module=await WebAssembly.compile(await readFile(resolve(build,'oblivion.wasm')));
  const pc=name=>Number(imports.find(r=>r.name===name).stubVA);
  const inc=pc('InterlockedIncrement'),dec=pc('InterlockedDecrement');
  const ret=0x6d22f1,word=0x19000000,sp=0x19000040;
  async function trial(fastInterlocked) {
    const w=(await WebAssembly.instantiate(module)).exports;
    const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
    const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
    const hits=[];
    let arm;
    const driver={...w,run(n){ arm?.();return w.run(n); },
      run_interlocked_v1(n,a,b){
        arm?.();
        const result=w.run_interlocked_v1(n,a,b);
        if (result>=0x1000) hits.push(result);
        return result;
      }};
    // Use the callback / I/O protocol from scene_poll in addition to a
    // plain yielding Sleep(0) under two runnable threads.
    function* sequence() {
      const reply=yield {target:0x475d30,args:[]};
      return reply.eax+1;
    }
    let pending=true;
    const services=[{
      words:name=>name==='Sleep'?1:undefined,
      call(_,[arg]) {
        if (arg===1) return {sequence:sequence()};
        if (arg===2 && pending) return {pending:'io',ready:Promise.resolve()};
        return 0;
      }
    }];
    const rt=(fastInterlocked?createRuntime:control)(driver,{
      layout,imports,services,fastInterlocked,clock:{now:()=>5}
    });
    if (js && fastInterlocked) {
      for (const [name,delta] of [['InterlockedIncrement',1],['InterlockedDecrement',-1]]) {
        const callback=rt.locals.scalar(name);
        const match=proof.referenceBinding(callback,rt.view,1);
        assert.equal(match.delta,delta);
        assert.ok(Object.isFrozen(match));
        assert.equal(proof.referenceBinding(callback,rt.view,0),undefined);
        assert.equal(proof.referenceBinding(callback.bind(null),rt.view,1),undefined);
        assert.equal(proof.referenceBinding(callback,new DataView(rt.view.buffer,rt.view.byteOffset,8),1),undefined);
      }
      const tid=rt.locals.scalar('GetCurrentThreadId');
      assert.equal(proof.referenceBinding(tid,rt.view,0).delta,0);
      assert.equal(proof.referenceBinding(tid,rt.view,1),undefined);
      assert.equal(proof.referenceBinding(rt.locals.scalar('GetLastError'),rt.view,0),undefined);
    }
    const put=(p,x)=>rt.view.setUint32(p,x,true),get=p=>rt.view.getUint32(p,true);
    const log=[];
    function record(event) {
      const {threads,calls}=rt.stats();
      log.push({event,cpu:cpu.slice(),flags:w.flags(),site:w.last(),stop:w.stop_reason(),
        data:rt.guest.slice(word,sp+24),threads,calls});
    }
    function set(target,p=word,stack=sp,next=ret) {
      regs[4]=stack;regs[8]=target;
      put(stack,next);put(stack+4,p);
    }
    for (const target of [inc,dec]) {
      for (const initial of [0,1,0xffffffff,0x7fffffff,0x80000000]) {
        for (const address of [word,65536,w.capacity()-4]) {
          set(target,address,sp+1);
          put(address,initial);
          const event=rt.poll(1);
          assert.deepEqual(event,{handled:true});
          assert.equal(get(address),(initial+(target===inc?1:-1))>>>0);
          assert.equal(regs[0],get(address));
          assert.equal(regs[4],sp+9);
          assert.equal(regs[8],ret);
          record(event);
        }
      }
      for (const address of [sp,sp+4]) {
        set(target,address);
        const event=rt.poll();
        assert.equal(regs[8],ret);
        assert.equal(regs[0],get(address));
        record(event);
      }
    }
    // Use the actual one-instruction RET from scene_returns.mjs. A budget
    // stop between the RET and the import must not complete the call early.
    const site=0x401027;
    for (const budget of [1,2]) {
      set(inc,word,sp+4);
      put(sp,inc);
      regs[4]=sp;regs[8]=site;
      const before=get(word);
      let event=rt.poll(budget);
      if (budget===1) {
        assert.equal(event.reason,'budget');
        assert.equal(regs[8],inc);
        assert.equal(get(word),before);
        record(event);
        event=rt.poll(1);
      }
      assert.equal(event.handled,true);
      assert.equal(w.last(),site);
      assert.equal(get(word),(before+1)>>>0);
      assert.equal(regs[4],sp+12);
      assert.equal(regs[8],ret);
      record(event);
    }
    const previous=hits.length;
    for (const [stack,p,next,pattern] of [
        [sp,0,ret,/interlocked/],[sp,65532,ret,/interlocked/],[sp,word+1,ret,/interlocked/],
        [sp,w.capacity(),ret,/interlocked/],[sp,0xfffffffc,ret,/interlocked/],
        [sp,word,0,/return PC/],[sp,word,0xffffffff,/return PC/],
        [65535,word,ret,/guest stack/],[w.capacity()-4,word,ret,/guest stack/]]) {
      if (stack+8<=w.capacity()) set(inc,p,stack,next);
      else {regs[4]=stack;regs[8]=inc;}
      const before=cpu.slice(),value=get(word),calls=rt.stats().calls;
      assert.throws(()=>rt.poll(),pattern);
      assert.deepEqual(cpu,before);
      assert.equal(get(word),value);
      assert.deepEqual(rt.stats().calls,calls);
      record(pattern.source);
    }
    set(inc);
    const step=rt.step();
    assert.equal(step.symbol,'kernel32.dll!InterlockedIncrement');
    record(step);
    set(dec);
    const observed=[];
    assert.equal(rt.run({limit:1,observe:r=>observed.push(r)}).reason,'call-budget');
    assert.equal(observed[0].symbol,'kernel32.dll!InterlockedDecrement');
    record(observed);
    assert.equal(hits.length,previous);
    set(inc);
    assert.throws(()=>rt.poll(0),/block budget/);
    record(rt.run({limit:1}));
    assert.equal(regs[8],ret);
    // Install a frame after scheduler.before() selects the active CPU.
    // Restore real stacks before creating the second runnable guest.
    regs[4]=get(rt.locals.teb(1)+4)-256;
    // Confirm the new entry does not swallow a non-import stop.
    regs[6]=0x9000000;
    put(regs[6]+0x1a4,regs[6]+0x400);
    regs[8]=0x74b960;
    const query=rt.poll(1);
    assert.equal(query.symbol,'x86!rdtsc');
    assert.equal(regs[8],0x74b96e);
    assert.equal(regs[0],5000000);
    record(query);
    const stack=regs[4];
    set(pc('Sleep'),1,stack-8);
    const callback=rt.poll(1);
    assert.equal(callback.callback,true);
    record(callback);
    const sentinel=regs[4];
    set(inc,word,sentinel-8);
    record(rt.poll(1));
    assert.equal(regs[4],sentinel);
    regs[8]=get(sentinel);
    regs[4]+=4;
    const resumed=rt.poll(1);
    assert.equal(resumed.eax,get(word)+1);
    assert.equal(regs[4],stack);
    record(resumed);
    set(pc('Sleep'),2,stack-8);
    const io=rt.poll(1);
    assert.equal(io.reason,'io');
    await io.ready;
    assert.equal(regs[4],stack-8);
    pending=false;
    record(rt.poll(1));
    assert.equal(regs[4],stack);
    function invoke(target,args) {
      arm=()=>{
        const stack=regs[4]-4*(args.length+1);
        [ret,...args].forEach((v,i)=>put(stack+4*i,v));
        regs[4]=stack;regs[8]=target;
      };
      const event=rt.poll(1);
      arm=undefined;
      assert.equal(event.handled,true);
      record(event);
      return rt.stats().threads.active;
    }
    invoke(pc('CreateThread'),[0,0,0x475d30,0,0,0]);
    for (let i=0;i<32;i++) assert.equal(invoke(i%2?inc:dec,[word]),2);
    assert.equal(invoke(inc,[word]),1);
    assert.equal(invoke(pc('Sleep'),[0]),1);
    assert.equal(invoke(dec,[word]),2);
    assert.equal(rt.stats().threads.switches,3);
    if (js) {
      assert.equal(invoke(pc('GetCurrentThreadId'),[]),2);
      assert.equal(regs[0],2);
      assert.equal(invoke(pc('Sleep'),[0]),2);
      assert.equal(invoke(pc('GetCurrentThreadId'),[]),1);
      assert.equal(regs[0],1);
      assert.equal(rt.stats().threads.switches,4);
    }
    assert.equal(hits.length,fastInterlocked && !js?72:0);
    return log;
  }
  assert.deepEqual(await trial(true),await trial(false));
  console.log('Matched import results, CPU bytes, memory, stops, observed calls and scheduler switches.');

  // Every fallback below must be handled by the original JS path.
  async function fallback({mutable=false,detached=false,bad=false,absent=false}) {
    const w=(await WebAssembly.instantiate(module)).exports;
    const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
    const slots=bad?imports.map(r=>Number(r.stubVA)===inc?{...r,stackWords:2}:r):imports;
    const driver={...w,run_interlocked_v1:absent?undefined:()=>assert.fail('unexpected fast entry')};
    const services=mutable?[{mutableBindings:true,words:()=>undefined}]:[];
    const rt=createRuntime(driver,{layout,imports:slots,services,fastInterlocked:true});
    if (detached) rt.locals.detach(1);
    regs[4]=sp;regs[8]=inc;
    rt.view.setUint32(sp,ret,true);
    rt.view.setUint32(sp+4,word,true);
    if (bad || detached) {
      assert.throws(()=>rt.poll(),bad?/unexpected startup signature/:/unknown guest thread/);
      assert.equal(regs[4],sp);
      assert.equal(regs[8],inc);
      assert.equal(rt.view.getUint32(word,true),0);
      if (js && detached) {
        regs[8]=pc('GetCurrentThreadId');
        assert.throws(()=>rt.poll(),/unknown guest thread/);
        assert.equal(regs[4],sp);
        assert.equal(regs[8],pc('GetCurrentThreadId'));
      }
    } else {
      assert.deepEqual(rt.poll(),{handled:true});
      assert.equal(rt.view.getUint32(word,true),1);
      assert.equal(rt.stats().calls['kernel32.dll!InterlockedIncrement'],1);
    }
  }
  for (const flag of ['mutable','detached','bad','absent']) await fallback({[flag]:true});
  console.log('Mutable, detached, invalid-signature and optional-export fallbacks verified.');
}
