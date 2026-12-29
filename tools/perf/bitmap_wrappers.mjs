// node tools/perf/bitmap_wrappers.mjs <cold baseline dir> <candidate dir> [--bench]
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const [original,candidate,option,...extra]=process.argv.slice(2);
assert.ok(original && candidate && (!option || option==='--bench') && !extra.length);
const ref=await load(original),trial=await load(candidate);
assert.notEqual(ref.hash,trial.hash);
const summary={baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0,bench:[]};
const base=0x9000000,sp=base+1024,obj=base+2048,tls=base+3072;
const entries=[{pc:0x41d130,key:0x15},{pc:0x41d410,key:0x12}];
const lock=0x401010,callee=0x41cd10;
function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,guest=w.guest(),end=guest+w.capacity();
  assert.equal(w.capacity(),0x40000000);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),56);
  const hooks=new Uint32Array(mem,end,20);
  assert.deepEqual(hooks,new Uint32Array(20));
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const scratch=new Uint8Array(mem,guest+base,4096);
  const low=new Uint8Array(mem,guest+0xff00,512),high=new Uint8Array(mem,end-256,256);
  const g=new DataView(mem,guest,w.capacity()),put=(p,v)=>g.setUint32(p,v,true);
  function init({pc,stack=sp,ptr=obj,bits=0,target=pc,seed=0,watch,dirty=false,frame=false}) {
    hooks.fill(0);
    w.enter(pc);
    previous[0]=0x4ce791;
    stop[0]=2;
    scratch.fill(0xa5^seed);
    low.fill(0);
    high.fill(0);
    r.set([0xdeadbeef,ptr,0xaabbccdd,0x12345678,stack,0x76543210,tls,0x89abcdef]);
    for(let i=9;i<=15;i++) r[i]=(seed>>(i-9))&1;
    // Supply valid TLS for the set-bit path, stopping before EnterCriticalSection.
    r[55]=base;
    put(base+44,base+64);
    put(0xb54440,0);
    put(base+64,tls);
    const byte=(ptr+10)>>>0;
    if(byte>=base && byte<base+scratch.length) g.setUint8(byte,bits);
    if(stack<=w.capacity()-4) put(stack,target);
    hooks.set([watch??0xabababab,+(watch!==undefined),+dirty,+frame,
      base,scratch.length,0xffffffff,0]);
  }
  function run(budget) {
    let reason;
    const top=w.__stack_pointer?.value;
    try {reason=w.run(budget);}
    catch(error) {
      if(!(error instanceof WebAssembly.RuntimeError)) throw error;
      reason=error.message;
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    return {reason,last:w.last(),stop:w.stop_reason(),pc:w.pc(),cpu,hooks,scratch,low,high};
  }
  return {init,run,r,w,linearEnd:mem.byteLength-guest};
}
const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
b.w.bitmap_select?.(1);

function equal(actual,expected,label) {
  for(const key of Object.keys(expected))
    assert.deepEqual(actual[key],expected[key],label+' '+key);
}
function check(row,budgets,trap,expectedCounter) {
  const label=JSON.stringify({row,budgets});
  a.init(row);
  b.init(row);
  const count=b.w.bitmap_count;
  const before=count && expectedCounter!==undefined ? count(expectedCounter) : undefined;
  let result;
  for(const [i,budget] of budgets.entries()) {
    result=a.run(budget);
    equal(b.run(budget),result,label+' step '+i);
    if(trap && i===budgets.length-1) {
      assert.match(result.reason,trap,label);
      summary.traps++;
    } else {
      assert.equal(result.reason,0,label);
      assert.equal(result.stop,0,label);
    }
    summary.checks++;
  }
  if(before!==undefined) assert.equal(count(expectedCounter)-before,1,label);
  summary.cases++;
  return result;
}

for(const entry of entries) {
  const {pc,key}=entry,mask=1<<(key&7);
  for(let offset=0;offset<4;offset++) {
    const stack=sp+offset,ptr=obj+offset,seed=offset*43;
    for(const bits of [0,255^mask,mask,255]) {
      const row={pc,stack,ptr,bits,seed},hit=!!(bits&mask);
      for(let cut=0;cut<=7;cut++) {
        const end=check(row,[cut,7-cut],null,cut===7?+hit:undefined);
        assert.equal(end.pc,hit?lock:pc);
        assert.equal(end.last,hit?0x41cd7f:pc+15);
        if(!hit) {
          assert.equal(a.r[4],stack+4);
          assert.deepEqual([...a.r.slice(0,3)],[0,key&7,mask]);
        }
      }
      // Execute just the first block at the return address.
      if(!hit) for(let cut=0;cut<=8;cut++)
        assert.equal(check(row,[cut,8-cut]).pc,callee);
    }
    for(let delta=-17;delta<=3;delta++) {
      // The four pushes may change the bit before TEST reads it.
      const row={pc,stack,ptr:stack+delta-10,bits:0,seed};
      check(row,[7],null,delta>=-16 && delta<0?1:undefined);
      check(row,[1,2,1,3]);
    }
    for(let i=1;i<=16;i++)
      check({pc,stack,watch:stack-i,dirty:true},[7],/unreachable/);
    for(const flags of [{frame:true},{dirty:true},{watch:stack},{watch:base,dirty:true,frame:true}]) {
      const end=check({pc,stack,...flags},[7]);
      if(flags.dirty) assert.deepEqual([...end.hooks.slice(6,8)],[stack-16,stack]);
    }
  }
  for(const target of [0x30000,0x401001,a.w.dynamic_base(),0xffffffff])
    check({pc,target},[7]);
  for(const ptr of [0xffff-10,0x10000-10,a.w.capacity()-11,0xfffffff8])
    check({pc,ptr},[7]);
  for(const stack of [0x10000,0x1000f,0x10010,a.w.capacity()-4])
    check({pc,stack},[7]);
  for(const ptr of [Math.max(a.linearEnd,b.linearEnd)-10,0x50000000]) {
    check({pc,ptr},[7],/out of bounds/);
    check({pc,ptr},[3,4],/out of bounds/);
  }
  // Fault on the first push or only on reading the final return address.
  check({pc,stack:0x50000000},[7],/out of bounds/);
  if(a.linearEnd===b.linearEnd)
    check({pc,stack:a.linearEnd},[7],/out of bounds/);
}

function median(values) {
  values.sort((x,y)=>x-y);
  const i=values.length>>1;
  return (values[i-1]+values[i])/2;
}
function bench({pc,key}) {
  const iterations=32768,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,w:{run}}=f;
      f.init({pc});
      let status=0;
      const start=process.threadCpuUsage();
      for(let j=0;j<iterations;j++) {
        r[1]=obj;
        r[4]=sp;
        r[8]=pc;
        status|=run(7);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],pc);
      assert.equal(r[4],sp+4);
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {pc,key,budget:7,iterations,rounds,baselineNs:median(pairs.map(r=>r[0])),
    candidateNs:median(pairs.map(r=>r[1])),savedNs:median(pairs.map(([x,y])=>x-y)),
    fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(option) summary.bench=entries.map(bench);
console.log(JSON.stringify(summary));
