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
const locks=process.argv.includes('--locks');
const walk=process.argv.includes('--walk-mix')?
  JSON.parse(await readFile('reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json')):null;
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
  const addresses=[];
  if (locks) {
    // Stress repeated addresses, rotation, and nested releases separately.
    function pair(p) {
      addresses.push(p);
      const init=frame('InitializeCriticalSection',1,p);
      invoke(init);
      expected[init.symbol]++;
      return [frame('EnterCriticalSection',1,p),frame('LeaveCriticalSection',0,p)];
    }
    const nested=rows=>[...rows.map(row=>row[0]),...rows.toReversed().map(row=>row[1])];
    const pairs=Array.from({length:160},(_,i)=>pair(i?0x19200000+i*24:0xad5b00));
    cases.repeat=pairs[0];
    cases.rotate=pairs.flat();
    cases.nested=nested(pairs);
    // Approximate the peak import mix. 128/216 lock pairs target the
    // observed lookup lock. Other addresses and call order are synthetic.
    const peak=[];
    for (let i=0;i<216;i++) {
      const j=(i*67)%216;
      const pair=pairs[j<128?0:j-127];
      peak.push(pair[0]);
      if (i%11===0) peak.push(other[1]);
      peak.push(pair[1]);
      if (i%16===0) peak.push(...refs);
    }
    cases.peak=peak;
    // Addresses one page apart share the same low twelve bits.
    cases.pages=nested(Array.from({length:160},(_,i)=>pair(0x19300000+i*4096)));
    // Exercise a deliberately adversarial layout for the 509-slot cache.
    cases.collision=nested(Array.from({length:160},(_,i)=>pair(0x19400000+i*509*4)));
  }
  const words=new Map();
  if (walk) for (const name of ['steady','first']) {
    // Round counts to balanced pairs/triples and shuffle groups, not guest
    // instructions. Keep each counter live on a different guest memory page.
    const {counts}=walk[name];
    const units=Object.values(counts).reduce((a,b)=>a+b,0)/480;
    const size=(...names)=>Math.round(names.reduce((a,n)=>a+counts['kernel32.dll!'+n],0)/names.length/units);
    const batches=[];
    for (let i=0;i<size('InterlockedIncrement','InterlockedDecrement');i++) {
      const p=counter+(i+1)*4096,initial=[0,1,2,8,0xffffffff,0x7fffffff,0x80000000][i%7];
      words.set(p,initial);
      rt.view.setUint32(p,initial,true);
      batches.push([frame('InterlockedIncrement',(initial+1)>>>0,p),frame('InterlockedDecrement',initial,p)]);
    }
    for (let i=0;i<size('EnterCriticalSection','LeaveCriticalSection');i++) batches.push([other[0],other[2]]);
    for (let i=0;i<size('GetLastError','TlsGetValue','SetLastError');i++) batches.push(tls);
    const remaining=480-batches.flat().length;
    assert.ok(Math.abs(remaining-size('GetCurrentThreadId'))<=4);
    for (let i=0;i<remaining;i++) batches.push([other[1]]);
    let seed=31;
    for (let i=batches.length-1;i>0;i--) {
      seed=(Math.imul(seed,1664525)+1013904223)>>>0;
      const j=seed%(i+1);
      [batches[i],batches[j]]=[batches[j],batches[i]];
    }
    cases[name]=batches.flat();
  }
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
    if (walk) for (const [p,value] of words) assert.equal(rt.view.getUint32(p,true),value);
    assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
    assert.equal(rt.view.getUint32(rt.locals.teb(1)+0x34,true),123);
    if (locks) for (const p of addresses) {
      assert.equal(rt.view.getUint32(p+4,true),0xffffffff);
      assert.equal(rt.view.getUint32(p+8,true),0);
      assert.equal(rt.view.getUint32(p+12,true),0);
    }
    return [(user+system)/1000,wall];
  };
}
const order=reverse?[1,0]:[0,1],runs=[],results={};
for (const i of order) runs[i]=await prepare(i?candidate:base);
const median=a=>a.sort((a,b)=>a-b)[a.length>>1];
const families=['mixed','refs','other','tls','generic'];
if (walk) families.push('steady','first');
if (locks) families.push('repeat','rotate','nested','peak','pages','collision');
for (const key of families) {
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
