// node tests/perf/constant_chain.mjs build/fps-constant-chain/candidate [fixed-build]
// For a fixed build the first argument may also be the original refscan-late engine.
import assert from 'node:assert/strict';
import {load} from '../../tools/perf/trial_wasm.mjs';

const [dir,fixed]=process.argv.slice(2);
const original=await load(dir),candidate=await load(fixed??dir);
if(fixed) {
  if(!original.w.chain_select)
    assert.equal(original.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
  assert.equal(candidate.w.chain_select,undefined);
  assert.equal(candidate.w.chain_count,undefined);
  assert.notEqual(candidate.hash,original.hash);
} else assert.equal(candidate.hash,original.hash);
assert.notEqual(candidate.w.memory.buffer,original.w.memory.buffer);
const base=0x9000000,limit=0x40000000,invalid=0x50000000;
const returns=[0,0x933ae5,0x933b19],calls=[0,0x933ac4,0x933af8];
const previous=[0,0x933abc,0x933af3],slots=[0,0x178,0x1b4];
const host=[0,0xce0010,0xce0020];

function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,g=new DataView(mem,w.guest(),w.capacity());
  // The watch and dirty globals immediately follow the guest in this build.
  assert.equal(w.capacity(),limit);
  assert.equal(w.guest()+limit,1080994624);
  assert.equal(w.regs(),1080994712);
  assert.equal(w.cpu_bytes(),424);
  assert.equal(w.dynamic_base(),0xce0000);
  if(w.chain_count) assert.equal(w.chain_count(),0);
  const hooks=new Uint32Array(mem,w.guest()+limit,8);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),r=new Uint32Array(mem,w.regs(),16);
  const page=(start,n)=>new Uint8Array(mem,w.guest()+start,n);
  const scratch=page(base,4096),low=page(0xff80,512),tail=page(limit-128,128),zero=page(0,32);
  const put=(p,x)=>g.setUint32(p,x,true),read=p=>g.getUint32(p,true);
  function run({pc,stage,offset=0,hr=0,bad='',index=0,count=2,slot=9},budget) {
    w.enter(pc);
    for(const bytes of [scratch,low,tail,zero]) bytes.fill(0x5a);
    cpu.fill(0xa5,224,352); // Unrelated XMM lanes must survive the chain.
    const a=base+offset,dev=a+512,vt=a+640;
    const sp=bad==='lowStack'?0xffff:bad==='topStack'?limit-0x44:a+2048;
    const owner=bad==='aliasOwner'?sp+0x30:bad==='lowOwner'?0xffff:a+128;
    const cell=bad==='aliasCell'?sp+0x43:bad==='lowTable'?0x10003:a+256;
    const item=bad==='aliasFlags'?sp+0x40-0x14:bad==='aliasEnd'?sp+0x43:
      bad==='aliasIndex'?sp+0x10-0x18:bad==='adjacent'?sp+0x44:bad==='lowItem'?0xffff:a+320;
    const next=(index+1)>>>0;
    r.set([hr,0x89998888,0xefefefef,0x13579,sp,0x24680,owner,0xf00,pc,1,0,1,1,0,1,1]);
    // Give every off-chain indirect call a terminal stub. The epilogue
    // returns to the driver's sentinel, so no arbitrary guest code runs.
    put(sp+24,0x20000);
    put(owner,vt);
    put(owner+0x10,cell-4*next);
    g.setUint16(owner+0x16,count,true);
    put(owner+0x28,dev);
    put(cell,item);
    g.setUint8(item+8,0x80);
    put(item+0x14,0x1fffffff);
    put(item+0x18,stage);
    put(item+0x1c,slot);
    put(item+0x20,3);
    put(item+0x24,0);
    put(item+0x30,a+1200);
    put(dev,vt);
    for(const n of [1,2]) put(vt+slots[n],host[n]);
    for(const n of [0x54,0x58]) put(vt+n,0xce0030);
    put(sp+0x10,index);
    if(bad==='stack') r[4]=invalid;
    if(bad==='owner') r[6]=invalid;
    if(bad==='table') put(owner+0x10,invalid);
    if(bad==='wrapTable') {put(owner+0x10,0xfffffffc);put(0,item);}
    if(bad==='item') put(cell,invalid);
    if(bad==='empty') put(cell,0);
    if(bad==='disabled') g.setUint8(item+8,0);
    if(bad==='other') put(item+0x14,0x20000000);
    if(bad==='stage') put(item+0x18,3);
    if(bad==='device') put(owner+0x28,invalid);
    if(bad==='vtable') put(dev,invalid);
    if(bad==='redirect') put(vt+slots[stage],0xdeadbeef);
    if(bad==='aliasTarget') put(dev,sp+0x40-slots[stage]);
    const watch={watchIndex:sp+0x10,watchSlot:sp+0x40,watchCall:sp-20}[bad];
    hooks.set([watch??0,watch?4:0,+(bad==='dirty'),+(bad==='frame'),base,scratch.length,0xffffffff,0]);
    new Uint32Array(mem,w.last_address(),1)[0]=pc===returns[1]?calls[1]:calls[2];
    new Uint32Array(mem,w.stop_address(),1)[0]=2;
    const top=w.__stack_pointer?.value;
    let reason;
    try {reason=w.run(budget);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    const range=hooks.slice();
    hooks.fill(0);
    return {reason,last:w.last(),pc:w.pc()>>>0,stop:w.stop_reason(),cpu,scratch,low,tail,zero,range};
  }
  return {w,run,r,read};
}

const off=fixture(original.w),on=fixture(candidate.w);
off.w.chain_select?.(0);
const summary={hash:candidate.hash,baseline:original.hash,checks:0,traps:0,calls:0};
if(!fixed) summary.hits=0;
function check(args,budget,hit=false) {
  const key=JSON.stringify({args,budget});
  const before=off.run(args,budget),after=on.run(args,budget);
  assert.deepEqual(after,before,key);
  if(off.w.chain_count) assert.equal(off.w.chain_count(),0,key);
  if(!fixed) {
    summary.hits+=+hit;
    assert.equal(on.w.chain_count(),summary.hits,key);
  }
  summary.checks++;
  if(typeof before.reason==='string') summary.traps++;
  return before;
}

function complete(args) {
  const {stage,offset=0,index=0,slot=9,bad}=args;
  const a=base+offset,sp=bad==='topStack'?limit-0x44:a+2048;
  const end=9+stage;
  for(let n=0;n<=end+1;n++) {
    const result=check(args,n,n>=end);
    assert.equal(result.reason,n>end?2:0);
    if(n===end-1) {
      assert.equal(result.pc,calls[stage]);
      assert.equal(result.last,previous[stage]);
    }
    if(n<end) continue;
    // A full budget ends at the real indirect target. One extra step
    // classifies the stub without consuming a second CALL or popping ESP.
    assert.equal(result.last,calls[stage]);
    assert.equal(result.pc,host[stage]);
    assert.equal(on.r[4],sp-20);
    assert.equal(on.read(sp+0x10),index+1);
    assert.equal(on.read(sp+0x40),slot);
    assert.deepEqual(Array.from({length:5},(_,i)=>on.read(on.r[4]+4*i)),
      [returns[stage],a+512,slot,a+1200,3]);
    assert.deepEqual([...on.r.slice(9)],[0,1,0,0,1,0,1]);
    summary.calls++;
  }
}

for(const pc of returns.slice(1)) for(const stage of [1,2]) {
  const args={pc,stage},end=9+stage;
  if(!fixed) {
    on.w.chain_select(0);
    check(args,end);
    on.w.chain_select(1);
  }
  for(let offset=0;offset<4;offset++) {
    complete({...args,offset});
    complete({...args,offset,hr:0x7fffffff,index:65533,count:65535,slot:0xfffffffe});
    for(const bad of ['aliasOwner','aliasCell','aliasFlags','aliasEnd','lowStack','lowOwner',
                      'lowTable','wrapTable','lowItem','frame','empty','disabled','other','stage'])
      check({...args,bad,offset},end);
    // The stack increment changes the stage before its original load.
    check({...args,bad:'aliasIndex',offset,index:1,count:3},11);
    for(const bad of ['stack','owner','table','item','watchIndex','watchSlot','watchCall']) {
      const result=check({...args,bad,offset},end);
      assert.equal(typeof result.reason,'string',bad);
    }
    for(const bad of ['device','vtable']) {
      const result=check({...args,bad,offset},end,true);
      assert.equal(typeof result.reason,'string',bad);
      assert.equal(result.last,previous[stage]);
    }
  }
  for(const bad of ['topStack','adjacent']) complete({...args,bad});
  for(const hr of [0x80000000,0x88760868,0xffffffff]) {
    const result=check({...args,hr},end+1);
    assert.equal(result.scratch[2048+0x1c],0);
    assert.equal(result.pc,host[stage]);
  }
  for(const data of [{count:0},{count:1},{index:0xfffffffe},{index:0xffffffff},{slot:0xffffffff}])
    check({...args,...data},end);
  const dirty=check({...args,bad:'dirty'},end);
  assert.deepEqual([...dirty.range.slice(6)],[base+2048-20,base+2048+0x44]);
  // The final CALL reads the live vtable even when it aliases a just-written slot.
  for(const [bad,slot,destination] of [['redirect',9,0xdeadbeef],['aliasTarget',0xce0070,0xce0070]]) {
    const result=check({...args,bad,slot},end,true);
    assert.equal(result.pc,destination);
    assert.equal(result.last,calls[stage]);
  }
}
assert.ok(summary.traps && summary.calls && (fixed || summary.hits));
console.log(JSON.stringify(summary));
