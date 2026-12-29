// node tools/perf/store_entries.mjs baseline_dir candidate_dir candidate_sha256
// Use only with builds whose store-hook layout has been checked in LLVM.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

const [baseDir,trialDir,candidate]=process.argv.slice(2);
const baseline='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
assert.equal(process.argv.length,5,'expected baseline_dir candidate_dir candidate_sha256');
assert.match(candidate,/^[a-f0-9]{64}$/);
assert.notEqual(candidate,baseline);
async function compile(dir,hash) {
  assert.equal(JSON.parse(readFileSync(join(dir,'objects.json'))).wasm.sha256,hash);
  const bytes=readFileSync(join(dir,'oblivion.wasm'));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  return WebAssembly.compile(bytes);
}
const original=await compile(baseDir,baseline),trial=await compile(trialDir,candidate);
const zone=0x87eacd,first=0xb52138,end=0xb52420,stack=0x9000100;
const code=readFileSync('generated/post/regions.cpp','utf8').split('void hot_0087eacd(')[1].split('\n}')[0];
const stores=[...code.matchAll(/wr32\((0x[0-9a-f]+)u,/g)].map(m=>Number(m[1]));
assert.equal(stores.length,72);
assert.equal(Math.min(...stores),first);
assert.equal(Math.max(...stores),end-4);
const calls=[
  {pc:0x933ac4,slot:0x178,ret:0x933ae5,constant:true},
  {pc:0x933af8,slot:0x1b4,ret:0x933b19,constant:true},
  {pc:0x6d64f0,slot:0xe0,ret:0x6d6501},
  {pc:0x6d6552,slot:0xe0,ret:0x6d6563}
];
const target=0xce0010,device=stack+0x200,vt=stack+0x300,item=stack+0x500,owner=stack+0x600;
const hooks=1080994624,miss=0x30000;
function layout(w) {
  assert.equal(w.run_prefix,undefined);
  assert.equal(w.capacity(),0x40000000);
  assert.equal(w.guest()+w.capacity(),hooks);
  assert.equal(w.regs(),1080994712);
  assert.equal(w.cpu_bytes(),424);
  assert.equal(w.dynamic_base(),0xce0000);
  assert.deepEqual(new Uint32Array(w.memory.buffer,hooks,20),new Uint32Array(20));
  return {bytes:w.memory.buffer.byteLength,last:w.last_address(),stop:w.stop_address(),
    modules:w.module_table()};
}

function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,g=new DataView(mem,w.guest(),w.capacity());
  const put=(p,x)=>g.setUint32(p,x,true),read=p=>g.getUint32(p,true);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),regs=new Uint32Array(mem,w.regs(),8);
  const ctrl=new Uint32Array(mem,hooks,20);
  const ranges=[[0xacf800,0xacf850],[0xb52100,0xb52700],[stack-32,stack+0x700],[0xae70f0,0xae7100],
    [0xffe0,0x10080],[w.capacity()-128,w.capacity()]];
  const memory=ranges.map(([a,b])=>new Uint8Array(mem,w.guest()+a,b-a));
  function run({pc,slot,sp,constant,watch,dirty,frame},seed) {
    w.enter(pc);
    for(const bytes of memory)
      for(let i=0;i<bytes.length;i++) bytes[i]=Math.imul(i^seed,173)>>>4;
    for(let i=0;i<8;i++) regs[i]=(i+1)*0x1937221^seed;
    regs[4]=sp;
    if(pc!==zone) {
      regs[0]=item;
      regs[6]=owner;
      put(item+0x20,3);
      put(item+0x30,stack+0x100);
      put(owner+0x28,device);
      put(0xae70f8,device);
      put(device,vt);
      put(vt+slot,target);
      if(constant) put(sp+0x40,17);
    }
    // A stale base with zero length should still allow the fast path.
    ctrl.set([watch||sp-4,+!!watch,dirty,frame,
      first,end-first,0xffffffff,0, sp-32,128,0xffffffff,0,
      sp-3,1,0xffffffff,0, miss,1,0xffffffff,0]);
    const top=w.__stack_pointer?.value;
    let reason;
    try {reason=w.run(1);}
    catch(e) {
      assert.ok(e instanceof WebAssembly.RuntimeError);
      assert.match(e.message,/unreachable/);
      reason='trap';
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    const state={reason,cpu,memory,last:w.last(),stop:w.stop_reason(),pc:w.pc()>>>0,ctrl:ctrl.slice()};
    ctrl.fill(0);
    return state;
  }
  return {run,regs,read};
}

const summary={baseline,candidate,entries:[zone,...calls.map(c=>c.pc)].map(pc=>'0x'+pc.toString(16)),
  stores:stores.length,checks:0,directRuns:0,disabled:0,observed:0,traps:0};
for(const offset of [0,1,2,3]) {
  // Traps can bypass the C++ stack epilogue. Bound their number per instance.
  const a=new WebAssembly.Instance(original).exports,b=new WebAssembly.Instance(trial).exports;
  assert.notEqual(a.memory.buffer,b.memory.buffer);
  assert.deepEqual(layout(a),layout(b));
  const ref=fixture(a),test=fixture(b);
  let enabled=false,count=0;
  assert.equal(b.store_count(),0);
  function check(entry,watch=0,dirty=0,frame=0) {
    const {sp,pc,constant,ret}=entry;
    const args={...entry,watch,dirty,frame};
    const key=JSON.stringify({enabled,offset,...args});
    const expected=ref.run(args,summary.checks+0x13f4);
    const actual=test.run(args,summary.checks+0x13f4);
    assert.deepEqual(actual,expected,key);
    if(!enabled) summary.disabled++;
    else if(watch || dirty || frame) summary.observed++;
    else {count++;summary.directRuns++;}
    assert.equal(b.store_count(),count,key);
    const {reason,ctrl}=expected;
    if(watch && watch!==miss) {
      assert.equal(reason,'trap',key);
      // A watch hit precedes dirty tracking for that store.
      if(watch>=sp-4 && watch<sp) assert.deepEqual([...ctrl.slice(10,12)],[0xffffffff,0],key);
      summary.traps++;
    } else {
      assert.equal(reason,0,key);
      assert.equal(expected.last,pc,key);
      if(ret) {
        const esp=sp-(constant?20:12);
        assert.equal(expected.pc,target,key);
        assert.equal(ref.regs[4],esp,key);
        const args=constant?[device,17,stack+0x100,3]:[owner,0];
        assert.deepEqual([ret,...args].map((_,i)=>ref.read(esp+4*i)),[ret,...args],key);
      }
      if(dirty && pc===zone) assert.deepEqual([...ctrl.slice(6,8)],[first,end],key);
      if(dirty===4 && sp===stack+offset) {
        const low=sp-(constant?20:ret?12:16),high=constant?sp+0x40:sp;
        assert.deepEqual([...ctrl.slice(10,12)],[low,high],key);
        assert.deepEqual([...ctrl.slice(14,16)],[sp-4,sp],key);
        assert.deepEqual([...ctrl.slice(18,20)],[0xffffffff,0],key);
      }
    }
    summary.checks++;
  }
  const normal={pc:zone,sp:stack+offset};
  check(normal);
  enabled=true;
  b.store_select(1);
  // The counter measures eligible runs. An individual block still has
  // to fall back when its final push crosses the 64 KiB lower bound.
  for(const c of calls) {
    const low=0x10000+(c.constant?20:12),high=a.capacity()-(c.constant?0x44:0);
    check({...c,sp:low-1-offset});
    check({...c,sp:low+offset});
    check({...c,sp:high-offset});
  }
  const entries=[normal,...[0xacf830,0xb526d8,first+20].map(sp=>({pc:zone,sp:sp+offset})),
    ...calls.map(c=>({...c,sp:stack+offset}))];
  for(const entry of entries) {
    const {pc,sp,constant}=entry;
    const writes=pc===zone?[sp-4,sp-8,sp-12,sp-16,...stores]:
      constant?[sp-4,sp+0x3c,sp-8,sp-12,sp-16,sp-20]:[sp-4,sp-8,sp-12];
    check(entry);
    check(entry,miss);
    check(entry,0,0,1);
    check(entry,0,1);
    check(entry,0,4);
    check(entry,miss,4,1);
    for(const addr of new Set(writes)) for(const dirty of [0,4]) check(entry,addr+offset,dirty);
    check(entry);
  }
  enabled=false;
  b.store_select(0);
  check(normal);
  assert.equal(b.store_count(),count);
}
console.log(JSON.stringify(summary));
