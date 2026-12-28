// Stack-only blocks. Compare the paired exports or two ordinary modules.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

function setup({w,hash},paired) {
  w.initialize_sections();
  w.bind_imports();
  const guest=new DataView(w.memory.buffer,w.guest());
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const run=paired?w.run_prefix:w.run;
  function replay(pc,sp,seed,budget) {
    w.enter(pc);
    regs.set([seed,seed+1,seed+2,seed+3,sp,seed+5,seed+6,seed+7]);
    const start=Math.min(Math.max(0,sp-12),w.capacity()-32);
    const bytes=new Uint8Array(guest.buffer,guest.byteOffset+start,32);
    for(let i=0;i<32;i++) bytes[i]=(seed+i*19)&255;
    let result;
    try { result=run(budget); }
    catch(error) {
      if (!(error instanceof WebAssembly.RuntimeError)) throw error;
      result='trap';
    }
    return {result,pc:w.pc(),last:w.last(),stop:w.stop_reason(),cpu:cpu.slice(),memory:bytes.slice()};
  }
  return {replay,hash,end:guest.byteLength,capacity:w.capacity()};
}
const base=await load(process.argv[2]);
const a=setup(base,false);
const b=setup(process.argv[3]?await load(process.argv[3]):base,!process.argv[3]);
assert.equal(a.capacity,b.capacity);
const addresses=[0xfffc,0xffff,0x10000,0x10001,0x10007,0x10008,a.capacity-8,
  ...Array.from({length:16},(_,i)=>0x9000100+i)];
if(a.end===b.end) addresses.push(a.end+8);
let checks=0,traps=0;
for(const pc of [0x402bb0,0x6dffc3,0x6e0446]) for(const sp of addresses)
  for(const seed of [0,1,0x7fffffff,0x80000000,0xffffffff]) for(const budget of [0,1]) {
    const ref=a.replay(pc,sp,seed,budget);
    const actual=b.replay(pc,sp,seed,budget);
    assert.deepEqual(actual,ref,`pc=${pc.toString(16)} esp=${sp.toString(16)} n=${budget}`);
    if (ref.result==='trap') traps++;
    else if (budget) {
      assert.equal(ref.last,pc);
      if (pc===0x402bb0) assert.equal(ref.pc,0x401ec0);
    }
    checks++;
  }
let hooks=0;
if (!process.argv[3] && (base.hash==='dbddf903a0b88f03a9aeb31711eb66fd28c17cd055a6e7c1edd2748d0429dbd9' ||
    base.hash==='730255c1f21b4b1df52ff0ee82b23870779c426e59ecb4ad2f823cd7b90738bc')) {
  // Private fields located in this artifact's recomp_store_hooks disassembly.
  const w=base.w;
  assert.equal(w.guest()+w.capacity(),1080994624);
  const ctrl=new Uint32Array(w.memory.buffer,1080994624,8);
  for(const sp of [0x9000100,0x9000101,0x9000107])
    for(const address of [sp-9,sp-8,sp-5,sp-4,sp-1,sp]) for(const dirty of [0,1]) {
      const states=[a,b].map(context=>{
        ctrl.set([address,1,dirty,0,sp-16,32,0xffffffff,0]);
        try {
          const state=context.replay(0x402bb0,sp,0x12345678,1);
          const trap=sp-8<=address && address<sp;
          assert.equal(state.result,trap?'trap':0);
          // Match the compiled reference: at a first-word watch, the EBX
          // bytes are visible but ESP still holds the entry value.
          const first=trap && address>=sp-4;
          const esp=new DataView(state.cpu.buffer).getUint32(16,true);
          assert.equal(esp,first?sp:sp-8);
          const mem=new DataView(state.memory.buffer);
          assert.equal(mem.getUint32(8,true),0x1234567b);
          assert.equal(mem.getUint32(4,true),first?0xfdead7c4:0x402bb6);
          if(dirty && !trap) assert.deepEqual([...ctrl.slice(6)],[sp-8,sp]);
          return [state,ctrl.slice()];
        } finally {ctrl.fill(0)}
      });
      assert.deepEqual(...states);
      hooks++;
    }
}
console.log(JSON.stringify({checks,traps,hooks,base:a.hash,trial:b.hash}));
