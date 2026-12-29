// node tools/perf/type_scan.mjs [--bench | --release] [baseline-dir [control-dir]]
// Both paths enter at the original loop head. Stop before the next scan or unwind.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const release=process.argv.slice(2).includes('--release');
const args=process.argv.slice(2).filter(x=>x!=='--release'),bench=args.includes('--bench');
const dirs=args.filter(s=>s!=='--bench');
assert.ok(dirs.length<=2 && dirs.every(s=>!s.startsWith('--')));
const [baseline='build/fps-cold-spike/candidate',candidate='build/fps-type-scan/candidate']=dirs;
const ref=await load(baseline),trial=await load(candidate);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
assert.notEqual(ref.hash,trial.hash);
const {type_scan_select:select,type_scan_count:count}=trial.w;
if(release) {
  assert.ok(!bench && count===undefined && select===undefined,'expected uninstrumented engine');
} else {
  assert.equal(typeof select,'function','build the candidate with --control');
  assert.equal(typeof count,'function');
}
const summary={...(release?{release:true}:{}),baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0,loops:[]};
const loops=[
  {head:0x96162c,ret:0x961644,match:0x96164a,tail:0x9616a1,exit:0x9616b6,index:6},
  {head:0x9616c6,ret:0x9616de,match:0x9616e4,tail:0x9616ea,exit:0x9616fb,index:7},
];
const base=0x9000000,obj=base+128,table=base+256,list=base+512,records=base+1024;
const left=base+3072,right=base+4096,stack=base+6144,bp=stack+24;
const capacity=0x40000000,bad=0x50000000;

function fixture(w) {
  const mem=w.memory.buffer,guest=w.guest(),end=guest+capacity;
  assert.equal(w.capacity(),capacity);
  assert.equal(end,1080994624);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const hooks=new Uint32Array(mem,end,20);
  assert.deepEqual(hooks,new Uint32Array(20));
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const g=new DataView(mem,guest,capacity),bytes=new Uint8Array(mem,guest,capacity);
  const scratch=bytes.subarray(base,base+8192);
  const low=bytes.subarray(0xfc00,0x10400),high=bytes.subarray(capacity-2048);
  const put=(p,x)=>g.setUint32(p,x,true);
  function init({loop,a=left,b=right,n=0,x=65,y=66,nul,rows=1,sameAt=-1,limit=rows,
                 esp=stack,seed=0,df=0,watch,dirty=false,frame=false,tailFault=false}) {
    hooks.fill(0);
    w.enter(loop.head);
    previous[0]=0x961610;
    stop[0]=2;
    scratch.fill(0xa5^seed);
    low.fill(0x5a);
    high.fill(0x9c);
    r.set([0xdeadbeef,0x12345678,0xabcdef01,obj,esp,bp,list,list]);
    for(let i=9;i<15;i++) r[i]=(seed>>(i-9))&1;
    r[15]=df;
    for(const [p,last] of [[a,x],[b,y]]) {
      if(!p || p>=capacity) continue;
      bytes.fill(97,p,p+n);
      bytes[p+n]=last;
      bytes[p+n+1]=0;
      if(nul!==undefined) bytes[p+nul]=0;
    }
    put(obj+16,tailFault?bad:table);
    put(table+8,limit);
    put(table+12,list);
    put(bp-4,0);
    put(bp+20,b-8);
    for(let i=0;i<rows;i++) {
      const record=records+i*32;
      put(list+i*4,record);
      put(record,(i===sameAt?b:a)-8);
      put(record+4,0);
      put(record+20,0);
    }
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
  return {w,r,g,init,run};
}
const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
function equal(actual,expected,label) {
  for(const key of Object.keys(expected)) assert.deepEqual(actual[key],expected[key],label+' '+key);
}
function check(config,budgets,{hits,misses,trap}={}) {
  const label=JSON.stringify({config,budgets});
  a.init(config);
  b.init(config);
  const h=count?.(0),m=count?.(1);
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
  if(!release && hits!==undefined) assert.equal(count(0)-h,hits,label+' hits');
  if(!release && misses!==undefined) assert.equal(count(1)-m,misses,label+' misses');
  summary.cases++;
  return result;
}

// Measure the original block count for non-aligned and equal inputs. Avoid
// depending on how many return blocks the CRT uses for a particular NUL.
function steps(config,target) {
  a.init(config);
  for(let i=1;i<=512;i++) {
    const result=a.run(1);
    assert.equal(result.reason,0);
    if(result.pc===target) return i;
  }
  assert.fail(JSON.stringify({config,target}));
}
for(const loop of loops) {
  const h=count?.(0),m=count?.(1);
  select?.(0);
  check({loop},[7],{hits:0,misses:0});
  select?.(1);
  for(const n of [0,1,2,3,4,5,6,7,8,15,16,31,64]) {
    // Head, CALL, strcmp entry, first differing compare, result, POPs, tail.
    const budget=7+2*n;
    for(const [x,y] of [[0,1],[255,0],[127,128],[254,1]]) {
      const row={loop,n,x,y,b:right+(x&3),seed:y&63};
      for(let cut=0;cut<=budget;cut++) {
        const result=check(row,[cut,budget-cut]);
        assert.equal(result.pc,loop.exit);
        assert.equal(result.last,loop.tail);
      }
      check(row,[budget-1,1],{hits:0,misses:1});
      check(row,[budget],{hits:1,misses:0});
      assert.equal(a.r[2],left+(n&~3));
      assert.equal(a.r[4],stack);
      assert.equal(a.g.getUint32(stack-12,true),loop.ret);
    }
  }
  for(const n of [0,1,2,3,4,7,16]) {
    for(const row of [{loop,n,x:0,y:0},{loop,n:n+1,nul:n}]) {
      const budget=steps(row,loop.match);
      for(let cut=0;cut<=budget;cut++) check(row,[cut,budget-cut],{hits:0});
      check(row,[budget],{hits:0,misses:1});
    }
    for(const offset of [1,2,3]) {
      const row={loop,a:left+offset,n};
      check(row,[steps(row,loop.exit)],{hits:0,misses:1});
    }
  }
  // Repeated comparisons, pointer identity before strcmp, and a zero limit.
  for(const rows of [1,2,9,32]) {
    const row={loop,rows,n:5},budget=17*rows;
    check(row,[budget],{hits:rows,misses:0});
    assert.equal(a.r[loop.index],list+4*rows);
    assert.equal(a.g.getUint32(bp-4,true),rows);
    for(let i=0;i<rows;i++) check(row,[17*i+3,budget-17*i-3]);
    assert.equal(check({...row,sameAt:rows-1},[budget-16],{hits:rows-1}).pc,loop.match);
  }
  assert.equal(check({loop,limit:0},[7],{hits:1}).pc,loop.exit);
  for(const flags of [{df:1},{dirty:true},{frame:true},{watch:base}])
    check({loop,...flags},[7],{hits:0,misses:1});
  for(const watch of [stack-3,stack-7,stack-11,bp-4])
    check({loop,watch,dirty:true},[7],{hits:0,trap:/unreachable/});
  // Each push can replace a string before the first compare. The stack
  // pointer can itself be unaligned. Also overlap the two character arrays.
  for(const p of [stack-12,stack-8,stack-4]) {
    check({loop,a:p},[7],{hits:1});
    check({loop,b:p},[7],{hits:1});
  }
  for(const offset of [1,2,3]) {
    check({loop,esp:stack+offset},[7],{hits:1});
    check({loop,n:8,b:left+offset},[23],{hits:1});
  }
  for(const p of [0,0xfffc,0x10000,capacity-4]) {
    const hits=Number(p>=0x10000);
    check({loop,a:p},[7],{hits});
    check({loop,b:p},[7],{hits});
  }
  check({loop,b:capacity-1},[7],{hits:0});
  for(const config of [{a:bad},{b:bad}])
    check({loop,...config},[7],{hits:0,trap:/out of bounds/});
  check({loop,tailFault:true},[7],{hits:1,trap:/out of bounds/});
  if(!release) summary.loops.push({head:loop.head.toString(16),hits:count(0)-h,misses:count(1)-m});
}

function median(values) {
  const sorted=values.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i-1]+sorted[i])/2;
}
function time(loop,n,rows) {
  const budget=(7+2*n)*rows,iterations=32768/rows,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,g,w:{run}}=f;
      f.init({loop,n,rows});
      const before=count(0),index=loop.index,head=loop.head;
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<iterations;i++) {
        g.setUint32(bp-4,0,true);
        r[index]=list;
        r[8]=head;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],loop.exit);
      assert.equal(count(0)-before,side*iterations*rows);
      times[side]=(user+system)*1000/(iterations*rows);
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {head:loop.head.toString(16),n,rows,budget,iterations,rounds,
    baselineNs:median(pairs.map(r=>r[0])),candidateNs:median(pairs.map(r=>r[1])),
    savedNs:median(pairs.map(([x,y])=>x-y)),fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(bench) summary.threadCpuPerRow=loops.flatMap(loop=>[time(loop,0,1),time(loop,3,8),time(loop,12,8)]);
console.log(JSON.stringify(summary));
