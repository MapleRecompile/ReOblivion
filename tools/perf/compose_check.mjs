// Run the five-block path in two independently linked complete modules.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const fixed=process.argv[2]==='--fixed';
const args=process.argv.slice(fixed?3:2);
assert.equal(args.length,fixed?3:2,'expected [--fixed] reference trial [trial_sha256]');
const [reference,candidate,hash]=args;
const leanCold='76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822';
if(fixed) {
  assert.match(hash,/^[a-f0-9]{64}$/);
  assert.notEqual(hash,leanCold,'expected a distinct fixed trial');
}
const base=await load(reference),trial=await load(candidate);
assert.equal(base.hash,fixed?leanCold:'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
assert.equal(trial.hash,fixed?hash:'74bf76f979dbecc9574ec44fbe2d221ae9ce0f00493a704798d556a0665b940f');
if(fixed) for(const name of ['route_select','route_count','compose_hits','compose_attempts'])
  assert.equal(trial.w[name],undefined,'unexpected fixed trial export '+name);
const area=0x9000000;
function prepare({w}) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=Buffer.from(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const guest=Buffer.from(w.memory.buffer,w.guest(),w.capacity());
  const block=guest.subarray(area,area+4096);
  return {guest,step(input,budget) {
    const {seed=1,offset=0,alias=0,top=0,cw=0x23f,df=0,bits}=input;
    w.enter(0x532410);
    block.fill(0xa7);
    const sp=area+2048+offset;
    const left=alias===5?sp-128:area+128+offset,right=area+512+offset;
    const dst=[area+1024+offset,left,right,left+1,right-2,area+1024,sp-112][alias];
    regs[1]=left;
    regs[4]=sp;
    regs[15]=df;
    cpu.writeUInt32LE(top,208);
    cpu.writeUInt16LE(cw,212);
    cpu.writeUInt16LE(seed&65535,214);
    let rand=seed;
    for(const p of [left,right]) for(let i=0;i<13;i++) {
      rand=(Math.imul(rand,1103515245)+12345)>>>0;
      guest.writeFloatLE((rand|0)*2**(-60+rand%58),p+4*i);
    }
    if(bits!==undefined) guest.writeUInt32LE(bits,left);
    guest.writeUInt32LE(0x20000,sp);
    guest.writeUInt32LE(dst,sp+4);
    guest.writeUInt32LE(right,sp+8);
    const reason=w.run(budget);
    return {cpu,block,reason,stop:w.stop_reason(),last:w.last(),pc:w.pc()};
  }};
}
const ref=prepare(base),other=prepare(trial);
const stats={checks:0,enabled:0,hits:0,attempts:0,guards:0,short:0};
function compare(input,eligible) {
  for(const enabled of fixed?[1]:[0,1]) {
    if(!fixed) trial.w.route_select(enabled);
    for(const n of [0,1,2,3,4,5,6]) {
      const x=ref.step(input,n),y=other.step(input,n);
      const key=JSON.stringify({input,n,enabled});
      for(const field of ['reason','stop','pc','last']) assert.equal(y[field],x[field],field+key);
      assert.ok(x.cpu.equals(y.cpu),'cpu '+x.cpu.findIndex((v,i)=>v!==y.cpu[i])+' '+key);
      assert.ok(x.block.equals(y.block),'scratch '+x.block.findIndex((v,i)=>v!==y.block[i])+' '+key);
      if(n===5) assert.equal(x.last,0x532455);
      if(n===6) assert.equal(x.reason,1);
      stats.checks++;
      stats.enabled+=enabled;
      if(enabled && n) {
        stats.attempts++;
        if(n<5) stats.short++;
        else if(eligible) stats.hits++;
        else stats.guards++;
      }
      if(!fixed) {
        assert.equal(trial.w.compose_hits(),stats.hits,'hits '+key);
        assert.equal(trial.w.compose_attempts(),stats.attempts,'attempts '+key);
      }
    }
  }
}
for(let seed=0;seed<256;seed++) compare({seed,offset:seed%8,alias:seed%5},true);
for(const alias of [5,6]) compare({alias},false);
for(let top=1;top<8;top++) compare({top},false);
for(const cw of [0x37f,0x27f,0x33f,0x3f,0x63f,0xa3f,0xe3f]) compare({cw},(cw&0xe00)===0x200);
for(const bits of [0,0x80000000,1,0x807fffff,0x4e7fffff,0x4e800000,0x7fc12345,0x7f800001,0xff800000])
  compare({bits},(bits&0x7fffffff)<0x4e800000);
compare({df:1},false);
if(!fixed) assert.equal(trial.w.route_count(),stats.enabled);
assert.ok(ref.guest.equals(other.guest),'different guest memory');
const guestBytes=ref.guest.length;
if(fixed) {
  // A fixed engine has no counters. These totals describe fixture eligibility only.
  const {checks,enabled,...expected}=stats;
  assert.equal(checks,1974);
  assert.equal(enabled,checks);
  console.log(JSON.stringify({checks,expected,guestBytes}));
} else console.log(JSON.stringify({...stats,guestBytes}));
