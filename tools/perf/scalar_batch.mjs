// Real translated RET and import stubs. No GPU, asset loads or external I/O.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {fileURLToPath,pathToFileURL} from 'node:url';
import {createRuntime as original} from '../../web/host/runtime.mjs';

const read=async path=>JSON.parse(await readFile(path,'utf8'));
export const sp=0x19000100,word=sp-64,lock=word-32,ret=0x401027;
export async function fixture(dir,build) {
  const {createRuntime}=await import(pathToFileURL(resolve(dir,'web/host/runtime.mjs')));
  const {layout}=await read('generated/post/initializers/initializers.json');
  const imports=await read('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
  const module=await WebAssembly.compile(await readFile(resolve(build,'oblivion.wasm')));
  const pc=name=>Number(imports.find(r=>r.name===name).stubVA);
  async function setup(fast,wrap=w=>w,options={}) {
    const w=(await WebAssembly.instantiate(module)).exports;
    const rt=(fast?createRuntime:original)(wrap(w),{layout,imports,clock:{now:()=>5},...options});
    const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
    const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
    const put=(p,v)=>rt.view.setUint32(p,v,true);
    function start(p=sp){regs[4]=p;regs[8]=ret;}
    function prepare(seq,stack=sp) {
      start(stack);
      let p=stack;
      const counts=new Map(),names=new Map(imports.map(i=>[i.name,Number(i.stubVA)]));
      for (const [name,...args] of seq) {
        counts.set(name,(counts.get(name)??0)+1);
        const address=names.get(name);
        assert.ok(address,name);
        put(p,address);put(p+4,ret);p+=8;
        for (const arg of args) {put(p,arg);p+=4;}
      }
      return {top:p,counts};
    }
    function call(name,...args) {
      prepare([[name,...args]]);
      assert.equal(rt.step().handled,true);
      return regs[0];
    }
    return {rt,w,cpu,regs,put,start,prepare,call,pc};
  }
  return setup;
}

// Per 480 scalar calls, round the eight observed steady symbol counts to
// balanced pairs and triples. Order is synthetic; the histogram records
// length, not the ordering or exact contents of any run.
function mix(profile) {
  const ops=[];
  for (let i=0;i<140;i++) ops.push([['InterlockedIncrement',word],['InterlockedDecrement',word]]);
  for (let i=0;i<62;i++) ops.push([['EnterCriticalSection',lock],['LeaveCriticalSection',lock]]);
  for (let i=0;i<8;i++) ops.push([['GetLastError'],['TlsGetValue',0],['SetLastError',123]]);
  for (let i=0;i<52;i++) ops.push([['GetCurrentThreadId']]);
  let seed=31;
  for (let i=ops.length-1;i>0;i--) {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    const j=seed%(i+1);
    [ops[i],ops[j]]=[ops[j],ops[i]];
  }
  const {bins,runs,supported}=profile.results.critical;
  const miss=['InterlockedExchange',word-4,42];
  const steady=[],scalar=ops.flat();
  let next=0,n=0;
  const gap=(profile.entries-supported)/runs;
  for (const [k,amount] of Object.entries(bins)) for(let i=0;i<Math.round(amount/42);i++) {
    for (let j=0;j<Number(k);j++) steady.push(scalar[next++%scalar.length]);
    for (let j=Math.round(n*gap);j<Math.round((n+1)*gap);j++) steady.push(miss);
    n++;
  }
  while (next%scalar.length) steady.push(scalar[next++%scalar.length]);
  return {steady,scalar:Array(100).fill(scalar).flat(),miss:Array(48000).fill(miss)};
}

// Observe a complete 2,048-turn window before deciding whether to probe
// the batch route again. This is a benchmark policy, not a player loop.
function windows(rt,limit,progress,enabled) {
  let skip=0;
  for (let j=0;j<limit;) {
    const end=Math.min(limit,j?j+2048:1);
    if (enabled && !skip) {
      let bursts=0;
      while (j<end) {
        const stop=rt.pollBatch(end-j,65536,progress);
        if (stop.reason || !stop.handled) throw Error(stop.reason);
        j+=progress.count;
        bursts++;
      }
      if (bursts>1024) skip=7;
    } else {
      for (;j<end;j++) {
        const stop=rt.poll(65536);
        if (stop.reason || !stop.handled) throw Error(stop.reason);
      }
      if (skip) skip--;
    }
  }
}

async function bench(dir,build,reverse,adaptive) {
  const setup=await fixture(dir,build);
  const profile=await read('reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json');
  const contexts=[],order=reverse?[1,0]:[0,1],results={};
  for (const i of order) {
    const ctx=contexts[i]=await setup(i);
    ctx.call('InitializeCriticalSection',lock);
    ctx.call('TlsAlloc');
    ctx.call('TlsSetValue',0,99);
    ctx.call('SetLastError',123);
    ctx.call('CreateThread',0,0,0x475d30,0,4,0);
  }
  for (const [family,seq] of Object.entries(mix(profile.steady))) {
    const measure=contexts.map(({rt,regs,prepare,start},i)=>{
      const {top,counts}=prepare(seq);
      const progress={count:1};
      const run=adaptive?()=>windows(rt,seq.length,progress,i):i?()=>{
        for(let j=0;j<seq.length;) {
          // The play loop first checks for work after turn 0, then 2048.
          const limit=Math.min(seq.length-j,2048-(j+2047)%2048);
          const stop=rt.pollBatch(limit,65536,progress);
          if (stop.reason || !stop.handled) throw Error(stop.reason);
          j+=progress.count;
        }
      }:()=>{
        for(let j=0;j<seq.length;j++) {
          const stop=rt.poll(65536);
          if (stop.reason || !stop.handled) throw Error(stop.reason);
        }
      };
      return ()=>{
        start();
        const before=rt.stats().calls;
        const now=process.threadCpuUsage(),t=performance.now();
        run();
        const elapsed=performance.now()-t;
        const {user,system}=process.threadCpuUsage(now);
        assert.equal(regs[4],top);
        assert.equal(regs[8],ret);
        assert.equal(rt.view.getUint32(word,true),0);
        assert.equal(rt.view.getUint32(lock+4,true),0xffffffff);
        assert.equal(rt.view.getUint32(rt.locals.teb(1)+0x34,true),123);
        const {threads,calls}=rt.stats();
        assert.equal(threads.switches,0);
        for (const [name,n] of counts) {
          const key='kernel32.dll!'+name;
          assert.equal(calls[key]-(before[key]??0),n);
        }
        return [(user+system)/1000,elapsed];
      };
    });
    const samples=[];
    for(let r=-8;r<11;r++) {
      const times=[];
      for (const i of r%2?order:order.toReversed()) times[i]=measure[i]();
      if (r>=0) samples.push(times);
    }
    const median=a=>a.sort((x,y)=>x-y)[5];
    results[family]={calls:seq.length,cpu:[0,1].map(i=>median(samples.map(t=>t[i][0]))),
      ratios:[0,1].map(i=>median(samples.map(t=>t[1][i]/t[0][i])))};
  }
  console.log(JSON.stringify({reverse,adaptive,results}));
}
if (process.argv[1]===fileURLToPath(import.meta.url))
  await bench(process.argv[2],process.argv[3],process.argv.includes('--reverse'),process.argv.includes('--adaptive'));
