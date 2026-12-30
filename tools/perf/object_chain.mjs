// Compare a bounded 004d8220 visit in two complete engines, including split budgets.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import * as builds from './reference_build.mjs';

const args=process.argv.slice(2),release=args.includes('--release');
if(release)args.splice(args.indexOf('--release'),1);
const [original,candidate,...extra]=args,self=candidate==='--self';
assert.ok(original && candidate && !extra.length && !args.includes('--release') && !(release && self),
          'expected baseline directory and trial directory [--release], or baseline directory and --self');
const ref=await load(original);
assert.equal(ref.hash,release?builds.listMissLeanEngine:builds.combinedTransformEngine);
const trial=await load(self?original:candidate);
if(release) {
  assert.equal(trial.hash,builds.objectListLeanEngine);
  assert.notEqual(ref.hash,trial.hash);
  assert.deepEqual(Object.keys(ref.w).sort(),Object.keys(trial.w).sort());
  for(const w of [ref.w,trial.w])
    for(const name of ['route_select','route_count','object_select','object_count','object_attempts'])
      assert.equal(w[name],undefined,'unexpected release export '+name);
} else if(!self) {
  assert.equal(trial.hash,'2efa4d6e403809ba20615e6a9aa1018c9f51a0df8ef455c819caa2d6f75cada0');
  assert.equal(typeof trial.w.object_select,'function');
  assert.equal(typeof trial.w.object_count,'function');
}
const base=0x9000000,entry=0x4d8220,sentinel=0x20000,bad=0x60000000;
const caller=0x4c553e,resume=0x4c5548;
const first=0x41fca0,second=0x4ce760;
const summary={baseline:ref.hash,candidate:trial.hash,self,checks:0,
  ...(release?{release:true}:{enabledChecks:0,callerHits:0,unsplitCallerHits:0,hits:0,attempts:0}),
  visits:0,callerVisits:0,eligible:0,traps:0,aliases:0,guestBytes:ref.w.capacity()};

function setup(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,end=w.guest()+w.capacity();
  assert.equal(w.capacity(),1<<30);
  assert.equal(w.regs(),end+88);
  assert.equal(w.cpu_bytes(),424);
  const cpu=Buffer.from(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),56);
  const guest=Buffer.from(mem,w.guest(),w.capacity()),page=guest.subarray(base,base+8192);
  const low=guest.subarray(0xff00,0x10400),high=guest.subarray(guest.length-600);
  const hooks=new Uint32Array(mem,end,20);
  assert.deepEqual(hooks,new Uint32Array(20));
  const put=(p,v)=>guest.writeUInt32LE(v>>>0,p);

  function init({a=0x22,b=0x31,depth=3,offset=0,seed=0,flags=0,bits=0,
                 alias='',edge='',pos='',trap='',watch,dirty=false,frame=false,target=sentinel,
                 virtual1=first,virtual2=second,count=1,active=false,via=false,slot=entry,done=false}) {
    hooks.fill(0);
    w.enter(via?caller:entry);
    page.fill(0);
    low.fill(0);high.fill(0);
    const sp=edge==='stack'?({below:0x1001f,start:0x10020,end:guest.length-4})[pos]:base+7168+offset;
    // One-byte overlap at the low end of the eight stack writes. The
    // adjacent control ends immediately before the very same byte.
    const place=(name,size,normal)=>{
      if(alias===name)return sp-32-size+1;
      if(edge!==name)return normal;
      return {below:0xffff,start:0x10000,end:guest.length-size,adjacent:sp-32-size,right:sp,last:sp-1}[pos];
    };
    const obj=alias==='flags'?sp-40:place('bitmap',79,base+256+offset);
    const form=place('form',5,base+512+offset);
    const vt=alias==='vt1'?sp-32-0x154:place('vt2',360,base+1024+offset);
    const group=place('count',524,base+2048+offset);
    const slots=place('slots',4,base+3072+offset);
    const node=place('node',16,base+3584+offset);
    const ebx=(0x8a27ace1^seed)>>>0,ebp=(0x77aaddcc^seed)>>>0;
    const esi=via?obj:(0x51925701^seed)>>>0,edi=done?0:(0x823a097b^seed)>>>0;
    r.set([0xdeadbeef,obj,0xaabbccdd,ebx,sp,ebp,esi,edi]);
    for(let i=9;i<16;i++)r[i]=(seed>>(i-9))&1;
    // TLS for the set-bit path. Stop before invoking any host service.
    r[55]=base;
    put(base+44,base+64);put(0xb54440,0);put(base+64,base+4096);
    put(sp,target);
    put(obj,trap==='vt'?bad:vt);
    guest[obj+4]=b;
    put(obj+8,flags);
    put(obj+0x1c,trap==='form'?bad:form);
    guest[form+4]=a;
    put(vt+0xfc,sentinel);put(vt+0x154,virtual1);put(vt+0x164,virtual2);
    put(obj+0x3c,trap==='group'?bad:depth?group:0);
    guest.writeUInt16LE(depth>=2?count:0,group+0x20a);
    put(group+0x204,trap==='slots'?bad:slots);
    put(slots,trap==='node'?bad:depth===3?node:0);
    put(node+12,active?base+4608:0);
    guest[obj+0x4e]=bits;
    if(via) {
      // sp denotes the callee ESP. Require CALL to replace the poison
      // word, and MOV ECX,ESI to replace an unrelated initial receiver.
      r[1]=0x77123456;
      r[4]=sp+4;
      put(sp,0x87654321);
      put(vt+0x160,slot);
      target=resume;
    }
    if(active) {put(base+4608,base+4800);put(base+4804,sentinel);}
    if(trap==='sp')r[4]=bad;
    if(trap==='obj')r[1]=bad;
    hooks.set([watch===undefined?0:sp-watch,+(watch!==undefined),+dirty,+frame,
               base,page.length,0xffffffff,0]);
    return {sp,obj,vt,ebx,ebp,esi,edi,target,df:r[15]};
  }
  function run(n) {
    const top=w.__stack_pointer?.value;
    let reason;
    try {reason=w.run(n);}
    catch(error) {
      if(!(error instanceof WebAssembly.RuntimeError))throw error;
      reason=error.message;
      if(top!==undefined)w.__stack_pointer.value=top;
    }
    return {reason,stop:w.stop_reason(),pc:w.pc(),last:w.last(),cpu,page,low,high,hooks};
  }
  function checkCall({sp,obj,vt},slot,key) {
    assert.deepEqual([r[1],r[2],r[4],r[6],r[8],w.last(),guest.readUInt32LE(sp)],
                     [obj,vt,sp,obj,slot,caller,resume],key);
  }
  function checkReturn({sp,obj,ebx,ebp,esi,edi,target,df},key) {
    assert.deepEqual([...r.slice(0,16)],[0,obj,0x20,ebx,sp+4,ebp,esi,edi,target,0,1,0,0,1,1,df],key);
    const stack=Array.from({length:9},(_,i)=>guest.readUInt32LE(sp-32+i*4));
    assert.deepEqual(stack,[obj,ebx,0x41d137,0x15,0x4d832c,ebp,edi,obj,target],key);
    assert.equal(w.last(),0x4d8356,key);
  }
  return {init,run,checkCall,checkReturn,guest};
}
const old=setup(ref.w),fast=setup(trial.w);
const count=()=>self || release?0:trial.w.object_count()>>>0;
const initial=count();
// Four prefix blocks, three for the virtual getter and test, three to
// reach the wrapper, seven for the absent bit and two for the epilogue.
// The two type checks read different objects. Each can add one CMP.
const cost=({a=0x22,b=0x31,depth=3})=>19+depth+(a>0x22)+(b>0x33);

function compare(input,budgets,{eligible=false,trap,pc}={}) {
  const {via=false,slot=entry,done=false}=input;
  const start=+via,end=start+cost(input);
  for(const enabled of release?[1]:[0,1]) {
    // The first eligible visit also verifies that the default is off.
    if(!release && !self && summary.visits)trial.w.object_select(enabled);
    const state=old.init(input);
    fast.init(input);
    let result,paid=0;
    const key=JSON.stringify({input,budgets,enabled});
    for(const [i,n] of budgets.entries()) {
      const before=count();
      result=old.run(n);
      const y=fast.run(n);
      const delta=(count()-before)>>>0;
      for(const k of ['reason','stop','last','pc','hooks'])assert.deepEqual(y[k],result[k],key+' step '+i+' '+k);
      for(const k of ['cpu','page','low','high'])if(!result[k].equals(y[k])) {
        const p=result[k].findIndex((v,j)=>v!==y[k][j]);
        throw Error(key+' step '+i+' '+k+' byte '+p+' expected '+result[k][p]+' got '+y[k][p]);
      }
      const attempt=(!via || slot===entry) && paid<=start && paid+n>start;
      const hit=eligible && attempt && paid+n>=end;
      if(!release) {
        summary.enabledChecks+=enabled;
        assert.equal(delta,+(!self && enabled && hit),key+' step '+i+' hit');
        summary.attempts+=+(enabled && attempt);
        if(via)summary.callerHits+=delta;
        if(via && paid===0)summary.unsplitCallerHits+=delta;
        if(!self)assert.equal(trial.w.object_attempts(),summary.attempts,key+' step '+i+' attempts');
        summary.hits+=delta;
      }
      summary.eligible+=+(enabled && hit);
      summary.checks++;
      if(typeof result.reason==='string') {
        assert.ok(trap && i===budgets.length-1,key);
        assert.match(result.reason,trap,key);
        summary.traps++;
      } else {
        assert.ok(!trap || i<budgets.length-1,key);
        assert.equal(result.reason,result.stop,key);
      }
      paid+=n;
      if(via && paid===1)old.checkCall(state,slot,key);
      if(eligible && paid>=end) {
        if(via && paid>end) {
          assert.equal(result.reason,0,key);
          assert.equal(result.last,resume,key);
          assert.equal(result.pc,done?0x4c554c:0x4c5520,key);
        } else {
          old.checkReturn(state,key);
          assert.equal(result.reason,paid===end?0:1,key);
        }
      }
    }
    if(pc!==undefined)assert.equal(result.pc,pc,key);
    summary.visits++;
    summary.callerVisits+=+via;
    if(input.alias)summary.aliases++;
  }
}

for(const depth of [0,1,2,3])for(const a of [0x22,0x25])for(const b of [0x31,0x34]) {
  const input={depth,a,b,seed:depth*31+7,offset:depth};
  const n=cost(input);
  for(let cut=0;cut<=n;cut++)compare(input,[cut,n-cut],{eligible:true});
  compare(input,[n+1],{eligible:true});
}
for(let seed=0;seed<128;seed++) {
  const input={seed,offset:seed%8,depth:seed%4,flags:(seed*0x491287&~0x820)>>>0,
    a:[0,0x19,0x1b,0x32,0x33,0xff][seed%6],b:[0,0x1a,0x23,0x24,0xff][seed%5],
    count:seed%2?0xffff:0x100,bits:seed&0xdf,target:seed%2?0x4d8356:sentinel};
  compare(input,[cost(input)],{eligible:true});
}
for(const a of [0x1a,0x23,0x24])compare({a},[24],{pc:sentinel});
for(const b of [0x32,0x33])compare({b},[24],{pc:sentinel});
for(const flags of [0x20,0x800,0x820])compare({flags},[24],{pc:sentinel});
for(const bits of [0x20,0xff])compare({bits},[22]);
for(const virtual1 of [sentinel,0x4000000])compare({virtual1},[24],{pc:virtual1});
for(const virtual2 of [sentinel,0x4000000])compare({virtual2},[24],{pc:virtual2});
// Form type 0 shares a zero byte of the return word in both cases.
// The final stack byte overlaps the form only when it begins at sp-1.
for(const pos of ['right','last'])
  compare({edge:'form',pos,a:0},[22],{eligible:pos==='right',pc:sentinel});
compare({active:true},[10],{pc:0x4d829d});
compare({active:true},[24],{pc:sentinel});
for(const alias of ['flags','bitmap','form','vt1','vt2','count','slots','node'])compare({alias},[24]);
for(const edge of ['stack','bitmap','form','vt2','count','slots','node'])
  for(const pos of ['below','start','end','adjacent']) {
    if(edge==='stack' && pos==='adjacent')continue;
    compare({edge,pos},[22],{eligible:pos!=='below',pc:sentinel});
  }
for(const row of [{dirty:true},{frame:true},{watch:0},{dirty:true,frame:true}])compare(row,[24]);
// A full budget enters the inlined target directly. Splitting just after
// CALL instead reaches the outer entry via the ordinary driver.
for(const depth of [0,1,2,3])for(const a of [0x22,0x25])for(const b of [0x31,0x34]) {
  const input={via:true,depth,a,b,seed:depth*39,offset:depth,done:!!(depth&1)};
  const n=1+cost(input);
  for(let cut=0;cut<=n;cut++)compare(input,[cut,n-cut,1],{eligible:true});
  compare(input,[n+1],{eligible:true});
}
for(const slot of [sentinel,0x4000000,ref.w.dynamic_base(),first]) {
  for(const budgets of [[1,1],[2]])compare({via:true,slot},budgets,{pc:slot===first?resume:slot});
}
compare({via:true,flags:0x20},[3],{pc:resume});
compare({via:true,b:0x32},[25],{pc:resume});
for(const fallback of [{alias:'form'},{dirty:true}])
  compare({via:true,...fallback},[23],{pc:resume});
for(const trap of ['form','group','slots','node'])
  compare({via:true,trap},[25],{trap:/out of bounds/});
for(const trap of ['sp','obj','form','vt','group','slots','node'])
  compare({trap},[24],{trap:/out of bounds/});
for(let watch=1;watch<=32;watch++)compare({watch,dirty:true},[24],{trap:/unreachable/});
if(!release)assert.equal((count()-initial)>>>0,summary.hits);
if(!release && !self) {
  assert.equal(trial.w.route_count(),summary.enabledChecks);
  assert.equal(trial.w.object_attempts(),summary.attempts);
}
assert.ok(summary.eligible>0 && summary.traps>0);
assert.ok(old.guest.equals(fast.guest),'final guest memory differs');
console.log(JSON.stringify(summary));
