// Compare two JS host trees with the same PE import stubs and a suspended peer.
// Measure the current thread separately from wall time during concurrent builds.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

const [base='.',candidate='.',build='build/post']=process.argv.slice(2).filter(x=>!x.startsWith('--'));
const reverse=process.argv.includes('--reverse'),step=process.argv.includes('--step');
const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const module=await WebAssembly.compile(await readFile(resolve(build,'oblivion.wasm')));
const lock=0x19000000,counter=lock+32,ret=0x6d22f1;
const calls=48000,groups=7;
async function prepare(dir) {
  const {createRuntime}=await import(pathToFileURL(resolve(dir,'web/host/runtime.mjs')));
  const w=(await WebAssembly.instantiate(module)).exports;
  const rt=createRuntime(w,{layout,imports});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
  const next=step?rt.step:rt.poll;
  let sp=regs[4]-64;
  const expected={};
  function frame(name,eax,...args) {
    sp-=64;
    [ret,...args].forEach((x,i)=>rt.view.setUint32(sp+4*i,x,true));
    const pc=Number(imports.find(r=>r.name===name).stubVA);
    return {sp,top:sp+4+args.length*4,eax,pc,symbol:'kernel32.dll!'+name};
  }
  function invoke(f) {
    regs[4]=f.sp;
    regs[8]=f.pc;
    const result=next(65536);
    if (!result.handled || result.reason || regs[0]!==f.eax || regs[4]!==f.top || regs[8]!==ret ||
        (step && (result.pc!==f.pc || result.esp!==f.sp || result.thread!==1 ||
                  result.eax!==f.eax || result.symbol!==f.symbol))) throw Error('wrong import return');
  }
  for (const f of [frame('InitializeCriticalSection',1,lock),
    frame('CreateThread',0x67000000,0,0,0x475d30,0,4,0),frame('TlsAlloc',0),
    frame('TlsSetValue',1,0,99),frame('SetLastError',0,123)]) {
    invoke(f);
    expected[f.symbol]=1;
  }
  const refs=[frame('InterlockedIncrement',1,counter),frame('InterlockedDecrement',0,counter)];
  const other=[frame('EnterCriticalSection',1,lock),frame('GetCurrentThreadId',1),
    frame('LeaveCriticalSection',0,lock)];
  const mixed=[...other,...refs,...refs,...refs,...other,...refs,...refs];
  const tls=[frame('GetLastError',123),frame('TlsGetValue',99,0),frame('SetLastError',0,123)];
  const generic=[frame('InterlockedExchange',0,counter,42),frame('InterlockedExchange',42,counter,0)];
  const cases={mixed,refs,other,tls,generic};
  return key=>{
    const frames=cases[key];
    assert.equal(calls%frames.length,0);
    const start=process.threadCpuUsage(),t=performance.now();
    for (let i=0;i<calls;i++) invoke(frames[i%frames.length]);
    const wall=performance.now()-t;
    const {user,system}=process.threadCpuUsage(start);
    for (const {symbol} of frames) expected[symbol]=(expected[symbol]??0)+calls/frames.length;
    const stats=rt.stats();
    assert.deepEqual(stats.calls,expected);
    assert.equal(stats.threads.switches,0);
    assert.deepEqual(stats.threads.tasks.map(t=>t.suspended),[0,1]);
    assert.equal(rt.view.getUint32(counter,true),0);
    assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
    assert.equal(rt.view.getUint32(rt.locals.teb(1)+0x34,true),123);
    return [(user+system)/1000,wall];
  };
}
const order=reverse?[1,0]:[0,1],runs=[],results={};
for (const i of order) runs[i]=await prepare(i?candidate:base);
const median=a=>a.sort((a,b)=>a-b)[a.length>>1];
for (const key of ['mixed','refs','other','tls','generic']) {
  const samples=[];
  for (let r=-2;r<groups;r++) {
    const sum=[[0,0],[0,0]];
    for (const i of [...order,...order.toReversed()]) {
      const [cpu,wall]=runs[i](key);
      sum[i][0]+=cpu/2;
      sum[i][1]+=wall/2;
    }
    if (r>=0) samples.push(sum);
  }
  results[key]=['cpu','wall'].map((clock,k)=>({
    clock,ns:[0,1].map(i=>median(samples.map(s=>s[i][k]))*1e6/calls),
    ratio:median(samples.map(s=>s[1][k]/s[0][k]))
  }));
}
console.log(JSON.stringify({reverse,step,calls,groups,results}));
