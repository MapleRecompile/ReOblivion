// node tools/perf/plane_entries.mjs [baseline [candidate]]
// Use the actual dispatcher's run(), including each partial-budget return.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import {planeInputs,base,entry,flag,accept,reject} from './plane_inputs.mjs';

const [original='build/fps-refscan-late/candidate',candidate='build/fps-plane-main/candidate']=process.argv.slice(2);
const ref=await load(original),trial=await load(candidate);
assert.equal(ref.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
assert.equal(trial.w.plane_count(),0);

function fixture(w) {
  w.initialize_sections();
  w.bind_imports();
  const m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.cpu_bytes()),r=new Uint32Array(m,w.regs(),16);
  const g=new DataView(m,w.guest()),fields=new DataView(m,w.regs(),w.cpu_bytes());
  const page=new Uint8Array(m,w.guest()+base,2048);
  // Pinned driver.cpp layout after the arena. The first four words are
  // watch base/length, dirty count and frame watch, followed by dirty[0].
  assert.equal(w.guest()+w.capacity(),1080994624);
  assert.equal(w.regs(),1080994712);
  assert.equal(w.cpu_bytes(),424);
  const hooks=new Uint32Array(m,w.guest()+w.capacity(),8);
  const init=planeInputs(()=>w.enter(entry),cpu,page,r,fields,g);
  return (args,budget)=>{
    init(args);
    if(args.resume) {
      // Both the virtual call and the epilogue must consume one more
      // block. Give each a known destination and a stack inside page.
      r[4]=base+1536;
      g.setUint32(r[3],base+1200,true);
      g.setUint32(base+1200+0x7c,w.dynamic_base(),true);
      g.setUint32(r[4]+(args.prefix?8:16),0x401000,true);
    }
    if(args.prefix) {
      // Enter the same label by fallthrough. Keep both pushes and the
      // sphere argument in the compared scratch page.
      r[8]=0x7088dd;
      r[4]=base+1536;
      g.setUint32(r[4]+12,r[3],true);
      r[1]=r[3]=r[7]=0x12345678;
    }
    const maskAt=r[6]+140;
    hooks.set([maskAt,args.watch?4:0,+!!args.dirty,+!!args.frame,base,page.length,0xffffffff,0]);
    let reason;
    try {reason=w.run(budget);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
    }
    const range=hooks.slice();
    hooks.fill(0);
    return {reason,pc:w.pc(),last:w.last(),stop:w.stop_reason(),cpu,page,range};
  };
}
const baseline=fixture(ref.w),other=fixture(trial.w);
const summary={baseline:ref.hash,candidate:trial.hash,checks:0,hits:0,accept:0,reject:0,traps:0,resumed:0};
function compare(args,eligible=true) {
  // Increase only to the first exit or trap in the baseline. The longest
  // possible scan tests and clears all six bits (6*5 + bridge + CMP).
  const limit=args.prefix?33:32;
  for(let budget=0;budget<=limit;budget++) {
    const key=JSON.stringify({args,budget},(_,v)=>typeof v==='number' && !Number.isFinite(v)?String(v):v);
    const a=baseline(args,budget);
    const end=a.pc===accept || a.pc===reject;
    const trap=typeof a.reason==='string';
    if(!trap) assert.equal(a.reason,0,key);
    if(end) assert.equal(a.last,0x70895f,key);
    // Check explicit off -> on transitions without resetting the hit counter.
    trial.w.plane_select(0);
    assert.deepEqual(other(args,budget),a,'off '+key);
    assert.equal(trial.w.plane_count(),summary.hits,key);
    trial.w.plane_select(1);
    assert.deepEqual(other(args,budget),a,'on '+key);
    summary.hits+=+(end && eligible && !trap);
    assert.equal(trial.w.plane_count(),summary.hits,key);
    summary.checks++;
    if(trap || end) {
      if(trap) summary.traps++;
      else if(a.pc===accept) summary.accept++;
      else summary.reject++;
      if(args.resume) {
        assert.ok(end && eligible && !trap);
        const next=baseline(args,budget+1);
        assert.equal(next.last,a.pc);
        assert.equal(next.pc,a.pc===accept?ref.w.dynamic_base():0x401000);
        assert.deepEqual(other(args,budget+1),next,'resume '+key);
        summary.hits++;
        summary.resumed++;
        assert.equal(trial.w.plane_count(),summary.hits);
      }
      return a;
    }
  }
  assert.fail('scan exceeded bound '+JSON.stringify(args));
}

// Default-off must be checked with an eligible complete scan before
// making any selector call. A zero mask takes 12 blocks plus bridge/CMP.
const zero=baseline({mask:0},14);
assert.equal(zero.pc,accept);
assert.deepEqual(other({mask:0},14),zero);
assert.equal(trial.w.plane_count(),0);
for(let mask=0;mask<64;mask++) for(const mode of ['mixed','inside','clear']) {
  const offset=mask%4;
  const {pc,page}=compare({mask,mode,offset});
  assert.equal(pc,accept);
  const cleared=mode==='clear'?63:mode==='inside'?0:21;
  assert.equal(new DataView(page.buffer,page.byteOffset).getUint32(128+offset+140,true),
               (flag|(mask&~cleared))>>>0);
}
// Exercise the internal goto into 0x7088f0, including the longest scan.
for(const mode of ['mixed','inside','clear','outside','beyond'])
  compare({prefix:true,mode,plane:4});
for(const mode of ['outside','beyond']) for(let plane=0;plane<6;plane++)
  assert.equal(compare({mode,plane}).pc,reject);

for(let offset=0;offset<4;offset++) {
  compare({offset,mode:'cancel'});
  // A non-finite plane after a rejection or in a disabled slot isn't read.
  compare({offset,bad:'late',bits:0x7fc12345,mask:31});
  compare({offset,bad:'late',bits:0x7fc12345,mode:'outside',plane:2});
  for(const bad of ['owner','sphere','plane'])
    assert.equal(typeof compare({offset,bad},false).reason,'string');
  for(const bad of ['aliasPlane','aliasSphere','wrap','index','restart'])
    compare({offset,bad},false);
  for(let start=1;start<6;start++) compare({offset,start},false);
  for(let top=0;top<8;top++) for(const cw of [0x3f,0x13f,0x23f,0x33f,0xf7f])
    compare({offset,top,cw},!top && cw===0x23f);
  for(const radius of [-0,0,-2,1,Infinity,NaN]) compare({offset,radius},Number.isFinite(radius));
  for(const bad of ['special','coordinate','late']){
    for(const bits of [0,0x80000000,1,0x807fffff,0x7f7fffff,0x7f800000,0xff800000,0x7fa01234,0xffc12345])
      compare({offset,bad,bits},(bits&0x7f800000)!==0x7f800000);
  }
  const {range}=compare({offset,dirty:true},false);
  const addr=base+128+offset+140;
  assert.deepEqual([...range.slice(6)],[addr,addr+4]);
  compare({offset,frame:true},false);
  assert.equal(typeof compare({offset,watch:true},false).reason,'string');
}
for(let seed=1;seed<=512;seed++) compare({seed,mask:seed%64,mode:'random',offset:seed%4});
for(const prefix of [false,true]) for(let offset=0;offset<4;offset++) {
  compare({prefix,offset,resume:true,mode:'clear'});
  for(let plane=0;plane<6;plane++)
    compare({prefix,offset,resume:true,mode:'outside',plane});
}
assert.equal(summary.resumed,56);
assert.ok(summary.traps && summary.hits && summary.accept && summary.reject);
console.log(JSON.stringify(summary));
