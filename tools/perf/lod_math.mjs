// node tools/perf/lod_math.mjs [--self] [--bench | --release] [baseline-dir [control-dir]]
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const release=process.argv.slice(2).includes('--release');
const args=process.argv.slice(2).filter(x=>x!=='--release'),self=args.includes('--self'),bench=args.includes('--bench');
const dirs=args.filter(x=>!['--self','--bench'].includes(x));
assert.ok(dirs.length<=(self?1:2) && dirs.every(x=>!x.startsWith('--')));
const [baseline='build/fps-cold-spike/candidate',candidate='build/fps-lod-math/candidate']=dirs;
const ref=await load(baseline),trial=await load(self?baseline:candidate);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
const {lod_math_select:select,lod_math_count:count}=trial.w;
assert.ok(!(self && release));
if(!self) {
  assert.notEqual(ref.hash,trial.hash);
  if(release) {
    assert.ok(!bench && count===undefined && select===undefined,'expected uninstrumented engine');
  } else {
    assert.equal(typeof select,'function','build the candidate with --control');
    assert.equal(typeof count,'function');
  }
}
const summary={...(release?{release:true}:{}),baseline:ref.hash,candidate:trial.hash,self,cases:0,checks:0,traps:0};
const entry=0x4990b4,parent=0x499080,far=0x4991cf,near=0x4991ed;
const base=0x9230000,obj=base+128,target=base+1024,arg=base+2048,stack=base+3072;
const globals=[0xad9bcc,0xab3688,0xa60f94],bad=0x50000000;
function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,guest=w.guest(),end=guest+w.capacity();
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  const cpu=new Uint8Array(mem,w.regs(),424),r=new Uint32Array(mem,w.regs(),16);
  const c=new DataView(mem,w.regs(),424),hooks=new Uint32Array(mem,end,20);
  const last=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const g=new DataView(mem,guest,w.capacity()),view=(p,n)=>new Uint8Array(mem,guest+p,n);
  const data=view(base,4096),constants=globals.map(p=>view(p-64,128));
  const put=(p,v)=>g.setUint32(p,v,true);
  function init({fromParent=false,offset=0,sp=stack+offset,kind=8,radius=1,threshold=1,
                 top=0,cw=0x37f,sw=0x4200,tag=0xffff,df=0,raw=[],edge,watch,dirty,trace}) {
    hooks.fill(0);
    w.enter(fromParent?parent:entry);
    last[0]=0x12345678;
    stop[0]=2;
    data.fill(0x47);
    constants.forEach(v=>v.fill(0));
    const a=obj+offset,b=edge==='same'?a:target+offset;
    const inputs=[a+0x170,a+0x174,a+0x178,b+0x170,b+0x174,b+0x178,
      a+0x114,b+0x274,a+0x288,...globals];
    [4,6,3,1,2,3,radius,6,threshold,2,3,0].forEach((v,i)=>{
      if(raw[i]===undefined) g.setFloat32(inputs[i],v,true);
      else put(inputs[i],raw[i]);
    });
    g.setUint8(a+0x290,kind);
    g.setUint8(0xab332b,1);
    put(arg+12,b);
    if(fromParent) put(sp+48,arg);
    r.set([b,a,0x11223344,0xdecade00,sp+(fromParent?44:0),arg,a,0x87654321]);
    r.set([1,0,1,0,1,1,df],9);
    // Seed every physical slot, including the stale integer payloads of popped values.
    for(let i=0;i<8;i++) {
      c.setFloat64(72+i*8,i-3.25,true);
      c.setBigUint64(136+i*8,0xfedcba9876543210n+BigInt(i),true);
      cpu[200+i]=i&1;
    }
    c.setUint32(208,top,true);
    c.setUint16(212,cw,true);
    c.setUint16(214,sw,true);
    c.setUint16(216,tag,true);
    c.setUint32(220,base+64,true);
    if(edge==='badA') r[6]=bad;
    if(edge==='badB') r[0]=bad;
    if(edge==='badStack') r[4]=bad;
    hooks.set([watch??0,+(watch!==undefined),+!!dirty,+!!trace,base,data.length,0xffffffff,0]);
  }
  function run(n) {
    let status;
    const saved=w.__stack_pointer?.value;
    try {status=w.run(n);}
    catch(error) {
      if(!(error instanceof WebAssembly.RuntimeError)) throw error;
      status=error.message;
      if(saved!==undefined) w.__stack_pointer.value=saved;
    }
    return {status,last:w.last(),stop:w.stop_reason(),pc:w.pc(),cpu,hooks,data,constants};
  }
  return {init,run,r,w};
}
const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
function equal(actual,expected,label) {
  for(const k of Object.keys(expected)) assert.deepEqual(actual[k],expected[k],label+' '+k);
}
function check(config,budgets,{hit,exit,trap,disabled=false}={}) {
  // For arbitrary input bits, discover whether the clamp costs an extra block.
  // Then replay from scratch so the candidate still has the whole budget.
  if(!budgets) {
    a.init(config);
    budgets=[a.run(5).pc===0x4991a6?6:5];
  }
  const label=JSON.stringify({config,budgets});
  a.init(config);
  b.init(config);
  const h=count?.(0),m=count?.(1);
  let result;
  for(const n of budgets) {
    result=a.run(n);
    equal(b.run(n),result,label+' budget '+n);
    if(trap) {
      assert.match(result.status,trap,label);
      summary.traps++;
    } else {
      assert.equal(result.status,0,label);
      assert.equal(result.stop,0,label);
    }
    summary.checks++;
  }
  if(!self && !release) {
    const hits=count(0)-h,misses=count(1)-m;
    if(hit!==undefined) assert.equal(hits,+hit,label+' hits');
    if(disabled) assert.equal(hits+misses,0,label);
    else if(!config.watch && !config.dirty && !config.trace) assert.equal(hits+misses,1,label);
  }
  if(exit!==undefined) assert.equal(result.pc,exit,label);
  if([near,far].includes(result.pc)) assert.equal(result.last,0x4991a6,label);
  summary.cases++;
}
select?.(0);
check({},[5],{hit:false,disabled:true,exit:far});
select?.(1);
for(const fromParent of [false,true]) for(const radius of [1,5,8]) {
  const budget=5+(radius>5)+fromParent,exit=radius===1?far:near;
  const config={fromParent,radius};
  for(let cut=0;cut<=budget;cut++)
    check(config,[cut,budget-cut],{hit:cut<=+fromParent || cut===budget,exit});
  check(config,[budget+1],{hit:true});
}
for(let kind=0;kind<256;kind++) {
  const alternate=kind>=2 && kind<=7;
  check({kind},[5],{hit:!alternate,exit:alternate?undefined:far});
}
let seed=0x4990b4;
const next=()=>seed=(Math.imul(1664525,seed)+1013904223)>>>0;
const special=[0,0x80000000,1,0x80000001,0x7fffff,0x800000,0x7f7fffff,0xff7fffff,
  0x7f800000,0xff800000,0x7fc12345,0xffc12345,0x7f800001,0xff800001];
for(let mode=0;mode<16;mode++) for(let top=0;top<8;top++) {
  const config={top,cw:0x7f|(mode<<8),sw:next()&65535,tag:next()&65535,df:top&1,offset:top%4};
  for(const radius of [1,8]) for(const threshold of [1,16,17])
    check({...config,radius,threshold},[radius===1?5:6],
      {hit:true,exit:radius===1 && threshold<16?far:near});
  for(const x of special) {
    const raw=[];
    raw[(mode*8+top)%12]=x;
    check({...config,raw});
  }
  for(let i=0;i<16;i++) check({...config,raw:Array.from({length:12},next)});
}
// Mix exceptional operands so a change in NaN selection remains observable.
for(const x of special) for(const y of special) {
  check({raw:[4,6,3,1,2,3,x,y,0,0x3f800000,0x3f800000,0]});
  check({raw:[0,0,0,0,0,0,0,0x3f800000,0,x,y,0]});
}
// A short budget must restore status bits even after inexact arithmetic.
for(let mode=0;mode<16;mode++)
  check({cw:0x7f|(mode<<8),radius:100,sw:0,raw:[0x3eaaaaab,0x3f800001]},[5,1],
    {hit:false,exit:near});
for(const p of [obj+0x114,obj+0x170,obj+0x288,obj+0x290,target+0x170,target+0x274,...globals])
  for(const offset of [12,15,16,20,48,49]) check({sp:p-offset},undefined,{hit:false});
check({edge:'same'});
for(const config of [{watch:base},{watch:stack+12},{dirty:true},{trace:true}])
  check(config,[5],{hit:false,exit:far});
for(const watch of [stack+48,stack+51]) check({watch,dirty:true},[5],{hit:false,trap:/unreachable/});
for(const edge of ['badA','badB','badStack']) check({edge},[5],{hit:false,trap:/out of bounds/});
summary.hits=count?.(0);
summary.fallbacks=count?.(1);

function median(values) {
  const sorted=values.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i-1]+sorted[i])/2;
}
function time(radius) {
  const budget=radius===1?5:6,iterations=65536,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,w:{run}}=f;
      f.init({radius});
      const h=count?.(0),m=count?.(1);
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<iterations;i++) {
        r[0]=target;
        r[8]=entry;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],radius===1?far:near);
      if(!self && !release) {
        assert.equal(count(0)-h,side*iterations);
        assert.equal(count(1),m);
      }
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {radius,budget,iterations,rounds,
    baselineNs:median(pairs.map(r=>r[0])),candidateNs:median(pairs.map(r=>r[1])),
    savedNs:median(pairs.map(([x,y])=>x-y)),fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(bench) summary.threadCpuPerCall=[1,8].map(time);
console.log(JSON.stringify(summary));
