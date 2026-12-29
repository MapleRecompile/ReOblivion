// Differential checks for the private 934463 -> 934463 scan fixture.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000,array=base+128,stack=base+2048,iat=0x9eb078;
const obj=i=>base+512+20*i;
function instance() {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const guest=new DataView(m,w.guest()),dirty=new Uint32Array(m,w.dirty(),4);
  const put=(p,v)=>guest.setUint32(p,v,true),get=p=>guest.getUint32(p,true);
  const pages=[new Uint8Array(m,w.guest()+base,4096),new Uint8Array(m,w.guest()+iat-64,128)];
  function init({n=1,leadingActive=0,mask=0,offset=0,bad='',pos=0}={}){
    w.reset(mask);cpu.fill(0x5a);pages.forEach(p=>p.fill(0xc7));
    const sp=stack+offset;
    r.set([3,0x44,0x29,base,sp,array,obj(0),pos,0x934463,1,0,1,0,0,1,0]);
    put(iat,0xce0010);put(iat+4,0xce0020);
    put(base+16,array+offset);put(sp+16,0);put(sp+20,n+1);
    for(let i=0;i<=n;i++){
      put(array+offset+4*i,obj(i));put(obj(i)+4,3);
      guest.setUint8(obj(i)+8,+(i<leadingActive));
    }
    if(bad==='active') guest.setUint8(obj(0)+8,1);
    if(bad==='reorder') guest.setUint8(obj(1)+8,1);
    if(bad==='release') put(obj(0)+4,1);
    if(bad==='wrap') put(obj(1)+4,0xffffffff);
    if(bad==='zero') put(obj(0)+4,0);
    if(bad==='dec') put(iat+4,0xce0030);
    if(bad==='inc') put(iat,0xce0040);
    if(bad==='posMax') r[7]=0xffffffff;
    if(bad==='indexWrap') put(sp+16,0xffffffff);
    if(bad==='sameCount') {put(array+offset+4,obj(0)+4);put(obj(0)+8,0xfffffffe);}
    if(bad==='slotCount') put(array+offset+4,array);
    if(bad==='aliasBase') r[3]=sp;
    if(bad==='nextBase') put(array+offset+4,base+12);
    if(bad==='badAfterPair') put(array+offset+8,0x50000000);
    if(bad==='stack') r[4]=0x50000000;
    if(bad==='old') r[6]=0x50000000;
    if(bad==='list') put(base+16,0x50000000);
    if(bad==='aliasStack') r[6]=sp-8;
    if(bad==='aliasList') put(base+16,sp+12);
    if(bad==='aliasSlot') {put(base+16,obj(0));put(obj(0)+4,obj(1));}
    if(bad==='aliasIat') r[6]=iat;
    if(bad==='slotIat') put(array+offset+4,iat-4);
    if(bad==='slotStack') put(array+offset+4,sp-8);
    if(bad==='same') put(array+offset+4,obj(0));
    if(bad==='null') put(array+offset+4,0);
    if(bad==='next') put(array+offset+4,0x50000000);
    if(bad==='end') put(sp+20,1);
    if(bad==='split') put(array+offset+4,obj(1)+2);
  }
  function run(budget,limit,trial){
    const top=w.__stack_pointer.value;
    let status;
    try{status=w.probe(1,budget,limit,trial);}
    catch(err){
      if(!(err instanceof WebAssembly.RuntimeError)) throw err;
      status=err.message;w.__stack_pointer.value=top;
    }
    return [status,w.last(),w.watch(),dirty.slice(),cpu.slice(),
      Array.from({length:5},(_,i)=>w.stats(i)),...pages.map(p=>p.slice())];
  }
  return {init,w,run,get,r};
}

const old=instance(),fast=instance();
let checks=0,hits=0,traps=0;
function compare(args,budget,limit,expected){
  old.init(args);fast.init(args);
  const a=old.run(budget,limit,0),b=fast.run(budget,limit,1);
  const key=JSON.stringify({args,budget,limit});
  assert.deepEqual(b,a,key);
  if(expected!==undefined) assert.equal(fast.w.count(),expected,key);
  if(typeof a[0]==='string') traps++;
  checks++;hits+=fast.w.count();
}
for(const offset of [0,1,2,3]) {
  for(const pos of [0,1]) for(let budget=0;budget<=11;budget++) for(let limit=0;limit<=3;limit++)
    compare({offset,pos},budget,limit,+(limit>=2 && budget>=9+pos));
  for(const bad of ['active','release','wrap','zero','dec','inc','stack','old','list','aliasStack',
                    'aliasList','aliasSlot','aliasIat','slotIat','slotStack','same','null','next','end','split'])
    for(const budget of [8,9,10,100])
      compare({offset,bad},budget,2,+(budget>=9 && ['active','wrap'].includes(bad)));
  for(const bad of ['posMax','indexWrap','sameCount','slotCount','aliasBase','nextBase'])
    for(const budget of [9,10]) compare({offset,bad},budget,2);
  for(let mask=1;mask<16;mask++) compare({mask,offset},12,2,0);
  for(let leadingActive=0;leadingActive<=20;leadingActive++){
    compare({n:20,leadingActive,pos:0xffffffff,offset},10,40,20);
    compare({n:20,leadingActive,pos:0xffffffff,offset},9,40,leadingActive);
  }
  compare({n:20,offset,bad:'badAfterPair'},12,40,1);
  for(let limit=1;limit<=43;limit++){
    compare({n:20,offset},12,limit,Math.min(20,limit>>1));
    compare({n:20,offset,bad:'reorder'},12,limit,+(limit>=2));
  }
}
compare({n:20},12,40,20);
assert.equal(fast.get(obj(0)+4),2);assert.equal(fast.get(obj(20)+4),4);
assert.equal(fast.get(stack-8),0x934463);assert.equal(fast.get(stack-4),obj(20)+4);
assert.equal(fast.r[8],0x934463);
console.log({checks,hits,traps});

if(process.argv[3]==='--bench'){
  const rounds=4096,median=values=>values.sort((a,b)=>a-b)[values.length>>1];
  for(const n of [1,4,19]){
    const t=[[],[]],delta=[];
    for(let k=-6;k<21;k++){
      for(const trial of [k&1,1-(k&1)]){
        fast.init({n,pos:0xffffffff,leadingActive:Math.floor(n/5)});
        // The first object's count must remain positive across all rounds.
        new DataView(fast.w.memory.buffer,fast.w.guest()).setUint32(obj(0)+4,rounds+2,true);
        const start=performance.now();
        const status=fast.w.probe(rounds,1024,n*2,trial);
        const ns=(performance.now()-start)*1e6/(rounds*n);
        assert.equal(status,0);assert.equal(fast.w.count(),rounds*n*trial);
        if(k>=0)t[trial].push(ns);
      }
      if(k>=0)delta.push(t[0].at(-1)-t[1].at(-1));
    }
    console.log({n,baselineNs:median(t[0]),candidateNs:median(t[1]),savedNs:median(delta),
      faster:delta.filter(v=>v>0).length});
  }
}
