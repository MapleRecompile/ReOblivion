// node tools/perf/return_chain.mjs baseline_dir candidate_dir [--bench]
// Compare real run() entries, with or without the optional list_* controls.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2),measure=args.includes('--bench');
if(measure) args.splice(args.indexOf('--bench'),1);
assert.ok(args.length===2 && args.every(s=>!s.startsWith('--')),'expected baseline candidate [--bench]');
const ref=await load(args[0]),trial=await load(args[1]);
assert.equal(ref.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
assert.notEqual(trial.hash,ref.hash);
const call=0x6d6f8a,head=0x6d6fa1,middle=0x6d70cd,tail=0x6d724d,exit=0x6c46c3;
const method=0x6dff70,ret=0x6dffc3,table=0xae7180+0x18*2;
const distance=new Map([[call,3],[method,2],[ret,1],[head,0]]);
const prior=0x6d6f80,limit=0x40000000,stack=0x9000100,device=stack+256,vt=stack+384;
const results={baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0};

function fixture(w) {
  const mem=w.memory.buffer,base=w.guest(),end=base+limit;
  assert.equal(w.run_prefix,undefined);
  assert.equal(w.capacity(),limit);
  assert.equal(end,1080994624);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections();
  w.bind_imports();
  const r=new Uint32Array(mem,w.regs(),16),cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes());
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const g=new DataView(mem,base,limit),put=(p,n)=>g.setUint32(p,n,true);
  const span=(p,n)=>new Uint8Array(mem,base+p,n);
  const memory=[span(stack-64,1024),span(0,64),span(0xffe0,128),span(limit-96,96),span(0xae70f8,4),span(table,2)];
  // Private globals of the late scan build. Recheck the layout before using them.
  const hooks=new Uint32Array(mem,end,21),arena=new Uint32Array(mem,base-16,1);
  assert.equal(arena[0],base);
  assert.deepEqual(hooks,new Uint32Array(21));
  function init({sp=stack,pc=head,seed=0,wrong=-1,target,shift=0,watch=0,dirty=0,frame=0,
                 fault=0,alias=false,trap=false}) {
    hooks.fill(0);
    w.enter(pc);
    for(const bytes of memory) bytes.fill(0xa5);
    previous[0]=prior;
    stop[0]=2;
    const p=sp+shift;
    r.set([seed,alias?sp:0x11223344,sp+4,0x100,sp,sp+24,sp+28,sp+32]);
    for(let i=9;i<16;i++) r[i]=(seed>>>(i-9))&1;
    // The upper-bound miss at limit-32 uses the inactive watch base as
    // its third return address. Do not seed private bytes as guest memory.
    hooks.set([watch||exit,+!!watch,dirty,frame,stack-64,256,0xffffffff,0]);
    hooks[20]=fault;
    if(trap) return;
    const words=[alias?sp+8:0x55667788,middle,alias?sp+28:0x99aabbcc,
      seed,~seed,sp,tail,alias?sp+32:seed,exit];
    if(wrong>=0) words[[1,6,8][wrong]]=target;
    for(let i=0;i<words.length;i++) if(p+4*i<limit) put(p+4*i,words[i]);
    if(pc===call) {
      // The real virtual method takes its short exit at AX >= 8. RET 16
      // consumes the CALL and its four pushes before reaching the chain.
      r[6]=alias?sp-20:device+8;
      put(0xae70f8,device);
      put(device,vt);
      put(vt+0xc8,method);
      put(r[6],17);
      g.setUint16(table,8,true);
    }
  }
  function step(budget,shift=0) {
    const top=w.__stack_pointer?.value;
    let reason;
    arena[0]=base+shift;
    try {reason=w.run(budget);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
      if(top!==undefined) w.__stack_pointer.value=top;
    } finally {arena[0]=base;}
    return {reason,pc:w.pc()>>>0,last:w.last(),stop:w.stop_reason(),flags:w.flags(),cpu,hooks,memory};
  }
  return {w,r,init,step,linearEnd:mem.byteLength-base};
}

const a=fixture(ref.w),b=fixture(trial.w),control=trial.w;
assert.equal(a.linearEnd,b.linearEnd);
assert.notEqual(a.r.buffer,b.r.buffer);
const counted=typeof control.list_count==='function';
assert.equal(typeof control.list_select==='function',counted);
const counts=()=>[0,1,2].map(i=>Number(control.list_count(i)));
let enabled=true,hits=0,misses=0;
if(counted) assert.deepEqual(counts(),[0,0,0]);

function check(row,budgets,expected=0) {
  a.init(row);
  b.init(row);
  results.cases++;
  const {sp=stack,shift=0,watch,frame,dirty,fault,wrong=-1}=row;
  let result;
  for(const [i,n] of budgets.entries()) {
    const label=JSON.stringify({row,budgets,i});
    const left=n-(distance.get(a.r[8])??Infinity);
    if(enabled && !watch && !frame && !dirty && !fault && !shift && left>0) {
      if(left>=3 && sp>=65536 && sp<=limit-36 && wrong<0) hits++;
      else misses++;
    }
    result=a.step(n,shift);
    const actual=b.step(n,shift);
    for(const key of Object.keys(result)) assert.deepEqual(actual[key],result[key],label+' '+key);
    if(counted) assert.deepEqual(counts(),[hits,misses,hits*3],label+' counters');
    const status=i===budgets.length-1?expected:0;
    if(status instanceof RegExp) {
      assert.match(result.reason,status,label);
      results.traps++;
    } else {
      assert.equal(result.reason,status,label);
      assert.equal(result.stop,fault?2:status,label);
    }
    results.checks++;
  }
  return result;
}

function complete(row,cuts) {
  const {sp=stack,seed=0,alias=false}=row;
  check(row,cuts);
  const sum=sp+24;
  const parity=(sum&255).toString(2).split('1').length&1;
  const af=+(((sp+12)&15)+12>=16);
  const eax=row.pc===call?vt&0xffff0000:seed;
  assert.deepEqual([a.w.last(),a.r[8],a.r[4],a.r[6],a.r[0]],
    [tail,exit,sum+12,alias?sp+32:seed,((eax&0xffffff00)|1)>>>0]);
  assert.deepEqual([...a.r.slice(9)],[0,0,0,0,parity,af,(seed>>>6)&1]);
}

// First run must use the chain by default. Cover every low byte of the
// ADD operand so both parity and auxiliary carry change independently.
for(let i=0;i<256;i++) {
  const row={sp:stack+i,seed:Math.imul(i,0x01010101)>>>0,alias:!!(i&4)};
  complete(row,[3]);
  for(const cut of [0,1,2,3]) complete(row,[cut,3-cut]);
  const {pc,last}=check(row,[4]);
  assert.equal(last,exit);
  assert.equal(pc,a.r[6]<a.r[3]?0x6c46b4:0x6c46cb);
}
for(const sp of [0,0xfffc,0xffff,65536,65537,limit-37,limit-36,limit-32])
  complete({sp,seed:0x81828384},[3]);
for(const offset of [0,1,2,3]) {
  const sp=stack+offset;
  for(const observer of [{watch:sp},{dirty:1},{frame:1},{shift:4}])
    complete({sp,...observer},[3]);
  check({sp,fault:9},[3],9);
  for(const alias of [false,true]) {
    const row={sp,pc:call,alias};
    for(const cut of [0,1,2,3,4,5,6]) complete(row,[cut,6-cut]);
    complete({...row,dirty:1},[6]);
    for(const watch of [sp-24,sp-20,sp-12,sp-1]) check({...row,watch},[6],/unreachable/);
  }
  // A wrong target at any depth may legitimately return, yield to the host,
  // or stop on an invalid or unmapped PC. Never execute unknown guest code.
  for(const wrong of [0,1,2]) for(const [target,status] of [
    [0x20000,1],[0xc00010,2],[0xce0010,2],[0x400fff,3],[0xffffffff,4]]) {
    const row={sp,wrong,target};
    const cut=check(row,[wrong+1]);
    assert.equal(cut.pc,target);
    assert.equal(cut.last,[head,middle,tail][wrong]);
    assert.equal(check(row,[4],status).pc,target);
  }
}
// Exercise both reads in each RET block. Use the physical linear-memory
// end for traps; the logical guest boundary alone does not trap in Wasm.
for(const [pc,retOffset] of [[head,4],[middle,16],[tail,4]]) {
  for(const left of [0,1,3,4,retOffset,retOffset+3]) {
    const sp=a.linearEnd-left;
    check({pc,sp,trap:true},[0,3],/out of bounds/i);
  }
}
if(counted) {
  enabled=false;
  control.list_select(0);
  complete({},[3]);
  complete({},[1,2]);
  check({wrong:2,target:0x20000},[4],1);
  enabled=true;
  control.list_select(1);
  complete({},[3]);
  results.active={hits,misses,blocks:hits*3};
}

function bench(row) {
  const repeats=65536,rounds=16,ns=[[],[]],delta=[];
  const median=xs=>{
    const sorted=xs.toSorted((x,y)=>x-y);
    return (sorted[rounds/2-1]+sorted[rounds/2])/2;
  };
  for(let round=-6;round<rounds;round++) {
    for(const i of [round&1,1-(round&1)]) {
      const f=i?b:a,{r,w:{run}}=f;
      f.init(row);
      let status=0;
      const start=process.threadCpuUsage();
      for(let j=0;j<repeats;j++) {
        r[8]=head;
        r[4]=row.sp;
        status|=run(3);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.deepEqual([status,r[8],r[4],f.w.last()],[0,row.target??exit,row.sp+36,tail]);
      if(round>=0) ns[i].push((user+system)*1000/repeats);
    }
    assert.deepEqual(b.step(0),a.step(0));
    if(round>=0) delta.push(ns[0].at(-1)-ns[1].at(-1));
  }
  return {row,repeats,rounds,oldNs:median(ns[0]),newNs:median(ns[1]),
    savedNs:median(delta),faster:delta.filter(x=>x>0).length};
}
if(measure) results.bench=[bench({sp:stack}),bench({sp:stack+1}),bench({sp:stack,wrong:2,target:0x20000})];
console.log(JSON.stringify(results));
