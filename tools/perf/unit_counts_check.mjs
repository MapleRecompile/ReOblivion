// node tools/perf/unit_counts_check.mjs baseline_dir counts_dir
import assert from 'node:assert/strict';
import {combinedTransformEngine,listMissLeanEngine} from './reference_build.mjs';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';

const args=process.argv.slice(2);
assert.equal(args.length,2,'expected baseline and counts directories');
const {hash:baseline,w:base}=await load(args[0]);
assert.ok([combinedTransformEngine,listMissLeanEngine].includes(baseline));
const {hash:candidate,w:trial}=await load(args[1]);
assert.equal(candidate,baseline===listMissLeanEngine?
  '23d68dc6a27d22e02dc732f538df4f4a2132590c8909e70269f517c8132467df':
  'bb40c83f8016c2cd47c82a21d400d2ed42a1eb3275ca0a4a164797eeb2f1a819');
assert.deepEqual(Object.keys(trial).sort(),[...Object.keys(base),'unit_counts'].sort());
for(const key of ['guest','capacity','regs','cpu_bytes','last_address','stop_address','module_table','dynamic_base'])
  assert.equal(trial[key](),base[key](),key);
assert.notEqual(base.memory.buffer,trial.memory.buffer);
const memory=trial.unit_counts;
assert.ok(memory instanceof WebAssembly.Memory);
assert.ok(memory.buffer instanceof ArrayBuffer);
assert.notEqual(memory.buffer,trial.memory.buffer);
assert.equal(memory.buffer.byteLength,257*65536);
const dispatch=381,ring=1024,mask=0x3fffff;
const words=new Uint32Array(memory.buffer),counts=words.subarray(0,dispatch+1);
const expected=new Uint32Array(counts.length);
const a=probe(base,base.run),b=probe(trial,trial.run);
const guest=w=>Buffer.from(w.memory.buffer,w.guest(),w.capacity());
const original=guest(base),instrumented=guest(trial);
assert.ok(original.equals(instrumented));
assert.deepEqual(counts,expected);
let checks=0,dispatches=0;
function check(pc,reason,unit,budget=1) {
  const label='0x'+pc.toString(16)+' budget '+budget;
  const slot=ring+(expected[dispatch]&mask);
  const before=words[slot];
  const ref=a(pc,1,budget),row=b(pc,1,budget);
  assert.equal(ref.reason,reason,label);
  assert.deepEqual(row,ref,label);
  // null means dispatch was entered but selected no unit. Undefined
  // denotes an early stop or a region handled entirely on the hot path.
  if(unit!==undefined) {
    dispatches++;
    expected[dispatch]++;
    if(unit!==null) expected[unit]++;
  }
  assert.deepEqual(counts,expected,label);
  assert.equal(words[slot],unit===undefined?before:pc,label);
  checks++;
}

// Zero-based unit ordinals in the pinned baseline's function name map.
const call=0x630000,ret=0x99c654,hot=0x87eacd;
check(call,0,undefined,0);
check(hot,0);
check(base.dynamic_base(),2);
check(0xffffffff,4);
check(call,0,164);
check(ret,0,365);
check(call,0,164);
check(hot,0);
// Interior holes still enter their unit. Beyond the last entry only
// the outer dispatch counter advances.
check(0x401001,3,0);
check(0x630001,3,164);
check(0x9d8f56,3,380);
check(0x9e0000,3,null);
assert.deepEqual([...words.slice(ring,ring+7)],[call,ret,call,0x401001,0x630001,0x9d8f56,0x9e0000]);
// Cross both the PC ring boundary and the unsigned counter boundary.
counts[dispatch]=expected[dispatch]=0xffffffff;
check(call,0,164);
check(ret,0,365);
assert.equal(words[ring+mask],call);
assert.equal(words[ring],ret);
assert.ok(original.equals(instrumented),'guest memory differs');
console.log(JSON.stringify({baseline,candidate,checks,dispatches,guestBytes:original.length}));
