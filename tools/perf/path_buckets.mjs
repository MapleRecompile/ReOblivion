// The two-block fixture stops at the first nonempty bucket or table end.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const dir=process.argv.slice(3).find(a=>!a.startsWith('--'));
const full=dir?await load(dir):null;
const stats={checks:0,fused:0,fullChecks:0,engine:full?.hash};
const head=0x6e0ff3,base=0x20000,end=12<<20;
function setup(w,small) {
  const cpu=Buffer.from(w.memory.buffer,w.regs(),small?w.bytes():w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const guest=Buffer.from(w.memory.buffer,w.guest(),small?end:w.capacity());
  function init({index=0,n,hit=n,p=base,watch=0,start=head}) {
    if (small) w.reset(watch);
    else w.enter(start);
    cpu.fill(0xa5);
    regs.set([index,p,0xbadfeeed,13,base+4096,15,16,index+n,start]);
    for(let i=9;i<16;i++) regs[i]=i&1;
    guest.fill(0,p,p+4*n);
    if (hit<n) guest.writeUInt32LE(0xaff01234,p+4*hit);
  }
  return {w,cpu,guest,init};
}
const [ref,fast]=[0,1].map(()=>setup(new WebAssembly.Instance(mod).exports,true));
const engine=full?setup(full.w,false):null;
function check(input,budget) {
  const {n,p=base,hit=n,watch=0,index=0,start=head}=input;
  const tag=JSON.stringify({input,budget});
  ref.init(input);fast.init(input);
  const left=ref.w.probe(1,budget,0);
  assert.equal(fast.w.probe(1,budget,1),left,tag);
  assert.equal(fast.w.last(),ref.w.last(),tag);
  assert.equal(fast.w.watch(),ref.w.watch(),tag);
  assert.ok(fast.cpu.equals(ref.cpu),tag);
  assert.ok(fast.guest.subarray(p,p+4*n).equals(ref.guest.subarray(p,p+4*n)),tag);
  const expected=watch || p<65536 || index+n>0xffffffff || start!==head ? 0 :
    2*Math.max(0,Math.min(hit,Math.floor(budget/2))-1);
  assert.equal(fast.w.count(),expected,tag);
  stats.checks++;
  stats.fused+=+(expected>0);
  if (engine && !watch && p>=65536 && budget>left) {
    engine.init(input);
    assert.equal(engine.w.run(budget-left),0,tag);
    assert.equal(engine.w.last(),fast.w.last(),tag);
    assert.ok(engine.cpu.equals(fast.cpu),tag+' byte '+engine.cpu.findIndex((x,i)=>x!==fast.cpu[i]));
    stats.fullChecks++;
  }
}
for(const n of [1,2,3,4,9,16,32,63,128])
  for(const index of [0,15,0x7ffffffe,0xffffffff-n])
    for(const hit of new Set([0,1,n>>1,n-1,n]))
      for(const budget of new Set([0,1,2,3,4,5,n,n*2-1,n*2,0xffffffff]))
        check({n,index,hit,p:base+(hit%4)},budget);
for(let watch=0;watch<16;watch++)check({n:16,watch},32);
for(const p of [65532,65536,end-64])check({n:16,p},32);
check({n:16,index:0xfffffffe},16);
check({n:16,start:0x6e0ff9},20);
if(process.argv.includes('--bench')) {
  stats.timings=[];
  const median=a=>a.sort((x,y)=>x-y)[a.length>>1];
  for(const hit of [0,1,2,4,8,16,64]) {
    const n=hit+1,rounds=50000,rows=[];
    function time(trial) {
      fast.init({n,hit});
      const before=process.threadCpuUsage();
      fast.w.probe(rounds,n*2,trial);
      const {user,system}=process.threadCpuUsage(before);
      assert.equal(fast.w.count(),trial*rounds*2*Math.max(0,hit-1));
      return (user+system)*1000/rounds;
    }
    for(let i=-4;i<15;i++) {
      const pair=[];
      for(const trial of i%2?[0,1]:[1,0])pair[trial]=time(trial);
      if(i>=0)rows.push(pair);
    }
    stats.timings.push({empty:hit,ns:[0,1].map(i=>median(rows.map(r=>r[i]))),
      savedNs:+median(rows.map(([a,b])=>a-b)).toFixed(3)});
  }
}
console.log(JSON.stringify(stats));
