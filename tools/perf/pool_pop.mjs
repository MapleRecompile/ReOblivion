import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const manager=0xaae940,table=0xad4a10,pool=0x20000,pages=0x21000,base=0x22000;
const invalid=0x40000000;
function engine(enabled) {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),regs=new Uint32Array(m,w.regs(),16);
  const dirty=new Uint32Array(m,w.dirty(),4),v=new DataView(m,w.guest());
  const put=(p,x)=>v.setUint32(p,x,true);
  const ranges=[[pool,0x6000],[manager,512],[table,528]].map(([a,n])=>new Uint8Array(m,w.guest()+a,n));
  w.route_select(+enabled);
  function init({size=8,offset=0,single=false,watch=0,problem='',word=5,index=0}={}) {
    w.reset(watch);
    cpu.fill(0xa7);
    for(const a of ranges)a.fill(0xcd);
    const head=base+4096+index*size,next=single?0:head+size;
    const sp=({stack:head+52,header:pool+0x44+40,counter:pages+52,trapStack:invalid})[problem]??0x25400+offset;
    regs.set([0x44332211,0x100,0x891,size,sp,0xfeed0102,manager,0x12340102,0x401a67]);
    v.setUint8(manager+0x170,+(problem==='disabled'));
    put(table+(size&~3),problem==='null'?0:problem==='trapPool'?invalid:pool);
    put(pool+0x40,base);
    put(pool+0x44,problem==='empty'?0:problem==='trapHead'?invalid:head);
    put(pool+0x100,problem==='stride'?32:size);
    put(pool+0x108,problem==='trapPages'?invalid:problem==='overlap'?pool+0x112:pages);
    put(pool+0x110,problem==='span'?4096:8192);
    put(pool+0x114,problem==='count'?0:2);
    v.setUint16(pages+2,word,true);
    put(head,problem==='prev'?next:0);
    put(head+4,problem==='trapNext'?invalid:next);
    if(next)put(next,problem==='link'?0:head);
    return [head,next];
  }
  function step(input,n) {
    init(input);
    const saved=w.__stack_pointer.value;
    let left;
    try {left=w.probe(1,n,0,0)>>>0;}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError))throw e;
      left='trap';
      w.__stack_pointer.value=saved;
    }
    return [left,w.last(),w.watch(),dirty.slice(),cpu.slice(),...ranges.map(a=>a.slice())];
  }
  return {w,init,step};
}
const engines=[engine(false),engine(true)];
let checks=0,hits=0,traps=0;
function compare(input,n,eligible) {
  const [old,fast]=engines.map(e=>e.step(input,n));
  const label=JSON.stringify({input,n});
  assert.deepEqual(fast,old,label);
  const want=+(eligible && n>=(input.single?12:13));
  assert.equal(engines[0].w.pool_attempts(),0);
  assert.equal(engines[1].w.pool_hits(),want,label);
  if(want) {
    assert.equal(old[1],0x401a94);
    assert.equal(old[0],n-(input.single?12:13));
    assert.equal(new DataView(old[4].buffer).getUint32(32,true),0x401020);
  }
  checks++;hits+=want;traps+=old[0]==='trap';
}
for(const size of [8,12,16,20])for(const single of [true,false])for(let offset=0;offset<4;offset++) {
  for(const n of [...Array(16).keys(),0xffffffff])
    compare({size,single,offset,index:offset*3,word:[0,15,32767,65535][offset]},n,true);
}
for(const problem of ['stack','header','counter','overlap','disabled','empty','null','span','count',
  'prev','link','stride','trapStack','trapPool','trapHead','trapNext','trapPages']) {
  for(const n of [1,4,5,7,8,9,10,11,12,13,30])compare({problem},n,false);
}
for(const watch of [1,2,4,7,8,15])compare({watch},30,false);
for(const size of [9,24,512,516])compare({size},30,false);
assert.ok(traps && hits);
assert.equal(engines[0].w.route_count(),0);
assert.equal(engines[1].w.route_count(),checks);
console.log({checks,hits,traps});
if(process.argv.includes('--bench')) {
  for(const input of [{size:8},{size:12},{size:16},{size:20},{size:8,single:true},{size:24}]) {
    const rounds=50000,times=[[],[]];
    for(let k=0;k<22;k++)for(let j=0;j<2;j++){
      const i=(k+j)%2,e=engines[i];
      const [head,next]=e.init(input);
      const start=process.threadCpuUsage();
      const left=e.w.probe(rounds,50,head,next);
      const {user,system}=process.threadCpuUsage(start);
      const ns=(user+system)*1000/rounds;
      assert.equal(left,input.single?38:37);
      assert.equal(e.w.pool_hits(),input.size===24?0:i*rounds);
      if(k>=6)times[i].push(ns);
    }
    console.log(input,times.map(a=>{a.sort((a,b)=>a-b);return (a[7]+a[8])/2;}));
  }
}
