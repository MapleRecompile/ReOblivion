import assert from 'node:assert/strict';
import test from 'node:test';
import {compare} from '../../tools/perf/spike_entries.mjs';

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
