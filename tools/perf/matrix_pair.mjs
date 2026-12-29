import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';
import {combinedTransformEngine} from './reference_build.mjs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000,entry=0x6ca0ad;
const full=process.argv[3]==='--reference' ? await load(process.argv[4]) : null;
if(full) {
  assert.equal(full.hash,combinedTransformEngine);
  full.w.initialize_sections();
  full.w.bind_imports();
}
function instance(trial) {
  const main=!trial && full;
  const w=main?full.w:new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=Buffer.from(m,w.regs(),main?w.cpu_bytes():w.bytes());
  const r=new Uint32Array(m,w.regs(),16),page=Buffer.from(m,w.guest()+base,4096);
  const dirty=main?null:new Uint32Array(m,w.dirty(),4);
  function init({seed=3,offset=0,alias=0,watch=0,df=0,top=0,cw=0x23f,bits,index=0,small=-1,trap}) {
    if(main)w.enter(entry);else w.reset(watch);
    page.fill(0x97);cpu.fill(0x5a);
    const sp=base+3000+offset;
    const a=alias===1?sp-48:base+1800+offset;
    const v=[base+2048+offset,base+2048,sp+12,a,a-24,a+8,sp+60,sp-92][alias];
    r.set([0x7fedcba9,0x80000001,0x86773157,0xabcde,sp,0x3a000, v-0x628,a,entry]);
    r[15]=df;
    cpu.writeUInt32LE(top,208);cpu.writeUInt16LE(cw,212);
    cpu.writeUInt16LE(seed&65535,214);cpu.writeUInt16LE(0x95aa,216);
    function write(addr,x) { page.writeFloatLE(x,addr-base); }
    for(const [addr,count] of [[a,13],[v,6]])for(let i=0;i<count;i++) {
      seed=(Math.imul(seed,1664525)+1013904223)>>>0;
      write(addr+i*4,(seed|0)*2**(-60+seed%58));
    }
    if(small>=0) {
      write(a+48,1);
      for(let j=0;j<3;j++) {
        const x=j===small?2**-15:2**25;
        for(let k=0;k<3;k++)write(a+12*j+4*k,x);
        write(v+4*j,j===(small+1)%3?-x:x);
        write(v+12+4*j,j===(small+2)%3?-x:x);
      }
    }
    if(bits!==undefined)page.writeUInt32LE(bits,(index<9?a+4*index:index===9?a+48:v+4*(index-10))-base);
    if(trap)r[trap]=0x60000000;
  }
  function step(input,n,rejected) {
    init(input);
    let left;
    if(main) {
      if(rejected) {
        cpu.set(rejected.cpu);
        page.set(rejected.page);
      }
      try {
        const status=w.run(n);
        assert.equal(status,0);
        assert.equal(w.stop_reason(),status);
        left=0;
      } catch(e) {
        if(!input.trap || !(e instanceof WebAssembly.RuntimeError))throw e;
        left='trap';
      }
    } else {
      const saved=w.__stack_pointer.value;
      try {left=w.probe(1,n,trial)>>>0;}
      catch(e) {
        if(!(e instanceof WebAssembly.RuntimeError))throw e;
        w.__stack_pointer.value=saved;
        left='trap';
      }
    }
    return {left,last:w.last(),cpu:Buffer.from(cpu),page:Buffer.from(page),
            ...(!full&&{watch:w.watch(),dirty})};
  }
  function attempt(input,n,eligible) {
    init(input);
    const before=[Buffer.from(cpu),Buffer.from(page),dirty.slice(),w.last(),w.watch()];
    const result=w.attempt(n)>>>0;
    if(eligible&&n>=6) {
      assert.equal(result,n-5);
      return {left:result-1,last:w.last(),cpu,page};
    }
    assert.equal(result,0);
    assert.deepEqual([cpu,page,dirty,w.last(),w.watch()],before);
    return {cpu,page};
  }
  return {w,r,step,init,attempt};
}

const engines=[instance(0),instance(1)];
let checks=0,hits=0,traps=0;
function compare(input,eligible) {
  const budgets=full?[0,1,2,3,4,5,6]:[0,1,2,3,4,5,6,7,0xffffffff];
  for(const n of budgets) {
    const old=engines[0].step(input,n);
    const result=engines[1].attempt(input,n,eligible);
    const hit=eligible && n>=6;
    // Never substitute a separately optimized fallback for the real
    // driver's trap state. On refusal resume it with the untouched state.
    const fast=full ? (hit?result:engines[0].step(input,n,result)) : engines[1].step(input,n);
    const key=JSON.stringify({input,n});
    for(const k of ['cpu','page']) {
      if(!old[k].equals(fast[k])) {
        const d=old[k].findIndex((b,i)=>fast[k][i]!==b);
        throw Error(key+' '+k+' offset '+d+': '+old[k][d]+' vs '+fast[k][d]);
      }
    }
    assert.deepEqual(fast,old,key);
    if(!full)assert.equal(engines[1].w.count(),+hit,key);
    if(eligible&&n>=6) {
      assert.equal(old.last,0x717120);
      assert.equal(engines[1].r[8],0x6ca0ff);
      assert.equal(old.left,n-6);
    }
    hits+=+hit;traps+=old.left==='trap';checks++;
  }
}
for(let seed=0;seed<512;seed++)compare({seed,offset:seed%256},true);
for(let small=0;small<3;small++)for(const offset of [0,1,15,255])compare({small,offset},true);
for(let alias=1;alias<8;alias++)compare({alias},alias>=6);
for(let top=1;top<8;top++)compare({top},false);
for(const cw of [0x37f,0x33f,0x27f,0x13f,0x3f,0x63f,0xa3f,0xe3f])compare({cw},(cw&0xe00)===0x200);
for(const bits of [0,0x80000000,1,0x807fffff,0x4e7fffff,0x4e800000,0x7fc12345,0x7f800001,0xff800000])
  for(let index=0;index<16;index++)compare({bits,index},(bits&0x7fffffff)<0x4e800000);
compare({df:1},false);
if(!full) {
  for(let watch=1;watch<16;watch++)compare({watch},false);
}
for(const trap of [4,6,7])compare({trap},false);
assert.equal(traps,full?15:21);
console.log({reference:full?'seven-full':'fixture',checks,hits,traps});
if(process.argv.includes('--bench')) {
  for(const input of [{},{top:1}]) {
    const pairs=[],n=32768;
    for(let i=0;i<26;i++) {
      const pair=[];
      for(const t of i%2?[1,0]:[0,1]) {
        const e=engines[t];
        e.init({...input,seed:i});
        const start=process.threadCpuUsage();
        const left=e.w.probe(n,6,t);
        const {user,system}=process.threadCpuUsage(start);
        pair[t]=(user+system)*1000/n;
        assert.equal(left,0);
        assert.equal(e.r[8],0x6ca0ff);
        assert.equal(e.w.count(),input.top?0:n*t);
      }
      if(i>=9)pairs.push(pair);
    }
    const median=a=>a.sort((x,y)=>x-y)[8];
    console.log({input,old:median(pairs.map(a=>a[0])),fast:median(pairs.map(a=>a[1])),
                 saved:median(pairs.map(([a,b])=>a-b)),wins:pairs.filter(([a,b])=>a>b).length});
  }
}
