// Check the optimized conditional continuation with a taken branch,
// cold fallthrough, real Wasm traps and every budget partition.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {test} from 'node:test';

const dir=process.argv[2];
test('deferred flags across zone exits, budget cuts and traps',{
  skip:dir?false:'provide a private defer_state build'
},async()=>checkPair(dir));

async function checkPair(dir) {
  const binary=await readFile(join(dir,'oblivion.wasm'));
  const hash=createHash('sha256').update(binary).digest('hex');
  assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  w.initialize_sections();
  w.bind_imports();
  const base=0x9000000,pc=0x6d810d;
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,15);
  const buffer=new Uint8Array(w.memory.buffer,w.guest()+base,256);
  const end=w.memory.buffer.byteLength-w.guest();
  let steps=0,traps=0;
  function run(fn,start,seed,address,byte,budgets) {
    w.enter(start);
    buffer.fill(0);
    buffer[0x2c]=byte;
    regs[5]=address;
    regs[7]=0xf3;
    for(let i=9;i<15;i++) regs[i]=seed>>i&1;
    return budgets.map(budget=>{
      let status;
      try { status=fn(budget); }
      catch (e) {
        assert.ok(e instanceof WebAssembly.RuntimeError && /out of bounds/i.test(e.message));
        status='trap';
      }
      return {status,pc:w.pc(),last:w.last(),reason:w.stop_reason(),cpu:cpu.slice(),data:buffer.slice()};
    });
  }
  function check(...args) {
    const expected=run(w.run,...args);
    assert.deepEqual(run(w.run_prefix,...args),expected);
    steps+=expected.length;
    traps+=expected.filter(row=>row.status==='trap').length;
    return expected.at(-1);
  }
  for (let seed=0;seed<64;seed++) {
    for (let cut=0;cut<=24;cut++) {
      const out=check(0x6d8100,seed<<9,base,0,[cut,24-cut]);
      assert.equal(out.status,0);
      assert.equal(out.pc,0x6d813b);
    }
    for (const byte of [0,1,127,128,255]) {
      const out=check(pc,seed<<9,base,byte,[1]);
      assert.equal(out.pc,byte?0x6d8115:0x6d8132);
      assert.equal(out.last,pc);
      const continued=check(pc,seed<<9,base,byte,[2]);
      assert.equal(continued.last,out.pc);
    }
    // Invalid rd8 before the tested condition. A trap at the end must
    // not execute if the last block consumed the remaining budget.
    assert.equal(check(pc,seed<<9,end-0x2c,0,[2]).status,'trap');
    assert.equal(check(pc,seed<<9,end-0x2c,0,[0]).status,0);
    // First load succeeds at the end of memory, next loop head traps.
    const address=end-0x2c-1;
    assert.equal(new Uint8Array(w.memory.buffer).at(-1),0);
    assert.equal(check(pc,seed<<9,address,0,[2]).status,0);
    assert.equal(check(pc,seed<<9,address,0,[3]).status,'trap');
  }
  console.log(JSON.stringify({hash,steps,traps}));
}
