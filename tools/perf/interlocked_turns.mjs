// Alternate original and trial JS using two instances of the same Wasm module.
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
const [trial]=process.argv.slice(2).filter(x=>!x.startsWith('--'));
const reverse=process.argv.includes('--reverse'),enabled=!process.argv.includes('--disabled');
const {layout}=JSON.parse(await readFile(resolve(trial,'source/initializers/initializers.json')));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const module=await WebAssembly.compile(await readFile(resolve(trial,'build/oblivion.wasm')));
const lock=0x19000000,counter=lock+32,ret=0x6d22f1;
const rounds=13,calls=96000;
async function prepare(dir,fastInterlocked) {
  const {createRuntime}=await import(pathToFileURL(resolve(dir,'web/host/runtime.mjs')));
  const w=(await WebAssembly.instantiate(module)).exports;
  if (fastInterlocked) assert.equal(typeof w.run_interlocked_v1,'function');
  const rt=createRuntime(w,{layout,imports,fastInterlocked});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  let sp=regs[4]-64,total=0;
  function frame(name,eax,...args) {
    sp-=64;
    [ret,...args].forEach((x,i)=>rt.view.setUint32(sp+4*i,x,true));
    return {sp,top:sp+4+args.length*4,eax,pc:Number(imports.find(r=>r.name===name).stubVA)};
  }
  function invoke(f) {
    regs[4]=f.sp;
    regs[8]=f.pc;
    const result=rt.poll(65536);
    if (!result.handled || regs[0]!==f.eax || regs[4]!==f.top || regs[8]!==ret)
      throw Error('wrong import return');
  }
  invoke(frame('InitializeCriticalSection',1,lock));
  invoke(frame('CreateThread',0x67000000,0,0,0x475d30,0,4,0));
  const refs=[frame('InterlockedIncrement',1,counter),frame('InterlockedDecrement',0,counter)];
  const other=[frame('EnterCriticalSection',1,lock),frame('GetCurrentThreadId',1),
    frame('LeaveCriticalSection',0,lock)];
  const mixed=[...other,...refs,...refs,...refs,...other,...refs,...refs];
  const cases={refs,mixed,other};
  return key=>{
    const frames=cases[key];
    const start=performance.now();
    for (let i=0;i<calls;i++) invoke(frames[i%frames.length]);
    const ms=performance.now()-start;
    total+=calls;
    const stats=rt.stats();
    assert.equal(stats.threads.switches,0);
    assert.equal(rt.view.getUint32(counter,true),0);
    assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
    assert.equal(Object.values(stats.calls).reduce((sum,n)=>sum+n,0),total+2);
    return ms;
  };
}
const order=reverse?[1,0]:[0,1],runs=[];
for (const i of order) runs[i]=await prepare(i?resolve(trial,'host'):'.',i===1 && enabled);
const results={};
for (const key of ['refs','mixed','other']) {
  const times=[[],[]];
  for (let r=-4;r<rounds;r++) for (const i of r%2?order.toReversed():order) {
    const elapsed=runs[i](key);
    if (r>=0) times[i].push(elapsed);
  }
  results[key]=times.map(row=>row.sort((a,b)=>a-b)[rounds>>1]);
}
console.log(JSON.stringify({reverse,enabled,calls,rounds,results}));
