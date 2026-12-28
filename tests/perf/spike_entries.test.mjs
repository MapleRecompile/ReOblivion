import assert from 'node:assert/strict';
import test from 'node:test';
import {compare,verifyCopy} from '../../tools/perf/spike_entries.mjs';

const input={baseline:'base',minimum:8,added:[0x401010],existing:[0x401020],excluded:[0x401030]};
function mock(hash,modify=()=>{}) {
  const memory={buffer:new ArrayBuffer(16384)};
  const words=new Uint32Array(memory.buffer);
  let pc,calls=0;
  function run(n) {
    assert.equal(n,1);
    assert.ok([...input.added,...input.existing].includes(pc));
    modify(words);
    if(++calls%2===0) throw new WebAssembly.RuntimeError('test trap');
    return 0;
  }
  return {hash,calls:()=>calls,w:{memory,enter:value=>{pc=value;},regs:()=>0,cpu_bytes:()=>256,
    initialize_sections(){},bind_imports(){},guest:()=>8192-0x9000000,
    last:()=>pc,pc:()=>0xdeadbeef,stop_reason:()=>0,[hash==='base'?'run':'run_prefix']:run}};
}

test('one-block trials never follow the next PC and count matching traps',()=>{
  const a=mock('base'),b=mock('trial');
  const result=compare(input,a,b);
  assert.equal(a.calls(),16);
  assert.equal(b.calls(),16);
  assert.equal(result.added.complete,4);
  assert.equal(result.existing.traps,4);
});

test('trap, CPU and memory mismatches always fail',()=>{
  for(const [field,modify] of [
    ['reason',()=>{throw new WebAssembly.RuntimeError('changed trap');}],
    ['cpu',words=>{words[7]++;}],['scratch',words=>{words[2048]++;}]
  ]) assert.throws(()=>compare(input,mock('base'),mock('trial',modify)),new RegExp('mismatch: '+field));
  assert.throws(()=>compare(input,mock('base'),mock('trial',()=>{throw new TypeError('bad run');})),/bad run/);
});

test('standalone candidate uses run and still verifies the independent baseline',()=>{
  const b=mock('trial');
  b.w.run=b.w.run_prefix;
  delete b.w.run_prefix;
  assert.equal(compare(input,mock('base'),b).entry,'run');
  assert.equal(b.calls(),16);
  assert.throws(()=>compare({...input,baseline:'other'},mock('base'),b));
});

test('bounded copy checks both directions, all alignments and the ninth word',()=>{
  const base=0x9000000;
  for(let k=0;k<8;k++) {
    const obj=base+(k>>1),delta=k&1?-4:4;
    const words=new Map(),regs=new Uint32Array(16);
    regs.set([obj+0x170,0,0,0,base+4096+k,0,0xad0b10+9*delta,base]);
    regs[15]=k&1;
    for(let i=0;i<9;i++) words.set(0xad0b10+i*delta,i).set(obj+0x14c+i*delta,i);
    for(let i=0;i<3;i++) words.set(0xb482d0+i*4,19+i).set(obj+0x170+i*4,19+i);
    const read=addr=>{assert.ok(words.has(addr));return words.get(addr);};
    verifyCopy(read,regs,base,k);
    words.set(obj+0x14c+8*delta,42);
    assert.throws(()=>verifyCopy(read,regs,base,k));
  }
});
