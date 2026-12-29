import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';

const module=new WebAssembly.Module(readFileSync(process.argv[2]));
const full=process.argv[3]?await load(process.argv[3]):null;
const table=0x9f62b8,pc=0x452f10,limit=12<<20;
if (full) assert.equal(full.hash,'f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314');
const stats={checks:0,hits:0,declined:0,traps:0,full:0,engine:full?.hash};
function setup(w,small=true) {
  const cpu=Buffer.from(w.memory.buffer,w.regs(),small?w.bytes():w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const mem=Buffer.from(w.memory.buffer,w.guest(),limit);
  const put=(a,n)=>mem.writeUInt32LE(n>>>0,a);
  const region=mem.subarray(0x10000,0x18000);
  const vt=mem.subarray(table,table+44);
  function init({shift=0,key=29,mask=0x80000101,value=16,busy=0,watch=0,count=7,
                 back=0x453c2c,hash=0x552c70,eq=0x552c80,empty=false,collision=false,
                 wrongTable=false,start=pc,alter}) {
    if (small) w.reset(watch);
    else w.enter(start);
    cpu.fill(0xa5);
    region.fill(0x9b);
    const sp=0x10400+shift,map=0x11000+shift,form=0x12000+shift,base=0x13000+shift;
    const node=0x14000+shift,data=0x15000+shift,bucket=base+4*(key%(count||1));
    regs.set([17,map,13,27,sp,9,0x27abcd,0xbcefe1,start]);
    for (let i=9;i<16;i++) regs[i]=i%2;
    put(sp,back);put(sp+4,form);put(sp+8,mask);
    put(form+12,key);
    put(map,wrongTable?table+32:table);put(map+4,count);put(map+8,base);
    put(table+4,hash);put(table+8,eq);
    put(table+36,hash);put(table+40,eq);
    put(bucket,empty?0:node);
    put(node,collision?node+32:0);put(node+4,collision?key+1:key);put(node+8,data);
    put(node+32,0);put(node+36,key);put(node+40,data);
    put(data,value);put(data+4,busy);
    alter?.({sp,map,form,base,bucket,node,data,regs,put});
  }
  const dirty=small?Buffer.from(w.memory.buffer,w.dirty(),16):null;
  return {w,cpu,region,vt,dirty,init};
}
const [slow,fast]=[0,1].map(()=>setup(new WebAssembly.Instance(module).exports));
const real=full?setup(full.w,false):null;
function compare(a,b,tag) {
  assert.ok(a.cpu.equals(b.cpu),tag+' CPU byte '+a.cpu.findIndex((n,i)=>b.cpu[i]!==n));
  assert.ok(a.region.equals(b.region),tag+' memory byte '+a.region.findIndex((n,i)=>b.region[i]!==n));
  assert.ok(a.vt.equals(b.vt),tag+' vtable');
  if (a.dirty && b.dirty) assert.ok(a.dirty.equals(b.dirty),tag+' dirty');
  assert.equal(a.w.last(),b.w.last(),tag);
}
function check(input,budget,eligible=true) {
  const tag=JSON.stringify({input,budget});
  slow.init(input);
  fast.init(input);
  const left=slow.w.probe(budget,0);
  assert.equal(fast.w.probe(budget,1),left,tag);
  assert.equal(fast.w.count(),+(eligible && budget>=14),tag);
  assert.equal(fast.w.fault(),slow.w.fault(),tag);
  assert.equal(fast.w.watch(),slow.w.watch(),tag);
  compare(fast,slow,tag);
  if (real && !input.watch && budget>left) {
    real.init(input);
    assert.equal(real.w.run(budget-left),slow.w.fault(),tag);
    compare(fast,real,tag);
    stats.full++;
  }
  stats.checks++;
  stats.hits+=fast.w.count();
}
for (let shift=0;shift<4;shift++) for (const key of [0,1,29,0xffffffff])
  for (const mask of [0,1,0x80000000,0xffffffff]) for (const value of [0,0x34701])
    for (const budget of [0,1,2,5,8,9,12,13,14,15,200])
      check({shift,key,value,mask},budget);
for (const input of [{busy:1},{back:0x453c1a},{empty:true},{collision:true},{hash:0x401000},
  {eq:0x401000},{count:0},{wrongTable:true}]) check(input,20,false);
for (let watch=1;watch<16;watch++) check({watch},16,false);

// Reject overlapping or out-of-range inputs before touching any guest state.
// Do not run the unguarded iterator against invalid arbitrary pointers.
for (const alter of [
  ({regs})=>{regs[4]=0x10000+47;},({regs})=>{regs[4]=limit-11;},
  ({sp,regs})=>{regs[1]=sp-16;},({sp,put})=>put(sp+4,sp-28),
  ({sp,map,put})=>put(map+8,sp-32),({sp,bucket,put})=>put(bucket,sp-12),
  ({sp,node,put})=>{put(node+8,sp+4);put(sp+8,0);},
  ({sp,node,put})=>{put(node+8,sp-55);put(sp-51,0);},
  ({sp,node,put})=>{put(node+8,sp+11);put(sp+15,0);},({map,put})=>put(map+4,0xffffffff),
  ({map,put})=>put(map+8,0xfffffff0),({bucket,put})=>put(bucket,limit-11),
  ({node,put})=>put(node+8,limit-7),({sp,put})=>put(sp+4,0xfffffff4),
  ({regs})=>{regs[8]=pc+1;}
]) {
  slow.init({alter});
  fast.init({alter});
  assert.equal(fast.w.probe(14,2),14);
  assert.equal(fast.w.count(),0);
  compare(slow,fast,String(alter));
  stats.declined++;
}
// Make actual Wasm loads trap on the same step after normal fallback.
for (const alter of [
  ({regs})=>{regs[1]=0x70000000;},({sp,put})=>put(sp+4,0x70000000),
  ({map,put})=>put(map+8,0x70000000),({bucket,put})=>put(bucket,0x70000000),
  ({node,put})=>put(node+8,0x70000000)
]) {
  slow.init({alter});
  fast.init({alter});
  assert.throws(()=>slow.w.probe(14,0),WebAssembly.RuntimeError);
  assert.throws(()=>fast.w.probe(14,1),WebAssembly.RuntimeError);
  assert.equal(fast.w.count(),0);
  compare(slow,fast,String(alter));
  stats.traps++;
}
console.log(JSON.stringify(stats));
