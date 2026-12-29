// node tools/perf/list_scan.mjs baseline_dir candidate_dir [--bench]
// Exercise the two-block CMP / TEST loop and its real callers and exits.
import assert from 'node:assert/strict';
import {pathToFileURL} from 'node:url';
import {load} from './trial_wasm.mjs';

const head=0x6d7610,jump=0x6d761b,scan=0x6d7620,next=0x6d7624;
const miss=0x6d762b,empty=0x6d763d,hit=0x6d7642,ret=0x20000,prior=0x6e2710;
const area=0x9000000,owner=area+32,nodes=area+256,stack=area+6144,output=area+96;
const limit=0x40000000,bad=0x50000000;
const word=(key,i,match)=>i===match?key:(i&1?key^0x80000000:key-1)>>>0;

// Independently check the budget cut, previous PC and auxiliary carry.
// TEST, JMP, MOV and the translated XOR all preserve the preceding AF.
export function route({count,key,match=-1,entry=scan,cycle=false,offset=0}) {
  let pc=entry,last=prior,af=offset&1,i=0;
  const trace=[];
  for(let n=0;n<=4*count+10;n++) {
    trace.push([pc,last,af,0]);
    if(pc===ret) {
      trace.push([pc,last,af,1]);
      break;
    }
    last=pc;
    if(pc===head) pc=count?jump:miss;
    else if(pc===jump) pc=scan;
    else if(pc===scan) {
      const value=word(key,i,match);
      af=+((value&15)<(key&15));
      pc=value===key?hit:next;
    } else if(pc===next) {
      if(++i===count && cycle) i=0;
      pc=i===count?miss:scan;
    } else if(pc===miss) pc=empty;
    else if(pc===hit || pc===empty) pc=ret;
    else assert.fail('unbounded list exit');
  }
  assert.ok(cycle || pc===ret);
  return trace;
}

function fixture(w) {
  assert.equal(w.run_prefix,undefined);
  assert.equal(w.capacity(),limit);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,origin=w.guest(),m=new DataView(mem,origin,limit);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const span=(addr,n)=>new Uint8Array(mem,origin+addr,n);
  const scratch=span(area,8192),low=span(0xffe0,64),zero=span(0,16),tail=span(limit-32,32);
  const put=(p,v)=>m.setUint32(p,v,true);
  function init({count,key,match=-1,entry=scan,offset=0,cycle=false,special}) {
    w.enter(entry);
    previous[0]=prior;
    stop[0]=2;
    scratch.fill(0xa5);
    const sp=stack+offset;
    const addr=i=>nodes+offset+i*16;
    let start=count?addr(0):0;
    for(let i=0;i<count;i++) {
      put(addr(i),word(key,i,match));
      put(addr(i)+8,i+1<count?addr(i+1):cycle?start:0);
    }
    if(special==='headTrap') start=bad;
    if(special==='nextTrap') put(addr(count-1)+8,bad);
    if(special==='lastWord') {
      // A final CMP can be in range even if the rest of the node is not.
      put(addr(count-2)+8,limit-4);
      put(limit-4,key);
    }
    if(special==='linkTrap') {
      // The key read is valid and the very next link load is out of bounds.
      // Never initialize or overwrite any private engine memory.
      const edge=mem.byteLength-origin-8;
      assert.notEqual(new DataView(mem).getUint32(origin+edge,true),key);
      put(addr(count-1)+8,edge);
    }
    if(special==='low' || special==='tail' || special==='null') {
      start=special==='low'?0xffff:special==='tail'?limit-12:0;
      put(start,key-1);
      put(start+8,addr(1));
    }
    put(owner+8,start);
    put(owner+16,0); // Keep the second list empty.
    put(sp,ret);
    put(sp+4,key);
    put(sp+8,special==='writeTrap'?bad:output);
    r.set([start,owner,key,0x7fffffff,sp,0x12345678,0xffffffff,0x89abcdef]);
    r.set([1,0,1,1,0,offset&1,1],9);
    if(entry===head) {r[0]=bad;r[2]=~key;}
    return start;
  }
  function step(budget) {
    let reason;
    const top=w.__stack_pointer?.value;
    try {reason=w.run(budget);}
    catch(e) {
      assert.ok(e instanceof WebAssembly.RuntimeError);
      assert.match(e.message,/out of bounds/i);
      reason=e.message;
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    return {reason,last:w.last(),pc:w.pc(),stop:w.stop_reason(),flags:w.flags(),cpu,scratch,low,zero,tail};
  }
  function time(row,repeats) {
    const start=init(row),found=row.match>=0,budget=2*row.count-Number(found);
    const run=w.run;
    let status=0;
    const before=process.threadCpuUsage();
    for(let i=0;i<repeats;i++) {
      r[8]=scan;r[0]=start;
      status|=run(budget);
    }
    const {user,system}=process.threadCpuUsage(before);
    assert.deepEqual([status,w.pc(),w.last()],[0,found?hit:miss,found?scan:next]);
    return (user+system)*1000/repeats;
  }
  return {init,step,time};
}

function verify(a,b,control) {
  const totals={cases:0,checks:0,traps:0,resumes:0};
  function check(row,cuts,trace,trapAt) {
    totals.cases++;
    for(const cut of cuts) {
      a.init(row);b.init(row);
      function step(n,total) {
        const label=JSON.stringify({row,cut,n,total});
        const ref=a.step(n),trial=b.step(n);
        assert.deepEqual(trial,ref,label);
        totals.checks++;
        if(trace) {
          assert.deepEqual([ref.pc,ref.last,(ref.flags>>4)&1,ref.reason],trace[total],label);
          assert.equal(ref.stop,ref.reason,label);
          if(ref.pc===ret) assert.equal(ref.scratch[output-area],row.match>=0?0:0xa5,label);
        } else {
          assert.equal(typeof ref.reason==='string',total>=trapAt,label);
          if(total>=trapAt) totals.traps++;
        }
      }
      step(cut,cut);
      if(trace && cut<trace.length-1) {
        step(trace.length-1-cut,trace.length-1);
        totals.resumes++;
      }
    }
  }
  function run(row) {
    const trace=route(row),end=trace.length-1;
    const cuts=row.count<=17?trace.keys():
      [0,1,2,3,7,8,15,16,31,32,63,64,65,66,67,127,128,129,end>>1,end-4,end-3,end-2,end-1,end];
    check(row,new Set([...cuts].filter(n=>n>=0 && n<=end)),trace);
  }
  for(const offset of [0,1,2,3]) {
    run({count:0,entry:head,key:0,offset});
    for(const count of [1,2,3,4,7,16,17,32,33,128,257]) {
      for(const key of [0,1,0x10,0x80000000,0xffffffff]) {
        for(const match of new Set([-1,0,count>>1,count-1])) run({count,key,match,offset});
        run({count,key,offset,cycle:true});
      }
      for(const entry of [head,jump,next]) run({entry,count,key:1,offset});
    }
    for(const special of ['low','tail','null']) run({count:4,key:17,offset,special});
    run({count:4,key:17,offset,match:3,special:'lastWord'});
    for(const count of [1,3,16]) {
      const end=2*count,key=0xdeadbeef;
      for(const [special,trapAt] of [['headTrap',1],['nextTrap',end+1],['linkTrap',end+2],
        ['writeTrap',end]]) {
        const match=special==='writeTrap'?count-1:-1;
        check({count,key,offset,special,match},[trapAt-1,trapAt,trapAt+1,trapAt+8],null,trapAt);
      }
      // A matching key must not chase an invalid successor.
      run({count,key,offset,match:count-1,special:'nextTrap'});
    }
  }
  assert.ok(totals.traps && totals.resumes);
  if(control.list_count || control.list_select) {
    const counts=()=>[0,1,2].map(i=>Number(control.list_count(i)));
    const active=counts();
    const [segments,fallbacks,mergedNodes]=active;
    assert.ok(segments>0 && fallbacks>0 && mergedNodes>=2*segments,'expected both merge and fallback');
    control.list_select(0);
    run({count:16,key:17});
    run({count:1,key:17,match:0});
    assert.deepEqual(counts(),active,'inactive scan changed counters');
    control.list_select(1);
    run({count:16,key:17});
    assert.ok(counts()[0]>segments,'scan did not resume');
    totals.active={segments,fallbacks,mergedNodes};
  }
  return totals;
}

function bench(a,b) {
  const median=values=>{
    const v=values.toSorted((x,y)=>x-y),i=v.length>>1;
    return (v[i-1]+v[i])/2;
  };
  const results=[];
  for(const count of [1,4,16,128]) for(const match of [-1,count-1]) {
    const row={count,match,key:17},times=[[],[]],delta=[],repeats=262144/count;
    for(let round=-4;round<16;round++) {
      for(const i of [round&1,1-(round&1)]) {
        const ns=(i?b:a).time(row,repeats);
        if(round>=0) times[i].push(ns);
      }
      if(round>=0) delta.push(times[0].at(-1)-times[1].at(-1));
    }
    results.push({count,match,repeats,oldNs:median(times[0]),newNs:median(times[1]),
      savedNs:median(delta),faster:delta.filter(n=>n>0).length,rounds:delta.length});
  }
  return results;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const args=process.argv.slice(2),measure=args.includes('--bench');
  if(measure) args.splice(args.indexOf('--bench'),1);
  assert.ok(args.length===2 && !args.some(s=>s.startsWith('--')),'expected baseline candidate [--bench]');
  const original=await load(args[0]),trial=await load(args[1]);
  assert.notEqual(original.w.memory.buffer,trial.w.memory.buffer);
  const a=fixture(original.w),b=fixture(trial.w);
  const result={baseline:original.hash,candidate:trial.hash,...verify(a,b,trial.w)};
  if(measure) result.bench=bench(a,b);
  console.log(JSON.stringify(result));
}
