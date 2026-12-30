// node tools/perf/list_miss_check.mjs baseline_dir list_dir [--lean] [--bench]
import assert from 'node:assert/strict';
import {combinedTransformEngine, listMissEngine, storePairLeanEngine, listMissLeanEngine} from './reference_build.mjs';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2),bench=args.at(-1)==='--bench';
if(bench) args.pop();
const lean=args.at(-1)==='--lean';
if(lean) args.pop();
assert.equal(args.length,2,'expected baseline and list directories');
const base=await load(args[0]),trial=await load(args[1]);
assert.equal(base.hash,lean?storePairLeanEngine:combinedTransformEngine);
assert.equal(trial.hash,lean?listMissLeanEngine:listMissEngine);
assert.deepEqual(Object.keys(trial.w).sort(),Object.keys(base.w).sort());
assert.notEqual(base.w.memory.buffer,trial.w.memory.buffer);
const scan=0x467c50,next=0x467c54,hit=0x467c62,miss=0x467c5d,prior=0x467c42;
const area=0x9000000,limit=0x40000000,bad=0x50000000;
const stats={baseline:base.hash,candidate:trial.hash,checks:0,traps:0,resumes:0};

function fixture(w) {
  assert.equal(w.capacity(),limit);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,guest=Buffer.from(mem,w.guest(),limit);
  const cpu=Buffer.from(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const edge=mem.byteLength-w.guest()-4;
  function init({nodes,key,entry=scan,af=1}) {
    w.enter(entry);
    previous[0]=prior;
    stop[0]=2;
    for(const [addr,value,link] of nodes) {
      if(addr>=limit) continue;
      guest.writeUInt32LE(value,addr);
      if(addr<=limit-8) guest.writeUInt32LE(link,addr+4);
    }
    guest.writeUInt32LE(0x20000,area+8200);
    r.set([nodes[0][0],area,0xabcdef01,0x80000000,area+8192,0x12345678,0xffffffff,key]);
    r.set([1,0,1,1,0,af,1],9);
  }
  function state(reason) {
    return {reason,pc:w.pc(),last:w.last(),stop:w.stop_reason(),flags:w.flags(),cpu};
  }
  function step(n) {
    try {return state(w.run(n));}
    catch(e) {
      assert.ok(e instanceof WebAssembly.RuntimeError);
      assert.match(e.message,/out of bounds/i);
      return state('trap');
    }
  }
  function timed(row,n) {
    init(row);
    const start=performance.now();
    const reason=w.run(n);
    const ms=performance.now()-start;
    return {ms,result:state(reason)};
  }
  return {guest,init,step,timed,edge,edgeKey:new DataView(mem).getUint32(mem.byteLength-4,true)};
}
const a=fixture(base.w),b=fixture(trial.w);
assert.equal(a.edge,b.edge);
assert.equal(a.edgeKey,b.edgeKey);

// Independently predict every budget cut. TEST preserves AF from CMP.
function check(row,end,trapAt=Infinity) {
  const {nodes,key,entry=scan}=row;
  const byAddress=new Map(nodes.map(node=>[node[0],node]));
  let pc=entry,last=prior,af=row.af??1,eax=nodes[0][0],edx=0xabcdef01;
  const trace=[];
  for(let i=0;i<=end && i<trapAt;i++) {
    trace.push([pc,last,af,eax,edx]);
    if(i===end || i+1===trapAt) break;
    const [,value,link]=byAddress.get(eax);
    last=pc;
    if(pc===scan) {
      af=Number((value&15)<(key&15));
      pc=value===key?hit:next;
    } else {
      assert.equal(pc,next);
      edx=eax;
      eax=link;
      pc=eax?scan:miss;
    }
  }
  // Leave a spare block so the optimized loop sees a matching node
  // with enough budget to speculate, and check the actual exit too.
  if(trace.at(-1)[0]===hit || trace.at(-1)[0]===miss) {
    a.init(row);
    b.init(row);
    const ref=a.step(end+1);
    assert.deepEqual(b.step(end+1),ref);
    assert.equal(ref.reason,0);
    assert.equal(ref.last,trace.at(-1)[0]);
    assert.equal(ref.pc,ref.last===miss?0x20000:eax===area?0x467c66:0x467c8d);
    stats.checks++;
  }
  for(let cut=0;cut<=end;cut++) {
    a.init(row);
    b.init(row);
    function step(n,total) {
      const ref=a.step(n),actual=b.step(n);
      const label=JSON.stringify({key,entry,start:nodes[0][0],end,cut,n,total});
      assert.deepEqual(actual,ref,label);
      stats.checks++;
      if(total>=trapAt) {
        assert.equal(ref.reason,'trap',label);
        assert.equal(ref.pc,trace.at(-1)[0],label);
        assert.equal(ref.last,ref.pc,label);
        stats.traps++;
      } else {
        assert.equal(ref.reason,0,label);
        assert.equal(ref.stop,0,label);
        assert.deepEqual([ref.pc,ref.last,(ref.flags>>>4)&1,ref.cpu.readUInt32LE(0),
          ref.cpu.readUInt32LE(8)],trace[total],label);
      }
    }
    step(cut,cut);
    if(cut<end && cut<trapAt) {
      step(end-cut,end);
      stats.resumes++;
    }
  }
}

function chain(count,key,offset,match=-1,cycle=false) {
  const addr=i=>area+offset+16*i;
  const nodes=Array.from({length:count},(_,i)=>[addr(i),
    i===match?key:(i%2?key^0x80000000:key-1)>>>0,
    i+1<count?addr(i+1):cycle?addr(0):0]);
  return {nodes,key,af:offset&1};
}
for(const offset of [0,1,2,3]) {
  for(const count of [1,3,8,17,33]) for(const key of [0,1,0x10,0x80000000,0xffffffff]) {
    for(const match of new Set([-1,0,count>>1,count-1]))
      check(chain(count,key,offset,match),match<0?2*count:2*match+1);
    check(chain(count,key,offset,-1,true),4*count+1);
    check({...chain(count,key,offset),entry:next},2*count-1);
  }
}
const key=0xdeadbeef;
for(const start of [0,0xffff,0x10000,limit-9,limit-8])
  check({key,nodes:[[start,key-1,area],[area,key,0]]},3);
check({key,nodes:[[area,1,limit-4],[limit-4,key,bad]]},3);
check({key,nodes:[[area,key,bad]]},1);
// A set sign bit on the successor is observable before a later trap.
check({key,nodes:[[area,key-1,0x80000000]]},2);
// Last physical dword permits CMP but traps on MOV EAX,[EAX+4].
// Never initialize bytes outside guest memory.
assert.notEqual(a.edgeKey,key);
for(const prefix of [0,1,8,33]) {
  for(const addr of [bad,a.edge]) {
    const row=chain(prefix,key,1);
    if(prefix) row.nodes.at(-1)[2]=addr;
    row.nodes.push([addr,a.edgeKey,0]);
    const trapAt=2*prefix+(addr===bad?1:2);
    check(row,trapAt+2,trapAt);
  }
}

if(bench) {
  const misses=71666,row=chain(257,key,0,-1,true);
  const times=[[],[]],delta=[];
  for(let round=-6;round<20;round++) {
    const samples=[];
    for(const i of [round&1,1-(round&1)]) {
      const {ms,result}=[a,b][i].timed(row,2*misses);
      assert.deepEqual([result.reason,result.pc,result.last],[0,scan,next]);
      samples[i]=result;
      if(round>=0) times[i].push(ms);
    }
    assert.deepEqual(samples[0],samples[1]);
    if(round>=0) delta.push(times[0].at(-1)-times[1].at(-1));
  }
  function median(xs) {
    const sorted=xs.toSorted((x,y)=>x-y),i=xs.length/2;
    return (sorted[i-1]+sorted[i])/2;
  }
  stats.bench={misses,rounds:delta.length,baselineMs:median(times[0]),candidateMs:median(times[1]),
    savedMs:median(delta),faster:delta.filter(t=>t>0).length};
}
assert.ok(a.guest.equals(b.guest),'different guest memory');
console.log(JSON.stringify({...stats,guestBytes:a.guest.length}));
