// The prewritten stack alternates a real x86 RET and a static import.
// An unsupported query returns through the ordinary JS provider.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {fileURLToPath,pathToFileURL} from 'node:url';
import {createRuntime as control} from '../../web/host/runtime.mjs';

export const sp=0x19000100,word=sp-64,ret=0x401027;
export async function fixture(directory) {
  const {createRuntime}=await import(pathToFileURL(resolve(directory,'host/web/host/runtime.mjs')));
  const {layout}=JSON.parse(await readFile(resolve(directory,'source/initializers/initializers.json')));
  const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
  const module=await WebAssembly.compile(await readFile(resolve(directory,'build/oblivion.wasm')));
  const pc=name=>Number(imports.find(r=>r.name===name).stubVA);
  const inc=pc('InterlockedIncrement'),dec=pc('InterlockedDecrement'),id=pc('GetCurrentThreadId');
  async function setup(fastInterlocked,wrap=w=>w,options={}) {
    const w=(await WebAssembly.instantiate(module)).exports;
    const rt=(fastInterlocked?createRuntime:control)(wrap(w),{
      layout,imports,fastInterlocked,clock:{now:()=>5},...options
    });
    const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
    const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
    const put=(p,v)=>rt.view.setUint32(p,v,true);
    function start(stack=sp) { regs[4]=stack;regs[8]=ret; }
    function prepare(seq,stack=sp) {
      start(stack);
      let p=stack;
      for (const op of seq) {
        put(p,op);put(p+4,ret);
        p+=8;
        if (op!==id) {put(p,word);p+=4;}
      }
      return p;
    }
    function create(flags=4) {
      [ret,0,0,0x475d30,0,flags,0].forEach((v,i)=>put(sp+4*i,v));
      regs[4]=sp;
      regs[8]=pc('CreateThread');
      assert.equal(rt.step().handled,true);
    }
    return {rt,w,cpu,regs,put,start,prepare,create};
  }
  return {setup,pc,inc,dec,id};
}

async function bench(directory,reverse) {
  const {setup,inc,dec,id}=await fixture(directory);
  const profile=JSON.parse(await readFile('reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json')).steady;
  const {bins,supported}=profile.results.refs;
  const seq=[];
  let n=0;
  const gap=(profile.entries-supported)/profile.results.refs.runs;
  for (const [len,count] of Object.entries(bins)) for (let j=0;j<Math.round(count/20);j++) {
    for (let k=0;k<Number(len);k++) seq.push(n++%2?dec:inc);
    for (let i=0;i<Math.round((j+1)*gap)-Math.round(j*gap);i++) seq.push(id);
  }
  const cases={clustered:seq,refs:seq.map((_,i)=>i%2?dec:inc),other:seq.map(()=>id)};
  const order=reverse?[1,0]:[0,1],runs=[];
  for (const k of order) {
    const {rt,regs,start,create,prepare,put}=await setup(!!k);
    create();
    runs[k]=sequence=>{
      const top=prepare(sequence);
      const limit=sequence.length;
      const up=sequence.filter(x=>x===inc).length,down=sequence.filter(x=>x===dec).length;
      return ()=>{
        put(word,0);start();
        const before=rt.stats().calls;
        const time=process.threadCpuUsage();
        const a=performance.now();
        const result=rt.run({limit,blockBudget:65536});
        const elapsed=performance.now()-a;
        const cpu=process.threadCpuUsage(time);
        assert.equal(result.reason,'call-budget');
        assert.equal(regs[4],top);
        assert.equal(regs[8],ret);
        assert.equal(rt.view.getUint32(word,true),(up-down)>>>0);
        const {threads,calls}=rt.stats();
        assert.equal(threads.switches,0);
        for (const [name,n] of [['Increment',up],['Decrement',down],['Id',limit-up-down]]) {
          const key='kernel32.dll!'+(name==='Id'?'GetCurrentThreadId':'Interlocked'+name);
          assert.equal((calls[key]??0)-(before[key]??0),n);
        }
        return {cpu:(cpu.user+cpu.system)/1000,ms:elapsed};
      };
    };
  }
  const results={};
  for (const [name,sequence] of Object.entries(cases)) {
    const measure=runs.map(f=>f(sequence));
    const times=[[],[]];
    for (let r=-4;r<13;r++) for (const k of r%2?order:order.toReversed()) {
      const t=measure[k]();
      if (r>=0) times[k].push(t);
    }
    const median=key=>times.map(row=>+row.map(t=>t[key]).sort((a,b)=>a-b)[6].toFixed(5));
    results[name]={cpu:median('cpu'),ms:median('ms')};
  }
  console.log(JSON.stringify({reverse,count:seq.length,refs:n,results}));
}
if (process.argv[1]===fileURLToPath(import.meta.url)) await bench(process.argv[2],process.argv.includes('--reverse'));
