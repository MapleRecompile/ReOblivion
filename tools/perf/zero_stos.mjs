// node tools/perf/zero_stos.mjs [--check-only] [baseline [candidate]]
// Exercise the actual run() entry. No test follows a host call or an indirect return.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2),checkOnly=args.includes('--check-only');
if (checkOnly) args.splice(args.indexOf('--check-only'),1);
assert.ok(args.length<=2 && args.every(s=>!s.startsWith('--')));
const [original='build/fps-cold-spike/candidate',candidate='build/fps-zero-stos/candidate']=args;
const ref=await load(original),trial=await load(candidate);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
assert.notEqual(ref.hash,trial.hash);
const entry=0x41cdaa,next=0x41cdbf,compare=0x41cda2,reset=0x41cabf,debugFill=0x401d62;
const variable=0x401259;
const base=0x9000000,tls=base+1024,stack=base+2048,object=base+2560,node=base+3072;
const size=93*4,capacity=0x40000000;
const summary={baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0,watchTraps:0};

function fixture(w) {
  const mem=w.memory.buffer,guest=w.guest(),end=guest+capacity;
  assert.equal(w.capacity(),capacity);
  assert.equal(end,1080994624);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  assert.equal(w.run_prefix,undefined);
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const g=new DataView(mem,guest,capacity),put=(p,x)=>g.setUint32(p,x,true);
  // Watch base, length, dirty count, frame watch and four dirty ranges.
  const hooks=new Uint32Array(mem,end,20);
  assert.deepEqual(hooks,new Uint32Array(20));
  const previous=new Uint32Array(mem,w.last_address(),1);
  const stop=new Uint32Array(mem,w.stop_address(),1);
  // Include canaries around each possible destination and source. An overrun
  // by <=4 bytes past the guest arena lands in hooks[0], not outside Wasm.
  const scratch=new Uint8Array(mem,guest+base,4096);
  const low=new Uint8Array(mem,guest+0xfc00,2048),high=new Uint8Array(mem,end-1024,1024);
  function init({pc=entry,esi=tls,ebx=object,edx=node,esp=stack,df=0,seed=0,key=0x32,
                 watch,dirty=false,frame=false,same=false,bytes=0}) {
    hooks.fill(0);
    w.enter(pc);
    scratch.fill(0xa5^seed);
    low.fill(0x5a);
    high.fill(0x9c);
    previous[0]=0x41cd99;
    stop[0]=2;
    r.set([0xdeadbeef,0x12345678,edx,ebx,esp,0,esi,tls]);
    for(let i=9;i<15;i++) r[i]=(seed>>(i-9))&1;
    r[15]=df;
    if (pc===debugFill) put(tls-4,bytes); // Explicitly bound both REP counts.
    if (pc===variable) {
      put(esi+0x30,bytes/8);
      put(esi+0x34,tls+1);
    }
    if (pc===compare) put(esi+12,same?ebx:0);
    if (edx>=base && edx<=base+4084) {
      put(edx+4,key);
      put(edx+8,0);
    }
    hooks.set([watch??0xabababab,+(watch!==undefined),+dirty,+frame,
      base,scratch.length,0xffffffff,0]);
  }
  function run(budget) {
    let reason;
    const top=w.__stack_pointer?.value;
    try {reason=w.run(budget);}
    catch(error) {
      if (!(error instanceof WebAssembly.RuntimeError)) throw error;
      reason=error.message;
      if (top!==undefined) w.__stack_pointer.value=top;
    }
    return {reason,last:w.last(),stop:w.stop_reason(),pc:w.pc(),cpu,hooks,scratch,low,high};
  }
  return {init,run,r,g,w,linearEnd:mem.byteLength-guest};
}

const a=fixture(ref.w),b=fixture(trial.w);
assert.equal(a.linearEnd,b.linearEnd);
assert.notEqual(a.r.buffer,b.r.buffer);
function equal(actual,expected,label) {
  for(const key of Object.keys(expected))
    assert.deepEqual(actual[key],expected[key],label+' '+key);
}
function check(config,budgets=[1],trap=null) {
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

for(let offset=0;offset<4;offset++) for(const df of [0,1]) {
  const esi=tls+offset,start=esi+16,seed=(offset*17)^(df?63:0);
  const row={esi,df,seed,esp:stack+offset,edx:node+offset};
  const result=check(row,[0,1]);
  assert.equal(result.last,entry);
  assert.equal(result.pc,next);
  assert.equal(a.r[0],0);
  assert.equal(a.r[1],0);
  assert.equal(a.r[7],start+(df?-size:size));
  assert.deepEqual([...a.r.slice(9)],[0,1,0,0,1,(seed>>5)&1,df]);
  assert.equal(a.g.getUint32(esi+12,true),object);
  for(let i=0;i<93;i++) {
    // A backward REP zeros the owner too, then the final MOV restores it.
    assert.equal(a.g.getUint32(start+(df?-4:4)*i,true),df && i===1?object:0);
  }
  // CMP -> clear -> install node -> read next -> push return to Leave.
  // Stop before executing the wrapper, even with an aliased stack.
  for(let cut=0;cut<=5;cut++) {
    const end=check({...row,pc:compare},[cut,5-cut]);
    assert.equal(end.pc,0x401020);
    assert.equal(end.last,0x41cdd3);
  }
  assert.equal(check({...row,pc:compare,same:true}).pc,next);
  for(const key of [0,1,92,93,95,255]) check({...row,key},[1,1,1]);
  for(const alias of [esi+12,start,start+4,start+size-8]) {
    check({...row,edx:alias},[2,1]);
    check({...row,esp:alias,ebx:alias},[4]);
    check({...row,pc:reset,esp:alias},[1]);
  }
  check({...row,frame:true});
  const dirty=check({...row,dirty:true});
  assert.deepEqual([...dirty.hooks.slice(6,8)],df?[start-size+4,start+4]:[start-4,start+size]);
  check({...row,watch:base,dirty:true,frame:true});
  for(const i of [0,31,92])
    check({...row,dirty:true,watch:start+(df?-4:4)*i+offset},[1],/unreachable/);
  if(!df) check({...row,watch:esi+12},[1],/unreachable/);
}

for(const dst of [0xfffc,0xffff,0x10000,0x10001,capacity-size-1,capacity-size,
                  capacity-size+1,capacity-size+4])
  check({esi:dst-16});
// First dword straddles or lies beyond the actual Wasm memory. Also fault
// after a successful clear by making only the following node read invalid.
for(const dst of [a.linearEnd-3,a.linearEnd-1,a.linearEnd,0x50000000])
  check({esi:dst-16},[1],/out of bounds/);
check({edx:0x50000000},[1,1],/out of bounds/);
check({edx:0x50000000},[2],/out of bounds/);
// The TLS epoch reset clears the same 93 slots and pops the saved EDI.
// A distinct nonzero STOSD followed by STOSB must retain the original byte.
for(const df of [0,1]) {
  check({pc:reset,df});
  // A second zero-fill site computes ECX from a byte count in units of
  // eight. Straddle the 32-byte minimum on a misaligned destination.
  for(const bytes of [0,8,24,32,40,368,376,768]) {
    check({pc:variable,esi:object,df,bytes});
    assert.equal(a.r[7],tls+1+(df?-bytes:bytes));
    for(let i=0;i<bytes;i+=4)
      assert.equal(a.g.getUint32(tls+1+(df?-i:i),true),0);
  }
  for(const bytes of [0,1,28,31,32,33,36,371,372,375]) {
    assert.equal(check({pc:debugFill,df,bytes}).pc,0x401620);
    if(!df) for(let i=0;i<bytes;i++) assert.equal(a.g.getUint8(tls+i),0xcd);
  }
}

function median(rows) {
  const sorted=rows.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i]+sorted[i-1])/2;
}
function bench(esi,budget) {
  // Includes resetting EIP and a JS -> Wasm run call per iteration.
  // Multi-block cases end at 0x41cdcc before EDX or ESP can change.
  const iterations=32768,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,w:{run}}=f;
      f.init({esi});
      let status=0;
      const start=process.threadCpuUsage();
      for(let j=0;j<iterations;j++) {
        r[8]=entry;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],budget===1?next:0x41cdcc);
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {budget,offset:esi-tls,iterations,rounds,baselineNs:median(pairs.map(r=>r[0])),
    candidateNs:median(pairs.map(r=>r[1])),savedNs:median(pairs.map(([x,y])=>x-y)),
    fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(!checkOnly) summary.threadCpu=[bench(tls,1),bench(tls+1,1),bench(tls,2)];
console.log(JSON.stringify(summary));
