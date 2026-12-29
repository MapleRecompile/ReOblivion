// node tools/perf/lookup_match.mjs [--bench | --self-check] [baseline-dir [candidate-dir]]
// Start after EnterCriticalSection and never execute the Leave wrapper.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2),bench=args.includes('--bench'),self=args.includes('--self-check');
const dirs=args.filter(s=>s!=='--bench' && s!=='--self-check');
assert.ok(!(self&&bench) && dirs.length<=(self?1:2) && dirs.every(s=>!s.startsWith('--')));
const [baseline='build/fps-cold-spike/candidate',candidate='build/fps-lookup-match/candidate']=dirs;
const ref=await load(baseline),trial=await load(self?baseline:candidate);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
if(!self) assert.notEqual(ref.hash,trial.hash);
const summary={baseline:ref.hash,candidate:trial.hash,self,cases:0,checks:0,traps:0,watchTraps:0};
const entry=0x41cd8e,next=0x41cdcc,leave=0x41cdd3;
const base=0x9000000,tls=base+1024,stack=base+2304,obj=base+2560,node=base+3072;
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
  const g=new DataView(mem,guest,capacity);
  const scratch=new Uint8Array(mem,guest+base,8192);
  const low=new Uint8Array(mem,guest+0xfc00,2048),high=new Uint8Array(mem,end-2048,2048);
  const put=(p,x)=>{if(p<=capacity-4) g.setUint32(p,x,true);};
  function init({esi=tls,esp=stack,ebx=obj,head=node,bp=0,key=50,count=1,found=0,
                 tail=0,owner=0,same=false,seed=0,df=0,watch,dirty=false,frame=false}) {
    hooks.fill(0);
    w.enter(entry);
    previous[0]=0x401010;
    stop[0]=2;
    scratch.fill(0xa5^seed);
    low.fill(0x5a);
    high.fill(0x9c);
    r.set([0xdeadbeef,0xad5b00,0x12345678,ebx,esp,bp,esi,key]);
    for(let i=9;i<15;i++) r[i]=(seed>>(i-9))&1;
    r[15]=df;
    put(esi+12,same?ebx:owner);
    put(ebx+4,count?head:0);
    put(esp+20,0xabcd1200+key);
    for(let i=0;i<count;i++) {
      const p=head+16*i;
      if(p+4<capacity) g.setUint8(p+4,i===found?key:key+1);
      put(p+8,i+1<count?p+16:tail);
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
function check(config,budgets,trap) {
  const label=JSON.stringify({config,budgets});
  a.init(config);
  b.init(config);
  let result;
  for(const [i,budget] of budgets.entries()) {
    result=a.run(budget);
    equal(b.run(budget),result,label+' step '+i);
    if(trap && i===budgets.length-1) {
      assert.match(result.reason,trap,label);
      summary.traps++;
      if(config.watch!==undefined) summary.watchTraps++;
    } else {
      assert.equal(result.reason,0,label);
      assert.equal(result.stop,0,label);
    }
    summary.checks++;
  }
  summary.cases++;
  return result;
}

for(const same of [true,false]) for(const found of [0,1,2,7,16,31,32,63]) {
  const blocks=3*found+(same?5:6);
  for(const key of [0,1,50,92,93,95,128,255]) {
    const offset=key%4,head=node+offset,esi=tls+offset;
    const row={same,found,count:found+2,key,head,esi,esp:stack+offset,ebx:obj+offset,seed:key};
    for(let cut=0;cut<=blocks;cut++) {
      // Stop before cc and then repeat with room for the fused path and cc.
      const result=check(row,[cut,blocks-cut]);
      assert.equal(result.pc,next);
      assert.equal(result.last,0x41cdbf);
      assert.equal(a.r[2],head+16*found);
      assert.equal(a.r[5],a.r[2]);
      assert.equal(a.r[1],key);
      assert.equal(a.g.getUint32(esi+12,true),row.ebx);
      assert.equal(a.g.getUint32(esi+16+4*key,true),a.r[2]);
      assert.equal(check(row,[cut,blocks+1-cut]).pc,0x41cd95);
    }
    // A spare block reads the successor, then EBP causes the walk to exit.
    assert.equal(check(row,[blocks+1,1]).pc,leave);
    assert.equal(check({...row,count:found+1},[blocks+2]).pc,0x401020);
  }
}
for(const count of [0,1,8,65]) {
  const blocks=1+3*count;
  for(let cut=0;cut<=blocks;cut++)
    assert.equal(check({count,found:-1},[cut,blocks-cut]).pc,leave);
  if(count) check({count,found:-1,tail:node},[97,101]);
}
for(const bp of [1,0x80000000]) assert.equal(check({bp},[2]).pc,leave);

for(const owner of [1,15,16,0xffffffff,0x80000001]) {
  check({owner},[7]);
  assert.equal(a.r[14],Number((owner&15)!==0));
}
for(const df of [0,1]) {
  const start=tls+16,step=df?-4:4;
  for(const seed of [0,31,32,63]) {
    const row={df,seed};
    check(row,[7]);
    check({...row,frame:true},[7]);
    check({...row,dirty:true,watch:base},[7]);
    check({...row,dirty:true},[7]);
    // REP may overwrite the tag, successor, stack argument or object head.
    for(const alias of [tls+12,start,start+step,start+92*step]) {
      check({...row,head:alias-4},[7]);
      check({...row,esp:alias-20},[7]);
      check({...row,ebx:alias-4},[7]);
    }
  }
  for(const i of [0,45,92])
    check({df,dirty:true,watch:start+step*i+2},[7],/unreachable/);
  check({df,watch:tls+12},[7],/unreachable/);
  for(const same of [false,true])
    check({df,same,key:255,watch:start+4*255},[same?6:7],/unreachable/);
}
// The install can overwrite the link used by the following translated block.
check({head:tls+16+4*50-8,same:true},[6]);
for(const address of [0xfffc,0xffff,0x10000,capacity-388]) {
  check({esi:address},[6]);
  check({head:address},[7]);
  check({esp:address},[6]);
  check({ebx:address},[6]);
}
for(const config of [{ebx:bad},{head:bad},{esp:bad},{esi:bad},{found:-1,tail:bad}])
  check(config,[9],/out of bounds/);
// The tag fits at the arena edge. Only the original continuation reads +8.
check({head:capacity-5},[6]);
check({found:-1,tail:bad},[4,2],/out of bounds/);

function median(values) {
  const sorted=values.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i-1]+sorted[i])/2;
}
function time(found,same) {
  // Include the original cc block so the fused path has enough budget.
  const budget=3*found+(same?6:7),iterations=32768,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,g,w:{run}}=f;
      f.init({found,count:found+1,same});
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<iterations;i++) {
        // Restore the owner each time so every switch executes the full clear.
        g.setUint32(tls+12,same?obj:0,true);
        r[5]=0;
        r[7]=50;
        r[8]=entry;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],leave);
      assert.equal(r[5],node+16*found);
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {found,same,budget,iterations,rounds,baselineNs:median(pairs.map(r=>r[0])),
    candidateNs:median(pairs.map(r=>r[1])),savedNs:median(pairs.map(([x,y])=>x-y)),
    fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(bench) summary.threadCpu=[0,1,7].flatMap(found=>[time(found,false),time(found,true)]);
console.log(JSON.stringify(summary));
