// node tools/perf/type_miss.mjs [--bench | --release] [baseline-dir [control-dir]]
// --self-check [baseline-dir] verifies the fixtures using two baseline instances.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const release=process.argv.slice(2).includes('--release');
const args=process.argv.slice(2).filter(x=>x!=='--release'),bench=args.includes('--bench'),self=args.includes('--self-check');
const dirs=args.filter(s=>s!=='--bench' && s!=='--self-check');
assert.ok(!(bench && self) && dirs.length<=(self?1:2) && dirs.every(s=>!s.startsWith('--')));
const [baseline='build/fps-cold-spike/candidate',candidate='build/fps-type-miss/candidate']=dirs;
const ref=await load(baseline),trial=await load(self?baseline:candidate);
const {type_miss_select:select,type_miss_count:count}=trial.w;
assert.ok(!(self && release));
if(!self) {
  assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
  assert.notEqual(ref.hash,trial.hash);
  if(release) {
    assert.ok(!bench && count===undefined && select===undefined,'expected uninstrumented engine');
  } else {
    assert.equal(typeof select,'function','build the candidate with --control');
    assert.equal(typeof count,'function');
  }
}
const summary={...(release?{release:true}:{}),self,baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0};
const entry=0x961610,exit=0x9616fb,caller=0x96189f;
const base=0x9000000,obj=base+128,table=base+256,list=base+512,records=base+2048;
const left=base+12288,right=base+16384,stack=base+20480,bp=stack-4;
const capacity=0x40000000,bad=0x50000000;

function fixture(w) {
  const mem=w.memory.buffer,guest=w.guest(),end=guest+capacity;
  assert.equal(w.capacity(),capacity);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const hooks=new Uint32Array(mem,end,20);
  assert.deepEqual(hooks,new Uint32Array(20));
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const g=new DataView(mem,guest,capacity),bytes=new Uint8Array(mem,guest,capacity);
  const scratch=bytes.subarray(base,base+24576);
  const low=bytes.subarray(0xfc00,0x10400),high=bytes.subarray(capacity-2048);
  const put=(p,x)=>g.setUint32(p,x,true);
  function init({a=left,b=right,n=0,x=65,y=66,nul,rows=1,lengths,sameAt=-1,equalAt=-1,
                 esp=stack,seed=0,df=0,watch,dirty=false,frame=false,limit=rows,
                 array=list,descriptor=table,recordAt=records,faultAt=-1}) {
    hooks.fill(0);
    w.enter(entry);
    previous[0]=0x96189a;
    stop[0]=2;
    scratch.fill(0xa5^seed);
    low.fill(0x5a);
    high.fill(0x9c);
    r.set([0xdeadbeef,0x12345678,0xabcdef01,obj,esp,0x81020304,0x76543210,0xfedcba98]);
    for(let i=9;i<15;i++) r[i]=(seed>>(i-9))&1;
    r[15]=df;
    function string(p,len,last) {
      if(!p || p>=capacity) return;
      bytes.fill(97,p,p+len);
      bytes[p+len]=last;
      bytes[p+len+1]=0;
      if(nul!==undefined) bytes[p+nul]=0;
    }
    const longest=lengths?Math.max(...lengths):n;
    string(a,n,x);
    string(b,longest,y);
    put(esp,caller);
    put(esp+16,b-8);
    put(obj+16,descriptor);
    if(descriptor<capacity) {
      put(descriptor+8,limit);
      put(descriptor+12,array);
    }
    for(let i=0;i<rows;i++) {
      const record=recordAt+i*32;
      let p=a;
      if(lengths) {
        p=a+256*i;
        string(p,lengths[i],x);
      }
      if(i===equalAt) {
        p=right+512;
        string(p,longest,y);
      }
      if(i===sameAt) p=b;
      if(array+4*i<=capacity-4) put(array+i*4,i===faultAt?bad:record);
      put(record,p-8);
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
  return {w,r,g,init,run,previous};
}
const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
function equal(actual,expected,label) {
  for(const key of Object.keys(expected)) assert.deepEqual(actual[key],expected[key],label+' '+key);
}
function counters() {
  return self||release?[]:[count(0),count(1),count(2)];
}
function check(config,budgets,{hits,misses,trap,pc}={}) {
  const label=JSON.stringify({config,budgets});
  a.init(config);
  b.init(config);
  const before=counters();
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
  if(pc!==undefined) assert.equal(result.pc,pc,label);
  if(!self && !release) {
    const [fast,slow,skipped]=counters().map((value,i)=>value-before[i]);
    if(hits!==undefined) assert.equal(fast,hits,label+' hits');
    if(misses!==undefined) assert.equal(slow,misses,label+' misses');
    assert.equal(skipped,2*fast*(config.rows??1),label+' skipped');
  }
  summary.cases++;
  return result;
}
function steps(config,target) {
  a.init(config);
  for(let i=1;i<=4096;i++) {
    const result=a.run(1);
    assert.equal(result.reason,0);
    if(result.pc===target) return i;
  }
  assert.fail(JSON.stringify({config,target}));
}
function cost({rows=1,n=0,lengths}) {
  return 2+14*rows+4*(lengths?lengths.reduce((x,y)=>x+y):rows*n);
}
function scan(config,cuts=true,hits=1) {
  const budget=cost(config);
  if(cuts) for(let cut=0;cut<=budget;cut++)
    check(config,[cut,budget-cut],{pc:exit,hits:cut>1 && cut<budget?0:hits});
  check(config,[budget-1,1],{pc:exit,hits:0,misses:1});
  const result=check(config,[budget],{pc:exit,hits,misses:1-hits});
  assert.equal(result.last,0x9616ea);
  const rows=config.rows??1,frame=(config.esp??stack)-4;
  assert.equal(a.r[6],records+32*(rows-1));
  assert.equal(a.r[7],(config.array??list)+4*rows);
  assert.equal(a.g.getUint32(frame-4,true),rows);
  assert.equal(a.g.getUint32(frame-36,true),0x9616de);
  check(config,[budget+2],{pc:caller,hits});
}

if(!self && !release) select(0);
check({},[16],{pc:exit,hits:0,misses:0});
if(!self && !release) select(1);
for(const n of [0,1,2,3,4,5,6,7,8,15,16,31,64])
  for(const [x,y] of [[0,1],[255,0],[127,128],[254,1]])
    scan({n,x,y,b:right+(x&3),seed:y&63});
for(const lengths of [[0,2],[8,1,4,0,3],[1,7,20,3,0,8,4,2,5]])
  scan({lengths,rows:lengths.length});
for(const rows of [32,255,256,257]) scan({rows},false,+(rows<=256));
for(const n of [255,256]) scan({n},false,+(n<256));
for(const offset of [1,2,3]) {
  scan({esp:stack+offset,array:list+offset},false);
  const row={a:left+offset,n:7};
  check(row,[steps(row,exit)],{hits:0,misses:1,pc:exit});
}
check({rows:0},[2],{hits:0,pc:exit});
for(const flags of [{df:1},{dirty:true},{frame:true},{watch:base}])
  scan(flags,false,0);
for(const watch of [bp,bp-4,bp-20,bp-24,bp-28,bp-32,bp-36])
  check({watch,dirty:true},[16],{hits:0,trap:/unreachable/});

// Both direct identity and equal names must enter the original match branches.
// Give the fast path enough budget to search all rows even when a match is late.
for(const n of [0,3,4,7,16]) for(const i of [0,1,3])
  for(const key of ['sameAt','equalAt']) {
    const row={n,rows:4,[key]:i};
    const budget=steps(row,caller);
    check(row,[budget],{pc:caller,hits:0,misses:1});
    assert.equal(a.r[0],records+i*32);
    for(const target of [0x96164a,0x9616e4]) {
      const cut=steps(row,target);
      check(row,[cut,budget-cut],{pc:caller,hits:0});
    }
  }

// A shared terminator makes trailing differences irrelevant, even in one word.
for(const nul of [0,1,2,3,4,7,8]) {
  const row={nul,n:nul+1};
  check(row,[steps(row,caller)],{pc:caller,hits:0,misses:1});
  assert.equal(a.r[0],records);
}

// PUSHes change these operands before strcmp. At the second pass the array
// base, descriptor and record can also have been overwritten by the first.
for(const p of [bp-36,bp-32,bp-28,bp-4]) for(const key of ['a','b']) {
  const row={[key]:p};
  check(row,[steps(row,exit)],{pc:exit,hits:0});
}
check({array:bp-32},[16],{hits:0,trap:/out of bounds/});
check({descriptor:bp-44},[16],{hits:0,trap:/out of bounds/});
check({recordAt:bp-32},[16],{hits:0});
for(const row of [{a:bad},{b:bad},{descriptor:bad},{array:bad},
                  {rows:3,faultAt:2},{rows:2,array:capacity-4}])
  check(row,[cost(row)],{hits:0,trap:/out of bounds/});
for(const p of [0,0xfffc,0x10000,0x10008,capacity-4]) for(const key of ['a','b'])
  scan({[key]:p},false,+(p>=0x10008));
scan({array:capacity-4},false);
scan({b:capacity-1},false,0);
scan({b:left+1,n:8},false);

function median(values) {
  const sorted=values.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i-1]+sorted[i])/2;
}
function time(n,rows) {
  const budget=cost({n,rows}),iterations=16384/rows,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,w:{run},previous}=f;
      f.init({n,rows});
      const before=counters();
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<iterations;i++) {
        r[4]=stack;
        r[5]=0x81020304;
        r[6]=0x76543210;
        r[7]=0xfedcba98;
        r[8]=entry;
        previous[0]=0x96189a;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],exit);
      assert.deepEqual(counters().map((v,i)=>v-before[i]),[side*iterations,0,side*iterations*2*rows]);
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {n,rows,budget,iterations,rounds,
    baselineNs:median(pairs.map(r=>r[0])),candidateNs:median(pairs.map(r=>r[1])),
    savedNs:median(pairs.map(([x,y])=>x-y)),fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(!self && !release) summary.counts=counters();
if(bench) summary.threadCpuPerCall=[time(0,1),time(3,8),time(12,8),time(0,32)];
console.log(JSON.stringify(summary));
