// node tools/perf/store_pair_check.mjs baseline_dir candidate_dir
// Use only with builds whose store-hook layout has been checked in LLVM.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';

import {execFileSync} from 'node:child_process';
import {combinedTransformEngine, storePairLeanEngine, listMissLeanEngine, objectListLeanEngine} from './reference_build.mjs';
import {plan,compare,guestDiff,routeChecks} from './driver_entries.mjs';
import {guarded} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';

const [baseDir,trialDir,option]=process.argv.slice(2);
const releases=new Map([
  ['--release',[combinedTransformEngine,storePairLeanEngine]],
  ['--list-miss',[combinedTransformEngine,listMissLeanEngine]],
  ['--object-chain',[listMissLeanEngine,objectListLeanEngine]]
]);
const fixed=releases.has(option);
assert.equal(process.argv.length,fixed?5:4,'expected baseline trial [--release|--list-miss|--object-chain]');
const [baseline,candidate]=releases.get(option) ??
  [combinedTransformEngine,'2d187f4bd9eb5bad11a406789da0f8bab6dd672c587bf515f47cc4279b9c5198'];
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
  function run({pc,slot,sp,constant,watch,length,dirty,frame},seed) {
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
    ctrl.set([watch||sp-4,length,dirty,frame,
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
  stores:stores.length,checks:0,directRuns:0,disabled:0,observed:0,traps:0,watchOnly:0,dirtyOnly:0,both:0};
// Same REP exclusions and bounded direct successors as driver_entries.
function groups() {
  const script=`
import json
from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.arena_entries import select
from tools.perf.walk_cpu import graph
src=ROOT/'generated/post'
require(sha(src/'source-map.json')=='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778','wrong source map')
inventory=select()
links=[]
for pc,row in graph(src,set(inventory['added'])).items():
    n={'branch':2,'jump':1,'fallthrough':1}.get(row['exit'])
    if n and len(row['targets'])==n:
        links.append([pc,*[int(t,16)+0x400000 for t in row['targets']]])
print(json.dumps([inventory,links]))
`;
  const [inventory,links]=JSON.parse(execFileSync('.venv/bin/python',['-B','-c',script]));
  const {baseline,added,existing,excluded}=inventory;
  const encoded=JSON.stringify({baseline,added,existing,excluded});
  assert.equal(createHash('sha256').update(encoded).digest('hex'),
    '178015b13c3fee480a3ce10061cb6ffa2e879c2460c2f83d17584b24eb8caa3c');
  return plan(added,links);
}

function instance(w) {
  const mem=w.memory.buffer;
  const last=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  let n,previous;
  const step=probe(w,budget=>{
    if(previous){last[0]=previous;stop[0]=2;}
    return w.run(budget);
  });
  const safe=guarded(new Uint8Array(mem,w.guest()-64,4160),(pc,k)=>step(pc,k,n));
  return (pc,k,budget,prior)=>{n=budget;previous=prior;return safe(pc,k);};
}

function general() {
  const paths=groups();
  const a=new WebAssembly.Instance(original).exports,b=new WebAssembly.Instance(trial).exports;
  assert.deepEqual(layout(a),layout(b));
  const ref=instance(a),test=instance(b);
  summary.routes=routeChecks(b,ref,test,fixed);
  assert.equal(summary.routes,88);
  summary.results=Object.entries(paths).map(([n,pcs])=>compare(pcs,+n,ref,test));
  for (const result of summary.results) assert.deepEqual(result.mismatches,[]);
  const total=summary.results.reduce((sum,x)=>sum+x.checks,0);
  assert.equal(total,100360);
  if(!fixed) assert.equal(b.route_count(),total+summary.routes);
  const guest=w=>Buffer.from(w.memory.buffer,w.guest(),w.capacity());
  assert.deepEqual(guestDiff(guest(a),guest(b)),[]);
  summary.guestBytes=a.capacity();
}
general();

for(const offset of [0,1,2,3]) {
  // Traps can bypass the C++ stack epilogue. Bound their number per instance.
  const a=new WebAssembly.Instance(original).exports,b=new WebAssembly.Instance(trial).exports;
  assert.notEqual(a.memory.buffer,b.memory.buffer);
  assert.deepEqual(layout(a),layout(b));
  const ref=fixture(a),test=fixture(b);
  let enabled=fixed,count=0;
  if(!fixed) assert.equal(b.route_count(),0);
  function check(entry,watch=0,dirty=0,frame=0,length=+!!watch) {
    const {sp,pc,constant,ret}=entry;
    const args={...entry,watch,length,dirty,frame};
    const key=JSON.stringify({enabled,offset,...args});
    const expected=ref.run(args,summary.checks+0x13f4);
    const actual=test.run(args,summary.checks+0x13f4);
    assert.deepEqual(actual,expected,key);
    if(!enabled) summary.disabled++;
    else {
      count++;
      if(watch && dirty) summary.both++;
      else if(watch) summary.watchOnly++;
      else if(dirty) summary.dirtyOnly++;
      if(watch || dirty || frame) summary.observed++;
      else summary.directRuns++;
    }
    if(!fixed) assert.equal(b.route_count(),count,key);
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
  if(!fixed) b.route_select(1);
  // Check nonzero watch lengths whose least significant bytes are clear.
  for(const length of [0x100,0x10000,0x1000000,0x80000000])
    check(normal,first,0,0,length);
  // Cross the guest null-page boundary and end exactly at arena capacity.
  for(const c of calls) {
    const low=0x10000+(c.constant?20:12),high=a.capacity()-(c.constant?0x44:0);
    check({...c,sp:low-1-offset});
    check({...c,sp:low+offset});
    check({...c,sp:high-offset});
    for(const sp of [low-1-offset,low+offset,high-offset]) {
      check({...c,sp},0,4);
      check({...c,sp},sp-4);
    }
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
  enabled=fixed;
  if(!fixed) b.route_select(0);
  check(normal);
  check(normal,0,4);
  check(normal,first+offset);
  if(!fixed) assert.equal(b.route_count(),count);
}
console.log(JSON.stringify(summary));
