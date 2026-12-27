// Exercise runtime.step, stdcall and scheduler for the five most common
// kernel32 symbols in scene-blocks.json. Exclude preparation and compilation.
import {readFile} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
// --poll checks guest state equally on legacy step and new poll runtimes.
const poll=process.argv.includes('--poll');
const [build='build/post',base='.',candidate='.']=process.argv.slice(2).filter(x=>x!=='--poll');
const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const module=await WebAssembly.compile(await readFile(join(build,'oblivion.wasm')));
const lock=0x19000000,counter=lock+32,ret=0x6d22f1;
const id=name=>Number(imports.find(i=>i.name===name).stubVA);
const enter=id('EnterCriticalSection'),leave=id('LeaveCriticalSection');
const tid=id('GetCurrentThreadId'),inc=id('InterlockedIncrement'),dec=id('InterlockedDecrement');
const cycles=20000,rounds=17;
async function prepare(dir) {
  const {createRuntime}=await import(pathToFileURL(resolve(dir,'web/host/runtime.mjs')));
  const w=(await WebAssembly.instantiate(module)).exports;
  const rt=createRuntime(w,{layout,imports});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const sp=regs[4]-64;
  const next=poll?(rt.poll??rt.step):rt.step;
  function invoke(pc,arg,expected,words=1) {
    regs[4]=sp;
    regs[8]=pc;
    rt.view.setUint32(sp,ret,true);
    rt.view.setUint32(sp+4,arg,true);
    const event=next(65536);
    if (!event.handled || event.reason || regs[0]!==expected ||
        (!poll && (event.thread!==1 || event.pc!==pc || event.eax!==expected)) ||
        regs[8]!==ret || regs[4]!==sp+4*(words+1)) throw Error('unexpected import return');
  }
  invoke(id('InitializeCriticalSection'),lock,1);
  [0,0x475d30,0,4,0].forEach((x,i)=>rt.view.setUint32(sp+8+4*i,x,true));
  invoke(id('CreateThread'),0,0x67000000,6);
  assert.deepEqual(rt.stats().threads.tasks.map(t=>t.suspended),[0,1]);
  let iterations=0;
  return ()=>{
    const start=performance.now();
    for (let n=0;n<cycles;n++) {
      invoke(enter,lock,1);
      invoke(tid,0,1,0);
      invoke(inc,counter,1);
      invoke(dec,counter,0);
      invoke(leave,lock,0);
    }
    const elapsed=performance.now()-start;
    assert.equal(rt.view.getUint32(counter,true),0);
    assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
    iterations+=cycles;
    const {calls,threads}=rt.stats();
    assert.equal(threads.switches,0);
    for (const name of ['EnterCriticalSection','GetCurrentThreadId','InterlockedIncrement',
                        'InterlockedDecrement','LeaveCriticalSection'])
      assert.equal(calls['kernel32.dll!'+name],iterations);
    return elapsed;
  };
}
const runs=[await prepare(base),await prepare(candidate)],times=[[],[]];
for (let r=-3;r<rounds;r++) for (const k of r%2?[1,0]:[0,1]) {
  const t=runs[k]();
  if (r>=0) times[k].push(t);
}
const medianMs=times.map(list=>list.sort((a,b)=>a-b)[8]);
console.log(JSON.stringify({calls:cycles*5,rounds,medianMs}));
