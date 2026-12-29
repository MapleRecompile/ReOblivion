// node tools/perf/frontier_entries.mjs cold_dir candidate_dir [--bench]
// Bound the walk explicitly. Never execute the insertion or error handlers.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2),measure=args.includes('--bench');
if(measure) args.splice(args.indexOf('--bench'),1);
assert.ok(args.length===2 && args.every(x=>!x.startsWith('--')),'expected cold candidate [--bench]');
const ref=await load(args[0]),trial=await load(args[1]);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
assert.notEqual(ref.hash,trial.hash);
const path=[0x66aba8,0x66abaf,0x66abbd,0x66abe0,0x66abed],head=path[0];
const end=0x66abf3,insert=0x66ac06,invalid=0x66abcc;
const root=0x9000000,index=0xae500c,size=0x40000000,bad=0x50000000;
const summary={baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0};

function fixture(w) {
  const mem=w.memory.buffer,base=w.guest(),limit=base+size;
  assert.equal(w.capacity(),size);
  assert.equal(limit,1080994624);
  assert.equal(w.regs(),limit+88);
  assert.equal(w.cpu_bytes(),424);
  w.initialize_sections(); w.bind_imports();
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const f=new DataView(mem,w.regs(),cpu.length),g=new DataView(mem,base,size);
  const put=(p,n)=>g.setUint32(p,n,true),word=(p,n)=>g.setUint16(p,n,true);
  const flt=(p,n)=>g.setFloat32(p,n,true);
  const hooks=new Uint32Array(mem,limit,20),last=new Uint32Array(mem,w.last_address(),1);
  const span=(p,n)=>new Uint8Array(mem,base+p,n);
  const arena=span(root,0x6000),globals=span(index,8),high=span(size-32,32),low=span(0xffe0,96);
  assert.deepEqual(hooks,new Uint32Array(20));
  function init({n=8,offset=0,top=0,cw=0x37f,sw=0,tag=0xffff,seed=0,cycle=-1,
                 change='',at=0,bits=0,threshold=512,watch=0,dirty=0,frame=0}) {
    hooks.fill(0);
    w.enter(head);
    arena.fill(0xa5); low.fill(0x5a); high.fill(0x9c); globals.fill(0);
    const stack=root+64+offset,table=root+0x4000+offset;
    const node=i=>root+0x100+16*i+offset,obj=i=>root+0x2100+4*i+offset;
    last[0]=0x66ab9a;
    r.set([0xaabbccdd,0x12345678,0x87654321,root,stack,0x100,table,node(0)]);
    for(let i=9;i<16;i++) r[i]=(seed>>>(i-9))&1;
    // Exercise occupied physical slots, exact-integer metadata and sticky IE.
    if(seed) cpu.fill(seed,72,208);
    f.setUint32(208,top,true); f.setUint16(212,cw,true);
    f.setUint16(214,sw,true); f.setUint16(216,tag,true);
    hooks.set([node(0),watch,dirty,frame,root,arena.length,0xffffffff,0]);
    flt(stack+12,threshold);
    put(index,table); word(index+4,n);
    for(let i=0;i<n;i++) {
      put(node(i),i+1<n?node(i+1):cycle<0?0:node(cycle));
      put(node(i)+8,obj(i)); word(obj(i),i);
      flt(table+16*i,i+0.25);
    }
    const slot=table+16*at;
    switch(change) {
      case '': break;
      case 'value': put(slot,bits); break;
      case 'threshold': put(stack+12,bits); break;
      case 'unsorted': flt(slot,-30); break;
      case 'equal': flt(slot,threshold); break;
      case 'greater': flt(slot,threshold+1); break;
      case 'missing': put(node(at)+8,0); break;
      case 'index': word(obj(at),bits); break;
      case 'zeroTable': put(index,0); break;
      case 'wrapped': put(index,0xfffffff0); word(obj(at),1); break;
      case 'low': case 'high': {
        const p=change==='low'?0xffff:size-12;
        put(p,0); put(p+8,obj(at));
        if(at) put(node(at-1),p); else r[7]=p;
        break;
      }
      case 'alias': r[4]=table+16*(n-1)-12; break;
      case 'badNode': if(at) put(node(at-1),bad); else r[7]=bad; break;
      case 'badObject': put(node(at)+8,bad); break;
      case 'badTable': put(index,bad); break;
      case 'badScore':
        put(index,size-16); flt(size-16,2);
        word(obj(1),0xfffe); word(index+4,0xffff);
        break;
      case 'badStack': r[4]=bad; break;
      default: assert.fail(change);
    }
    return node(0);
  }
  function step(budget) {
    const sp=w.__stack_pointer?.value;
    let reason;
    try {reason=w.run(budget);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
      if(sp!==undefined) w.__stack_pointer.value=sp;
    }
    return {reason,pc:w.pc()>>>0,last:w.last(),stop:w.stop_reason(),flags:w.flags(),
      cpu,hooks,arena,globals,low,high};
  }
  return {init,step,w,r};
}

const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
const counted=typeof trial.w.frontier_count==='function';
const counts=()=>[0,1].map(i=>trial.w.frontier_count(i)>>>0);
if(counted) assert.deepEqual(counts(),[0,0]);
function check(row,cuts,exit=end,trap=false,expected) {
  a.init(row); b.init(row);
  summary.cases++;
  const label=JSON.stringify({row,cuts});
  const before=counted && counts();
  let state;
  for(const [i,n] of cuts.entries()) {
    state=a.step(n);
    const other=b.step(n);
    for(const k of Object.keys(state)) assert.deepEqual(other[k],state[k],label+' '+i+' '+k);
    if(trap && i===cuts.length-1) {
      assert.match(state.reason,/out of bounds/i,label);
      summary.traps++;
    } else {
      assert.equal(state.reason,0,label);
      assert.equal(state.stop,0,label);
    }
    summary.checks++;
  }
  if(!trap) assert.equal(state.pc,exit,label);
  if(counted) {
    const [groups,nodes]=counts().map((v,i)=>(v-before[i])>>>0);
    const budget=cuts.reduce((n,k)=>n+k,0);
    assert.ok(nodes>=groups && !!nodes===!!groups && 5*(groups+nodes)<=budget,label);
    if(expected) assert.deepEqual([groups,nodes],expected,label);
  }
}

// Include budgets just short of a complete batch, plus every possible resume PC.
for(const n of [1,2,3,4,7,16,31,32,33,64,65,129,256]) {
  check({n},[5*n],end,false,[+(n>=2),n-1]);
  const total=5*n;
  for(let i=0;i<=total;i+=n<=33?1:Math.max(1,n-3)) {
    const row={n,offset:i&3,seed:i&255,top:i&7};
    check(row,[i],i===total?end:path[i%5]);
    check(row,[i,total-i]);
  }
}
for(let top=0;top<8;top++) for(const cw of [0x3f,0x23f,0x37f,0xf7f])
  for(const tag of [0,0x95aa,0xffff]) check({top,cw,tag,sw:0xfd2a,seed:1+top},[40]);
for(const row of [{watch:4},{frame:1},{dirty:1}]) check(row,[40],end,false,[0,0]);
// Enough budget to consider two nodes. The second may stop at the ordered
// insertion branch; execute the PUSH/PUSH/CALL block but not its callee.
check({n:2},[9,1],end,false,[0,0]);
for(const change of ['equal','greater']) {
  check({n:2,at:1,change},[10],0x53fe10,false,[0,0]);
  check({n:3,at:2,change},[14],insert,false,[1,1]);
}
for(const bits of [0x7fc01001,0x7f800001,0xff800001]) {
  check({n:2,change:'value',at:1,bits},[10],end,false,[0,0]);
  check({n:2,change:'threshold',bits},[10],end,false,[0,0]);
}
for(const change of ['badNode','badObject']) {
  check({at:1,change},[10],null,true,[0,0]);
  check({at:2,change},[15],null,true,[1,1]);
}
for(const cycle of [0,3,7]) for(const n of [9,10,11,39,40,41,320,321,4096])
  check({cycle},[n],path[n%5]);
for(const offset of [0,1,2,3]) {
  check({offset,change:'alias'},[39],insert);
  for(const at of [0,1,2,5,7]) {
    const base={offset,at},before=5*at;
    for(const change of ['equal','greater']) check({...base,change},[before+4],insert);
    for(const change of ['low','high']) check({...base,change},[before+5]);
    check({...base,change:'unsorted'},[40]);
    check({...base,change:'missing'},[before+1],insert);
    for(const bits of [8,0xffff]) check({...base,change:'index',bits},[before+2],invalid);
    for(const bits of [0,0x80000000,1,0x7fc01234,0x7f800123,0xffc02000,0xff800000])
      check({...base,change:'value',bits},[40]);
    check({...base,change:'value',bits:0x7f800000},[before+4],insert);
    for(const [change,step] of [['badNode',1],['badObject',2]])
      check({...base,change},[before+step],null,true);
  }
}
for(const bits of [0x7fc03000,0x7f800123,0x7f800000]) check({change:'threshold',bits},[40]);
for(const change of ['zeroTable','wrapped']) check({change},[3],invalid);
for(const change of ['badStack','badTable','badScore']) {
  check({change},[change==='badScore'?9:4],null,true);
  check({change},[10],null,true,[0,0]);
}
if(counted) {
  const [groups,skipped]=counts();
  assert.ok(groups>0 && skipped>groups);
  summary.active={groups,skipped};
}

function bench(n) {
  const rounds=15,repeats=Math.ceil(65536/n),times=[[],[]],deltas=[];
  const median=xs=>xs.toSorted((x,y)=>x-y)[Math.floor(xs.length/2)];
  for(let j=-6;j<rounds;j++) {
    for(const i of [j&1,1-(j&1)]) {
      const f=i?b:a,node=f.init({n}),{r,w:{run}}=f;
      let status=0;
      const start=process.threadCpuUsage();
      for(let k=0;k<repeats;k++) {
        r[7]=node; r[8]=head;
        status|=run(5*n);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.deepEqual([status,r[8],r[7],f.w.last()],[0,end,0,path[4]]);
      if(j>=0) times[i].push((user+system)*1000/repeats);
    }
    assert.deepEqual(a.step(0),b.step(0));
    if(j>=0) deltas.push(times[0].at(-1)-times[1].at(-1));
  }
  return {n,repeats,rounds,oldNs:median(times[0]),newNs:median(times[1]),
    savedNs:median(deltas),savedNsPerNode:median(deltas)/n,faster:deltas.filter(x=>x>0).length};
}
if(measure) summary.bench=[4,32,256].map(bench);
console.log(JSON.stringify(summary));
