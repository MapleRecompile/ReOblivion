// Compare real guest states after every split of hot multi-block paths
// observed in walk-steady.json. The simulated inputs are all local.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';
const base=0x09000000,sp=base+3840,table=base+768,array=base+1536,child=base+2048;
const traversal=0x700b80,dispatch=0x4d8220,empty=0x41d137;
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const memory=new Uint8Array(w.memory.buffer,w.guest()+base,4096);
  const put=(p,v)=>view.setUint32(p,v,true);
  w.initialize_sections();
  w.bind_imports();
  function reset(pc) {
    r[8]=pc;
    r[0]=0;
    r[1]=base;
    r[4]=sp;
    r[6]=base;
    r[7]=0;
  }
  function init({pc,mode,n}) {
    w.enter(pc);
    memory.fill(0);
    reset(pc);
    put(sp,0x20000);
    if (pc===dispatch) {
      put(base,table);
      put(base+8,mode==='early'?32:0);
      put(base+28,child);
      put(table+0x154,w.dynamic_base());
    }
    if (pc===traversal) {
      const zero=view.getUint32(0xa60f94,true);
      put(base+0x204,array);
      view.setUint16(base+0x20a,n,true);
      put(base+0x114,zero);
      if (mode!=='null') for (let i=0;i<n;i++) put(array+4*i,child);
      put(child+0x108,0x40000000);
      put(child+0x114,mode==='copy'?0x3f800000:zero);
    }
  }
  function run(budget) {
    return [w.run(budget),w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,memory];
  }
  function measure({pc,blocks,exit},reps) {
    const start=performance.now();
    for (let i=0;i<reps;i++) {
      reset(pc);
      if (w.run(blocks)!==0 || r[8]!==exit) throw Error('unexpected timed exit');
    }
    return performance.now()-start;
  }
  return {init,run,measure,stub:w.dynamic_base()};
}
const [first,second]=process.argv.slice(2);
assert.ok(first && second,'supply baseline and expanded builds');
const a=await load(first),b=await load(second);
assert.equal(a.stub,b.stub);
let checks=0;
const paths=[{pc:dispatch,mode:'virtual',blocks:5,exit:a.stub,stop:2},
  {pc:dispatch,mode:'early',blocks:2,exit:0x20000,stop:1},
  {pc:empty,mode:'return',blocks:2,exit:0x20000,stop:1},
  {pc:traversal,mode:'copy',n:1,blocks:5,exit:0x700bf3}];
for (const n of [1,7,32]) for (const mode of ['null','equal'])
  paths.push({pc:traversal,mode,n,blocks:(mode==='null'?2:3)*n,exit:0x700bf3});
for (const path of paths) {
  for (let split=0;split<=path.blocks;split++) {
    a.init(path);
    b.init(path);
    for (const n of [split,path.blocks-split]) {
      const actual=b.run(n);
      assert.deepEqual(actual,a.run(n));
      assert.equal(actual[0],0);
      checks++;
    }
    assert.equal(b.run(0)[1],path.exit,path.mode);
    if (path.stop) {
      const actual=b.run(1);
      assert.deepEqual(actual,a.run(1));
      assert.equal(actual[0],path.stop);
      checks++;
    }
  }
}
const results=[];
for (const path of paths.filter(x=>x.mode==='virtual'||x.mode==='return'||x.n===32)) {
  const ms=[[],[]],reps=path.n?2000:40000;
  a.init(path);
  b.init(path);
  for (let i=-3;i<17;i++) for (const k of i%2?[1,0]:[0,1]) {
    const value=(k?b:a).measure(path,reps);
    if (i>=0) ms[k].push(value);
  }
  results.push({pc:'0x'+path.pc.toString(16),mode:path.mode,blocks:path.blocks,reps,
    medianMs:ms.map(x=>x.sort((m,n)=>m-n)[8])});
}
console.log(JSON.stringify({checks,results}));
