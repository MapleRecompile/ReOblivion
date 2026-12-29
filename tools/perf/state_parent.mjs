// node tools/perf/state_parent.mjs [--bench | --release] [baseline-dir [control-dir]]
// Enter the translated wrapper and stop just after its final key-11 lookup.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const release=process.argv.slice(2).includes('--release');
const args=process.argv.slice(2).filter(x=>x!=='--release'),bench=args.includes('--bench');
const dirs=args.filter(s=>s!=='--bench');
assert.ok(dirs.length<=2 && dirs.every(s=>!s.startsWith('--')));
const [baseline='build/fps-cold-spike/candidate',candidate='build/fps-state-parent/candidate']=dirs;
const ref=await load(baseline),trial=await load(candidate);
assert.equal(ref.hash,'da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9');
assert.notEqual(ref.hash,trial.hash);
const {state_parent_select:select,state_parent_count:count}=trial.w;
if(release) {
  assert.ok(!bench && count===undefined && select===undefined,'expected uninstrumented engine');
} else {
  assert.equal(typeof select,'function','build the candidate with --control');
  assert.equal(typeof count,'function');
}
const summary={...(release?{release:true}:{}),baseline:ref.hash,candidate:trial.hash,cases:0,checks:0,traps:0};
const entry=0x6d7230,exit=0x6d7058,base=0x9230000,stack=base+12288;
const capacity=0x40000000,bad=0x50000000;
const cost=mask=>85+6*mask.toString(2).replaceAll('0','').length;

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
  const view=(p,n)=>bytes.subarray(p,p+n);
  const data=view(base,16384),globals=view(0xae70e0,256),limit=view(0xaced38,4);
  const put=(p,x)=>g.setUint32(p,x,true),word=(p,x)=>g.setUint16(p,x,true);
  let eight,five,frame,keys;
  function init({mask=31,slot=3,offset=0,df=0,ax=8,watch,dirty=false,trace=false,
                 esp=stack+offset,edge='',value=0x8833aa87,same=false}) {
    hooks.fill(0);
    w.enter(entry);
    previous[0]=0x6c46be;
    stop[0]=2;
    data.fill(0);
    globals.fill(0);
    const t=base+256+offset,p=t+256,vt=p+512,self=vt+1024;
    const last=same?self:vt+512,lastVt=same?vt:vt+256;
    const first8=self+0x920+64*slot,first5=self+0xd20+40*slot;
    eight=view(first8,64);
    five=view(first5,40);
    eight.fill(0x93);
    five.fill(0xa7);
    keys=view(0xae7150+2*0xffff,52);
    keys.fill(0);
    if(edge==='array') esp=first8+1;
    if(edge==='values') esp=p+0xa9;
    if(edge==='object') esp=t+80;
    if(edge==='globals') esp=0xae7160;
    frame=view(esp-96,112);
    frame.fill(0xc7);
    r.set([0xdeadbeef,t,0x12345678,0xabcdef01,esp,0x81020304,0x76543210,0xfedcba98]);
    r.set([1,0,1,1,0,1,df],9);
    put(t,slot);
    put(t+4,0);
    put(t+12,p);
    put(0xaced38,edge==='limit'?slot:slot+1);
    put(0xae71d4,self);
    put(0xae70f8,last);
    put(self,vt);
    put(last,lastVt);
    put(vt+0xc8,edge==='target8'?bad:0x6dff70);
    put(vt+0xd0,edge==='target5'?bad:0x6e03f0);
    put(lastVt+0xc8,edge==='lastTarget'?bad:0x6dff70);
    word(0xae7196,ax);
    for(const n of [8,5]) for(let i=0;i<n;i++) {
      const primary=n===8,tail=i===n-1;
      const active=primary?mask>>i&1:!(tail && edge==='inactive');
      const key=tail && edge==='maxKey'?65535:n-i-1;
      const v=(value+i*0x10001)>>>0;
      g.setUint8(p+(primary?0x5c:0xa4)+i,active?(i&1?0x80:255):0);
      if(primary) word(0xae71c4+2*i,key);
      else put(0xae716c+4*i,tail && edge==='wrap'?key+0x80000000:key);
      word((primary?0xae7180:0xae7150)+2*key,tail && edge==='index'+n?n:i);
      put(p+(primary?0x3c:0x90)+4*i,v);
      put((primary?first8:first5)+8*i,tail && edge==='miss'+n?v^1:v);
    }
    if(edge==='alternate') g.setUint8(p+0x2c,1);
    if(edge==='badBase') put(t+12,bad);
    if(edge==='badTable') put(self,bad);
    if(edge==='badLast') put(0xae70f8,bad);
    if(edge==='badStack') r[4]=bad;
    hooks.set([watch??0xabababab,+(watch!==undefined),+dirty,+trace,
      base,data.length,0xffffffff,0]);
    return {t,p,last,lastVt,esp};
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
    return {reason,last:w.last(),stop:w.stop_reason(),pc:w.pc(),cpu,hooks,
      data,globals,limit,eight,five,frame,keys};
  }
  return {w,r,g,init,run};
}
const a=fixture(ref.w),b=fixture(trial.w);
assert.notEqual(a.r.buffer,b.r.buffer);
function equal(actual,expected,label) {
  for(const key of Object.keys(expected)) assert.deepEqual(actual[key],expected[key],label+' '+key);
}
function check(config,budgets,{hit=false,disabled=false,trap,normal=true,finish=false}={}) {
  const label=JSON.stringify({config,budgets});
  const {t,last,lastVt,esp}=a.init(config);
  b.init(config);
  const h=count?.(0),m=count?.(1);
  let result;
  for(const [i,budget] of budgets.entries()) {
    result=a.run(budget);
    equal(b.run(budget),result,label+' step '+i);
    if(trap) assert.match(result.reason,trap,label);
    if(typeof result.reason==='string') summary.traps++;
    if(normal && !trap) {
      assert.equal(result.reason,0,label);
      assert.equal(result.stop,0,label);
    }
    summary.checks++;
  }
  if(!release) assert.equal(count(0)-h,+hit,label+' hits');
  if(!release) assert.equal(count(1)-m,+(!disabled && !hit),label+' fallbacks');
  if(finish) {
    assert.equal(result.pc,exit,label);
    assert.equal(result.last,0x6dffc3,label);
    // The final lookup loads AX only. A wide slot takes the original
    // fallback and preserves its high word in EAX.
    const eax=(((config.slot??3)&0xffff0000)|(config.ax??8))>>>0;
    assert.deepEqual([...a.r.slice(0,8)],[eax,last,lastVt,0xabcdef01,
      esp-28,0x81020304,t,0xfedcba98],label);
    assert.equal(a.r[15],config.df??0,label);
  }
  summary.cases++;
}
select?.(0);
check({},[115],{disabled:true,finish:true});
select?.(1);
for(let mask=0;mask<256;mask++) {
  const config={mask,offset:mask%4,df:mask&1,same:!!(mask&2)};
  const budget=cost(mask);
  check(config,[budget-1,1],{finish:true});
  check(config,[budget],{hit:true,finish:true});
  check(config,[budget+1],{hit:true});
}
for(const mask of [0,1,31,0xaa,255]) for(const offset of [0,1,2,3]) {
  const budget=cost(mask),value=[0,0xff,0x80000000,0xffffffff][offset];
  for(let cut=0;cut<=budget;cut++)
    check({mask,offset,value},[cut,budget-cut],{hit:!cut || cut===budget,finish:true});
}
for(const ax of [8,9,15,16,0x7fff,0x8000,0x8007,0x8008,0xffff])
  for(const slot of [0,1,65535])
    check({ax,slot,mask:255,edge:'maxKey'},[133],{hit:true,finish:true});
for(const esp of [0x10050,capacity,base+256,base+256+16+80])
  check({esp},[115],{hit:true,finish:true});
for(const config of [{watch:base},{dirty:true},{trace:true},
                     {slot:65536},{edge:'wrap'}])
  check(config,[115],{finish:true});
for(const depth of [4,12,32,52,80])
  check({watch:stack-depth,dirty:true},[115],{trap:/unreachable/});
for(const edge of ['badStack','badBase','badTable','badLast'])
  check({edge},[115],{trap:/out of bounds/});
// These branch away from the measured path. Compare exact baseline stops,
// including traps caused by overwritten arguments or unmapped virtual calls.
for(const edge of ['index8','index5','miss8','miss5','target8','target5','lastTarget',
                   'array','values','object','globals','limit','inactive','alternate']) {
  const mask=edge==='alternate'?254:255;
  check({edge,mask},[cost(mask)],{normal:false});
}
check({ax:7},[115],{normal:false});
check({esp:0x1004f},[115],{normal:false});
summary.hits=count?.(0);
summary.fallbacks=count?.(1);

function median(values) {
  const sorted=values.toSorted((x,y)=>x-y),i=sorted.length>>1;
  return (sorted[i-1]+sorted[i])/2;
}
function time(mask) {
  const budget=cost(mask),iterations=16384,rounds=12,pairs=[];
  for(let round=-6;round<rounds;round++) {
    const times=[];
    for(const side of (round%2?[1,0]:[0,1])) {
      const f=side?b:a,{r,w:{run}}=f;
      const {t}=f.init({mask});
      const h=count?.(0),m=count?.(1);
      let status=0;
      const start=process.threadCpuUsage();
      for(let i=0;i<iterations;i++) {
        r[1]=t;
        r[4]=stack;
        r[6]=0x76543210;
        r[8]=entry;
        status|=run(budget);
      }
      const {user,system}=process.threadCpuUsage(start);
      assert.equal(status,0);
      assert.equal(r[8],exit);
      assert.equal(count(0)-h,side*iterations);
      assert.equal(count(1),m);
      times[side]=(user+system)*1000/iterations;
    }
    equal(b.run(0),a.run(0),'after timing');
    if(round>=0) pairs.push(times);
  }
  return {mask,budget,iterations,rounds,
    baselineNs:median(pairs.map(r=>r[0])),candidateNs:median(pairs.map(r=>r[1])),
    savedNs:median(pairs.map(([x,y])=>x-y)),fasterPairs:pairs.filter(([x,y])=>y<x).length};
}
if(bench) summary.threadCpuPerCall=[0,31,255].map(time);
console.log(JSON.stringify(summary));
