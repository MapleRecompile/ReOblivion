import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const full=process.argv[3]==='--single';
assert.ok(full?process.argv.length===6:process.argv.length===3||process.argv[3]==='--bench',
  'use small.wasm [--bench] or stack-single --single candidate sha256');
const mod=full?null:new WebAssembly.Module(readFileSync(process.argv[2]));
const head=0x6d64f0,tail=0x6d6552,base=full?0x9000000:0x20000,limit=full?1<<30:12<<20;
const original=full?await load(process.argv[2]):null,candidate=full?await load(process.argv[4]):null;
const counted=!full||typeof candidate.w.setter_select==='function';
if(full){
  assert.equal(original.hash,pins['stack-single']);
  assert.notEqual(candidate.hash,original.hash);
  assert.equal(candidate.hash,process.argv[5]);
  assert.equal(candidate.w.run_prefix,undefined);
  assert.equal(typeof candidate.w.setter_count,counted?'function':'undefined');
}
function instance(w=new WebAssembly.Instance(mod).exports){
  if(full){
    w.initialize_sections();
    w.bind_imports();
    assert.equal(w.capacity(),limit);
    assert.equal(w.guest(),7252800);
  }
  const m=w.memory.buffer;
  const view=(p,n)=>new Uint8Array(m,w.guest()+p,n);
  const cpu=new Uint8Array(m,w.regs(),full?w.cpu_bytes():w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const mem=new DataView(m,w.guest()),dirty=full?[]:new Uint32Array(m,w.dirty(),4);
  const put=(a,v)=>mem.setUint32(a,v,true);
  const data=view(base,0x3200),bounds=view(0xaced00,96),globals=view(0xae70b0,0x120);
  const pages=[data,bounds,globals,view(0xffc0,128),view(limit-64,64)];
  const stack=()=>Array.from({length:8},(_,i)=>mem.getUint32(r[4]-4*(i+1),true));
  function init({pc=head,first=1,end=4,final=8,offset=0,mask=7,watch=0,bad='',same=false}={}){
    if(full) w.enter(pc);else w.reset(watch);
    pages.forEach(v=>v.fill(0xc7));
    cpu.fill(0x5a);
    const self=base+0x1000+offset,vt=base+0x300+offset,sp=base+0x3000+offset;
    r.set([0xbbaa33ff,0xdeadf00d,0x89999999,0x8833ffff,sp,0x99999999,first,0xabcd6666,
      pc,1,0,1,1,0,1,1]);
    put(sp,0x76543210);put(sp+4,first);
    put(0xaced38,end);put(0xaced40,final);
    put(0xae70f8,self);put(self,vt);
    put(vt+0xe0,0x6e0080);put(vt+0xc8,0x6dff70);
    put(self+0xff8,self);put(vt+0x104,0xdeadbeef);
    for(const [j,key] of [1,4,24].entries()){
      const index=mask>>j&1?(same&&j===1?0:[0,4,7][j]):[8,0xffff,0x8000][j];
      mem.setUint16(0xae7180+2*key,index,true);
    }
    for(let i=0;i<18;i++){
      put(self+0xfa0+4*i,0);
      for(const j of [0,4,7]) put(self+0x920+64*i+8*j,+(j!==7));
    }
    const last=(pc===tail?final:end)-1;
    if(bad==='zero') put(self+0xfa0+4*last,0x80000000);
    if(bad==='first') put(self+0xfa0+4*first,7);
    if(bad==='tailMiss') put(self+0xfa0+4*(final-1),1);
    if(bad==='changed') put(self+0x920+64*last+56,0x80);
    if(bad==='mixedKey') mem.setUint16(0xae71b0,4,true);
    if(bad==='target') put(vt+0xe0,0xdead0001);
    if(bad==='target2') put(vt+0xc8,0xdead0002);
    if(bad==='vtable') put(self,0x50000000);
    if(bad==='object') put(0xae70f8,0x50000000);
    if(bad==='stack') r[4]=0x50000000;
    if(bad==='edge') r[4]=limit;
    if(bad==='low'||bad==='bottom') r[4]=0x10000+(pc===tail?16:32)-(bad==='low');
    if(bad==='aliasBound') r[4]=(pc===tail?0xaced40:0xaced38)+4;
    if(bad==='aliasVt') r[4]=vt+0xe4;
    if(bad==='aliasKey') r[4]=0xae71b4;
    if(bad==='aliasSelf') r[4]=0xae70fc;
    if(bad==='aliasInput') r[4]=self+0xfa0+4*last+1;
    if(bad==='aliasDeep') r[4]=self+0x920+64*last+56+32;
  }
  function state(){
    return [w.last(),full?w.stop_reason():w.watch(),dirty.slice(),cpu.slice(),...pages.map(v=>v.slice())];
  }
  let hits=[0,0];
  function run(budget,trial){
    const count=i=>w.setter_count?.(i)??0;
    const before=[count(0),count(1)];
    if(full) w.setter_select?.(trial===1?1:0);
    let status;
    // Trapping guest accesses unwind Wasm before the compiler restores its
    // private stack pointer. Keep independent trap cases from leaking frames.
    const top=w.__stack_pointer?.value;
    try{status=full?w.run(budget):w.probe(1,budget,trial);}
    catch(err){if(!(err instanceof WebAssembly.RuntimeError)) throw err;status=err.message;if(!full) w.__stack_pointer.value=top;}
    hits=before.map((value,i)=>full?count(i)-value:w.hits(i));
    return [status,...state()];
  }
  return {w,r,stack,init,run,state,hits:()=>hits};
}

const ref=instance(original?.w),alt=instance(candidate?.w);
let checks=0,traps=0,rejected=0,hits=[0,0];
const price=mask=>13+3*((mask&1)+((mask>>1)&1)+((mask>>2)&1));
function compare(args,budget,expected,miss=false,trial=1){
  ref.init(args);alt.init(args);
  const msg=JSON.stringify({args,budget,trial});
  if(miss&&!full){
    const before=alt.state();
    assert.equal(alt.w.check(budget),0,msg);
    assert.deepEqual(alt.state(),before,msg);
    rejected++;
  }
  const original=ref.run(budget,0);
  assert.deepEqual(alt.run(budget,trial),original,msg);
  const counts=alt.hits();
  if(expected&&counted) assert.deepEqual(counts,expected,msg);
  hits[0]+=counts[0];hits[1]+=counts[1];
  if(typeof original[0]==='string') traps++;
  checks++;
  return original[0];
}

for(let mask=0;mask<8;mask++) for(let offset=0;offset<4;offset++){
  const first=offset,end=offset+3,final=end+4,args={mask,offset,first,end,final};
  const front=(end-first)*price(mask),total=front+1+4*(final-end);
  for(let n=0;n<=total+1;n++){
    compare(args,n,[+(n>=front),+(n>=total)],n<front);
    if(n<total){
      assert.deepEqual(alt.run(total-n,1),ref.run(total-n,0),JSON.stringify({args,n}));
      checks++;
    }
  }
  compare(args,front,[1,0]);
  const vt=base+0x300+offset;
  assert.deepEqual([...alt.r.slice(0,3)],[end,base+0x1000+offset,mask&4?end-1:vt]);
  assert.deepEqual([...alt.r.slice(8,16)],[0x6d654a,0,1,0,0,1,0,1]);
  assert.deepEqual(alt.stack(),[0,0,24,end-1,0x6d6540,alt.r[3],
    mask?end-1:0xc7c7c7c7,mask?alt.r[7]:0xc7c7c7c7]);
  const deep=alt.stack().slice(4);
  compare(args,total,[1,1]);
  assert.deepEqual(alt.stack(),[0,final-1,0x6d6563,final-1,...deep]);
  assert.equal(alt.r[8],0x6d656d);
  compare({...args,pc:0x6d64e0},total+4,[1,1]); // prologue, both runs, POP/RET
  if(counted) compare(args,total,[0,0],false,2);
  compare({...args,same:true},front,[1,0]);
  compare({...args,bad:'tailMiss'},total,[1,0]);
}

for(const pc of [head,tail]){
  const front=pc===head;
  for(let first=0;first<16;first++) for(let end=first+1;end<=16;end++){
    const budget=(end-first)*(front?22:4);
    const args={pc,first,end,final:end,offset:first%4};
    compare(args,budget-1,[0,0],true);
    compare(args,budget,[+front,+!front]);
  }
  const budget=front?66:28;
  if(!full) for(let watch=1;watch<16;watch++) compare({pc,watch},budget,[0,0],true);
  for(const bad of ['bottom','edge']) compare({pc,bad},budget,[+front,+!front]);
  for(const bad of ['first','zero','target','vtable','object','stack','low','aliasVt','aliasBound',
                    'aliasSelf','aliasInput',...front?['aliasDeep','aliasKey','changed','mixedKey','target2']:[]]){
    for(let n=0;n<=budget;n++){
      const status=compare({pc,bad},n,null,true);
      if(full&&bad==='vtable'&&n===1){
        // The pinned full engine stores both arguments but publishes ESP
        // only after the vtable load. Check this independently at both heads.
        assert.match(status,/out of bounds/);
        assert.equal(alt.r[4],base+0x3000);
        assert.deepEqual(alt.stack().slice(0,3),[0,1,0xc7c7c7c7]);
      }
      if(n===budget&&['vtable','object','stack'].includes(bad)) assert.match(status,/out of bounds/);
    }
  }
  for(const first of [16,17,0xffffffff])
    compare({pc,first,end:16,final:16},front?22:4,[0,0],true);
  compare({pc,end:17,final:17},16*(front?22:4),[0,0],true);
}
compare({pc:0x6d64e0,first:4,end:4,final:8},1+1+16,[0,1]);
console.log({checks,rejected,hits:counted?hits:null,traps,sha:candidate?.hash});
if(process.argv[3]==='--bench'){
  const rounds=16384;
  const med=t=>t.sort((a,b)=>a-b)[t.length>>1];
  for(const [pc,mask,budget,a,b] of [
      [head,0,26,1,0],[head,7,44,1,0],[tail,7,24,0,1],[0x6d64e0,7,72,1,1],
      [head,7,21,0,0]]){
    const times=[[],[]],savings=[];
    for(let k=-6;k<21;k++){
      for(const trial of [k&1,1-(k&1)]){
        alt.init({pc,mask,first:pc===tail?2:0,end:2,final:8});
        const start=performance.now();
        const status=alt.w.probe(rounds,budget,trial);
        const ns=(performance.now()-start)*1e6/rounds;
        assert.equal(status,0);
        assert.equal(alt.w.hits(0),a*rounds*trial);
        assert.equal(alt.w.hits(1),b*rounds*trial);
        if(k>=0) times[trial].push(ns);
      }
      if(k>=0) savings.push(times[0].at(-1)-times[1].at(-1));
    }
    console.log(JSON.stringify({pc:pc.toString(16),mask,budget,base:med(times[0]),fast:med(times[1]),
      savedNs:med(savings),wins:savings.filter(x=>x>0).length}));
  }
}
