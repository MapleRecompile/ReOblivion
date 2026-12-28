// Compare an entire high-frequency block, including its absolute destinations.
// Only run on fresh instances whose store-hook offsets were checked in LLVM.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {createHash} from 'node:crypto';
import {join} from 'node:path';

async function compile(dir) {
  const bytes=readFileSync(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(bytes).digest('hex');
  assert.equal(hash,JSON.parse(readFileSync(join(dir,'objects.json'))).wasm.sha256);
  return {hash,module:await WebAssembly.compile(bytes)};
}

const base=await compile(process.argv[2]),trial=await compile(process.argv[3]);
assert.equal(base.hash,'d8300c31d25649b5425a759a1aaa6086d89ab307fa9ce464c9de91ad1e7a110e');
const paired=trial.hash==='f1f124dc498ac85bcfa8ca7218c8af102140807bb557190839d67c83177a5a6f';
if (!paired) assert.ok([
  'bc6d388007afceaf544b4f5de5d338075994f7ef0d15b4fe36cc5148ec1e5317',
  'cf9dbf4b29d0f48378cbaa0a852bad92ac59588045e58f6b8d158d9bb00216fc',
  'a3a46f40137a552af4a6e23a0eff19d5d7cc2175051045f1e96197f329e9cc60',
  '298b9184b9df730b0e9306c0586ed82fb6fdbc23e6d8c3d1237144bbbeb8a2e0'
].includes(trial.hash));
const code=readFileSync('generated/post/regions.cpp','utf8').split('void hot_0087eacd(')[1].split('\n}')[0];
const stores=[...code.matchAll(/wr32\((0x[0-9a-f]+)u,/g)].map(m=>Number(m[1]));
const first=0xb52138,end=0xb52420,stack=0x9000100;
assert.ok(stores.length>=60 && Math.min(...stores)===first && Math.max(...stores)===end-4);

function prepare(w,run) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,origin=w.guest();
  assert.equal(origin+w.capacity(),1080994624);
  const guest=new Uint8Array(mem,origin,w.capacity());
  const controls=new Uint32Array(mem,origin+w.capacity(),8);
  const cpu=new Uint8Array(mem,w.regs(),w.cpu_bytes()),regs=new Uint32Array(mem,w.regs(),8);
  const ranges=[[0xacf800,0xacf850],[0xb52100,0xb52700],[stack-32,stack+16]];
  return (sp,watch,dirty,seed)=>{
    for (const [lo,hi] of ranges)
      for (let i=lo;i<hi;i++) guest[i]=Math.imul(i^seed,173)>>>4;
    w.enter(0x87eacd);
    for(let i=0;i<8;i++) regs[i]=(i+1)*0x1937221^seed;
    regs[4]=sp;
    controls.set([watch,watch?1:0,+dirty,0,first,end-first,0xffffffff,0]);
    let reason;
    try {reason=run(1);}
    catch(error){
      assert.ok(error instanceof WebAssembly.RuntimeError);
      assert.match(error.message,/unreachable/);
      reason='trap';
    }
    const state={reason,last:w.last(),stop:w.stop_reason(),cpu:cpu.slice(),
      memory:ranges.map(([lo,hi])=>guest.slice(lo,hi)),dirty:controls.slice(6)};
    controls.fill(0);
    return state;
  };
}

let checks=0,traps=0;
for(const offset of [0,1,2,3]) {
  // Wasm traps bypass the C++ stack epilogue. Use fresh instances for
  // each alignment so thousands of deliberate traps cannot exhaust it.
  const original=new WebAssembly.Instance(base.module).exports;
  const candidate=new WebAssembly.Instance(trial.module).exports;
  const a=prepare(original,original.run),b=prepare(candidate,paired?candidate.run_prefix:candidate.run);
  assert.equal(typeof candidate.run_prefix,paired?'function':'undefined');
  // Overlap the saved-register stack first with inputs and then with outputs.
  for (const sp of [stack,0xacf830,0xb526d8,first+20]) {
    for(const dirty of [false,true]) for (const watch of [0,...new Set(stores.map(addr=>addr+offset))]) {
      const args=[sp+offset,watch,dirty,checks+0x13f4];
      const expected=a(...args);
      const actual=b(...args);
      assert.deepEqual(actual,expected,JSON.stringify({checks,sp:args[0],watch,dirty}));
      if (watch) {
        assert.equal(expected.reason,'trap');
        traps++;
      } else {
        assert.equal(expected.reason,0);
        if(dirty) assert.deepEqual([...expected.dirty],[first,end]);
      }
      checks++;
    }
  }
}
console.log({stores:stores.length,checks,traps});
