import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

// A private pair must expose counters. A pinned single-entry build can
// prove state equivalence, but cannot tell us whether it took the shortcut.
const single=process.argv[4]==='--single';
assert.ok(single ? process.argv.length===6 : [3,4].includes(process.argv.length),
  'use module.wasm or stack-single candidate [--single sha256]');
const pair=Boolean(process.argv[3]);
const mod=pair?null:new WebAssembly.Module(readFileSync(process.argv[2]));
const base=pair?0x9000000:0x20000;
function instance(w=new WebAssembly.Instance(mod).exports){
  if(pair){
    w.initialize_sections();
    w.bind_imports();
  }
  const mem=w.memory.buffer;
  const count=()=>pair?(w.lookup_count?.(0)??0)+(w.lookup_count?.(1)??0):w.fast();
  let delta=0;
  const cpu=new Uint8Array(mem,w.regs(),pair?w.cpu_bytes():w.bytes()),r=new Uint32Array(mem,w.regs(),16);
  const ram=new DataView(mem,w.guest()), dirty=pair?[]:new Uint32Array(mem,w.dirty(),4);
  const data=new Uint8Array(mem,w.guest()+base,16384);
  const tables=new Uint8Array(mem,w.guest()+0xae7150,256);
  const capacity=pair?w.capacity():12<<20;
  let extra=[];
  function init({n,mask,offset=0,watch=0,bad='',slot=3,edge='',valueBits=0}){
    extra=[];
    if(pair) w.enter(n===5?0x6d8160:0x6d8100);
    else {
      w.reset(watch);
      cpu.fill(0x5a);
    }
    data.fill(0);
    tables.fill(0);
    const five=n===5,table=base+512+offset,self=base+1024+offset;
    const put=(a,v)=>ram.setUint32(a,v,true);
    const p=base+offset, values=p+256,sp=p+14336;
    r.set([0x88223344,0,0,slot,sp,p,0,values,five?0x6d8160:0x6d8100]);
    put(0xae71d4,self);
    put(self,table);
    put(table+(five?0xd0:0xc8),bad==='target'?0xdeadbeef:five?0x6e03f0:0x6dff70);
    for(let i=0;i<n;i++){
      const key=n-i-1,value=(0x8833aa87+i*0x10001)>>>0;
      const address=self+(five?0xd20:0x920)+8*(n*slot+i);
      data[offset+(five?0xa4:0x5c)+i]=mask>>i&1;
      if(five) put(0xae716c+4*i,key);
      else ram.setUint16(0xae71c4+2*i,key,true);
      ram.setUint16((five?0xae7150:0xae7180)+2*key,bad==='index'&&i===n-1?n:i,true);
      put(values+(five?0x24:0x30)+4*i,value);
      put(address,bad==='miss'&&i===n-1?0:value);
      if(bad==='alias'&&i===n-1) r[4]=address+32;
    }
    if(edge){
      // Rebuild selected lanes with exact guest u32 address wrap and
      // distinct canaries in every byte the final stack image must replace.
      const view=(a,size)=>new Uint8Array(mem,w.guest()+a,size);
      r.set([1,0,1,1,0,1,1],9); // opposite arithmetic flags and DF set
      if(edge==='slotWrap') r[3]=slot+0x20000000;
      if(edge==='negative') r[3]=0xffffffff;
      const delta=((five?0xd20:0x920)+8*n*r[3])>>>0;
      const first=(self+delta)>>>0;
      const input=five?0x24:0x30;
      if(edge==='futureValue') r[7]=first-input-4;
      if(edge==='sameValue') r[7]=first-input;
      const arg=r[7]+input;
      const external=view(first,8*n);
      extra.push(external);
      external.fill(0x93);
      for(let i=0;i<n;i++){
        // Same index for all calls, including the maximal unsigned key.
        let k=edge==='maxKey'?65535:0;
        if(edge==='keyWrap') k=0x80000000;
        if(five) put(0xae716c+4*i,k);
        else ram.setUint16(0xae71c4+2*i,k,true);
        const keyAddr=((five?0xae7150:0xae7180)+2*k)>>>0;
        ram.setUint16(keyAddr,0,true);
        if(edge==='maxKey' && !i) extra.push(view(keyAddr,2));
        put(arg+4*i,valueBits);
        data[offset+(five?0xa4:0x5c)+i]=(mask>>i&1)?(i&1?0x80:255):0;
      }
      put(first,valueBits);
      if(edge==='bottom') r[4]=0x10020;
      if(edge==='low') r[4]=0x1001f;
      if(edge==='top') r[4]=capacity;
      if(edge==='before') r[4]=first;
      if(edge==='after') r[4]=first+36;
      if(edge==='overlap') r[4]=first+1; // PUSH 0 touches one byte of object.
      const stack=view(r[4]-32,32);
      if(edge!=='overlap') stack.fill(0xc7);
      extra.push(stack);
    }
    if(bad==='trap') r[3]=pair?0x3000000:0x100000;
    if(bad==='vtable') put(self,0x50000000);
    if(bad==='stack') r[4]=0x50000000;
    if(bad==='inputs') r[4]=values+64;
    if(bad==='wrap') r[5]=0xfffffffe;
    if(bad==='alternate'){
      data[offset+(five?0xa4:0x5c)]=0;
      data[offset+(five?0x80:0x2c)]=1;
    }
  }
  function run(budget,trial){
    let status;
    const before=count();
    try{status=pair?(trial&&!single?w.run_prefix:w.run)(budget):w.probe(1,budget,+trial);}
    catch(e){
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      status=e.message;
    }
    delta=pair?count()-before:count();
    return [status,w.last(),pair?w.stop_reason():w.watch(),dirty.slice(),cpu.slice(),data.slice(),tables.slice(),...extra.map(v=>v.slice())];
  }
  // DataView is required even for the stack, since ESP may be unaligned.
  const stack=()=>Array.from({length:8},(_,i)=>ram.getUint32(r[4]-4*(i+1),true));
  return {init,run,w,r,stack,fast:()=>delta};
}
const original=pair?await load(process.argv[2]):null;
const candidate=pair?await load(process.argv[3]):null;
if(pair){
  assert.equal(original.hash,pins['stack-single']);
  assert.notEqual(candidate.hash,original.hash);
  if(single){
    assert.equal(candidate.hash,process.argv[5]);
    assert.equal(candidate.w.run_prefix,undefined);
    if(candidate.w.lookup_count!==undefined){
      assert.equal(typeof candidate.w.lookup_count,'function');
      assert.equal(typeof candidate.w.lookup_select,'function');
      candidate.w.lookup_select(1);
    }else assert.equal(candidate.w.lookup_select,undefined);
  }else{
    assert.equal(typeof candidate.w.run_prefix,'function');
    assert.equal(typeof candidate.w.lookup_count,'function');
  }
}
const counted=!single||Boolean(candidate.w.lookup_count);
const ref=instance(original?.w),alt=instance(candidate?.w);
let checks=0,traps=0,hits=0;
function compare(args,budget,hit){
  ref.init(args);
  alt.init(args);
  const want=ref.run(budget,false);
  assert.deepEqual(alt.run(budget,true),want,JSON.stringify({args,budget}));
  if(counted) assert.equal(alt.fast(),+hit,JSON.stringify({args,budget}));
  if(typeof want[0]==='string') traps++;
  hits+=alt.fast();
  checks++;
  return want[0];
}
const cost=(n,mask)=>3*n+mask.toString(2).replaceAll('0','').length*(n===5?5:6);
for(const n of [5,8]){
  const all=(1<<n)-1;
  for(let mask=0;mask<=all;mask++){
    const budget=cost(n,mask);
    if(!mask){
      compare({n,mask},budget,false);
      assert.deepEqual(alt.stack(),Array(8).fill(0));
      // Five-lane skips leave the extracted hot set at 0x6d8170.
      if(n===8 || pair){
        assert.equal(alt.r[0],0x88223300);
        assert.equal(alt.r[8],n===5?0x6d81a0:0x6d813b);
        assert.deepEqual([...alt.r.slice(9,15)],[0,1,0,0,1,0]);
      }
      continue;
    }
    if(n===5 && mask!==all){
      compare({n,mask,offset:mask%4},budget,false);
      continue;
    }
    compare({n,mask,offset:mask%4},budget,true);
    assert.equal(alt.r[8],n===5?0x6d81a0:0x6d813b);
  }
  for(const mask of new Set(n===5?[all]:[all,31,5])) for(let offset=0;offset<4;offset++){
    const budget=cost(n,mask);
    for(let i=0;i<=budget+1;i++){
      compare({n,mask,offset},i,i>=budget);
      if(i<budget){
        assert.deepEqual(alt.run(budget-i,true),ref.run(budget-i,false));
        checks++;
      }
    }
  }
  if(!pair) for(let watch=1;watch<=7;watch++) compare({n,mask:all,watch},cost(n,all),false);
  for(const bad of ['trap','vtable','stack','miss','target','index','alias','inputs','wrap','alternate']){
    for(let i=0;i<=cost(n,all);i++){
      const out=compare({n,mask:all,bad},i,false);
      if(['trap','vtable','stack'].includes(bad)&&i===cost(n,all)) assert.match(out,/out of bounds/);
    }
  }
}
// Additional boundary and alias checks. Equal object values can alias
// later arguments. Only the callee's private stack range must be disjoint.
let focused=0;
for(const n of [5,8]){
  const all=(1<<n)-1;
  const edges=['reuse','sameValue','futureValue','maxKey','maxSlot','bottom','top','before','after',
               'low','overlap','negative','slotWrap'];
  if(n===5) edges.push('keyWrap');
  for(const edge of edges) for(const mask of n===5?[all]:[all,0x15,0x80]){
    const hit=!['low','overlap','negative','slotWrap','keyWrap'].includes(edge);
    const budget=cost(n,mask);
    for(const [offset,valueBits] of [0,0xffffffff,0x80000000,0xff].entries()){
      if(edge==='overlap' && valueBits%256) continue;
      const args={n,mask,offset,edge,valueBits,slot:edge==='maxSlot'?0xffff:3};
      compare(args,budget-1,false);
      const status=compare(args,budget,hit);
      assert.equal(status,0,JSON.stringify(args));
      const r=alt.r;
      assert.equal(r[8],n===5?0x6d81a0:0x6d813b,JSON.stringify(args));
      assert.deepEqual([...r.slice(9,16)],[0,1,0,0,1,0,1]);
      if(n===8) assert.equal(r[0],(valueBits&0xffffff00)>>>0);
      else assert.equal(r[2],valueBits);
      const last=31-Math.clz32(mask),edi=r[7]-4*(n-last);
      const key=edge==='maxKey'?0xffff:edge==='keyWrap'?0x80000000:0;
      const saved=n===5?[edi,r[3],last]:[r[3],last,edi];
      assert.deepEqual(alt.stack(),[0,valueBits,key,r[3],n===5?0x6d8197:0x6d8132,...saved]);
      focused+=2;
    }
  }
}
console.log({checks,focused,hits:counted?hits:null,traps,hash:candidate?.hash});
if(pair) process.exit(0);
const rounds=16384;
function median(a){return a.sort((x,y)=>x-y)[a.length>>1];}
for(const [n,mask] of [[8,31],[8,255],[5,31]]){
  const args={n,mask},budget=cost(n,mask),t=[[],[]],diff=[];
  // Same instance and original dispatcher. Switch sides every pair.
  for(let j=-6;j<21;j++){
    for(const trial of [j&1,1-(j&1)]){
      alt.init(args);
      const start=performance.now();
      const status=alt.w.probe(rounds,budget,trial);
      const ns=(performance.now()-start)*1e6/rounds;
      assert.equal(status,0);
      assert.equal(alt.w.fast(),trial*rounds);
      if(j>=0) t[trial].push(ns);
    }
    if(j>=0) diff.push(t[0].at(-1)-t[1].at(-1));
  }
  console.log({n,mask,budget,base:median(t[0]),batch:median(t[1]),savedNs:median(diff),wins:diff.filter(x=>x>0).length});
}
