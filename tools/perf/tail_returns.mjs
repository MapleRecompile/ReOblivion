// python -m tools.perf.tail_returns | node tools/perf/tail_returns.mjs
// Seed a synthetic return stack with each target. Check the budget cut
// before taking the edge and then compare a real two-block run.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';

const edges=JSON.parse(readFileSync(0,'utf8'));
assert.equal(edges.length,425);
const ref=await load('build/fps-cold-spike/candidate');
const trial=await load('build/fps-dynamic-tail/candidate');
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
assert.equal(trial.hash,'c7eb3911dce586c9c28cfaa7bff869eb4105a9653928766445a125ca345f7275');
const base=0x9000000;
function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer;
  const regs=new Uint32Array(mem,w.regs(),16);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes());
  const scratch=new Uint32Array(mem,w.guest()+base-4096,4096);
  const hooks=new Uint32Array(mem,w.guest()+w.capacity(),20);
  const prefix=new Uint8Array(mem,w.guest()-64,4160);
  const pristine=prefix.slice();
  return (pc,target,budget,watch)=>{
    prefix.set(pristine);
    hooks.fill(0);
    w.enter(pc);
    scratch.fill(base);
    scratch.fill(target,2048,2112);
    regs.fill(0);
    regs.fill(base,0,8);
    regs[4]=base+4096;
    regs[8]=pc;
    if(watch) hooks[1]=4;
    const sp=w.__stack_pointer?.value;
    let reason;
    try { reason=w.run(budget); }
    catch(err) {
      if(!(err instanceof WebAssembly.RuntimeError)) throw err;
      reason=err.message;
      if(sp!==undefined) w.__stack_pointer.value=sp;
    }
    return {cpu,scratch,hooks,prefix,reason,pc:w.pc(),prev:w.last(),stop:w.stop_reason()};
  };
}
const a=fixture(ref.w),b=fixture(trial.w);
const {dynamic_tail_select:select,dynamic_tail_count:count}=trial.w;
let checks=0,hits=0,misses=0,traps=0;
function compare(pc,to,n,on=1,watch=false) {
  select(on);
  const h=count(0),m=count(1);
  const expected=a(pc,to,n,watch);
  const actual=b(pc,to,n,watch);
  for(const key of Object.keys(expected))
    assert.deepEqual(actual[key],expected[key],pc.toString(16)+' -> '+to.toString(16)+' '+key+' budget '+n);
  const hit=count(0)-h,miss=count(1)-m;
  if(!on||watch||n===1) assert.equal(hit+miss,0);
  if(typeof expected.reason==='string') traps++;
  hits+=hit; misses+=miss; checks++;
  return {hit,miss,...expected};
}
let reached=0;
for(const [pc,to] of edges) {
  const first=compare(pc,to,1);
  if(first.reason!==0 || first.pc!==to) continue;
  reached++;
  const step=compare(pc,to,2);
  assert.equal(step.hit,1,pc.toString(16)+' -> '+to.toString(16));
  assert.equal(step.prev,to);
  compare(pc,to,2,0);
  compare(pc,to,2,1,true);
}
assert.equal(reached,edges.length);
console.log(JSON.stringify({baseline:ref.hash,candidate:trial.hash,edges:edges.length,
  reached,checks,hits,misses,traps}));
