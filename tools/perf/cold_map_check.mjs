// Pipe the bounded spike_entries.inventory into this checker with two build directories.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {guarded,measure} from './arena_entries.mjs';
import {guestDiff} from './driver_entries.mjs';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';

const baseline='f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314';
const candidate='c3333469cd908573deabadf79894de3d1960db25ac0eac148f47368501d9fce2';
const inventory='01b419a3f040a6aef7643387d935a9b54a13d594944beff32589f0f9d9abc60e';
const args=process.argv.slice(2);
assert.equal(args.length,2,'expected baseline and candidate directories');
const {added,existing=[],excluded}=JSON.parse(readFileSync(0,'utf8'));
const all=[...added,...existing,...excluded];
assert.ok(added.length && all.every(p=>Number.isInteger(p) && p>=0x401000 && p<=0x9dd94b));
assert.equal(new Set(all).size,all.length);
// A different REP screen could allow an unbounded block even at budget one.
const digest=createHash('sha256').update(JSON.stringify([added,existing,excluded])).digest('hex');
assert.equal(digest,inventory,'unexpected bounded inventory');
function layout(w) {
  return {memory:w.memory.buffer.byteLength,guest:w.guest(),capacity:w.capacity(),
    regs:w.regs(),cpuBytes:w.cpu_bytes(),last:w.last_address(),stop:w.stop_address(),
    modules:w.module_table(),dynamic:w.dynamic_base()};
}
function stepper(w) {
  const step=probe(w,w.run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  let budget;
  const run=guarded(prefix,(pc,k)=>step(pc,k,budget));
  return (pc,k,n)=>{budget=n;return run(pc,k);};
}
let base,trial,enabled,hits,misses,a,b;
async function reset() {
  base=await load(args[0]);
  trial=await load(args[1]);
  assert.equal(base.hash,baseline);
  assert.equal(trial.hash,candidate);
  assert.notEqual(base.w.memory.buffer,trial.w.memory.buffer);
  assert.deepEqual(layout(trial.w),layout(base.w));
  ({cold_enabled:enabled,cold_hits:hits,cold_misses:misses}=trial.w);
  for(const g of [enabled,hits,misses]) {
    assert.ok(g instanceof WebAssembly.Global);
    assert.equal(g.value,0);
    g.value=0;
  }
  a=stepper(base.w);
  b=stepper(trial.w);
}
const guest=w=>Buffer.from(w.memory.buffer,w.guest(),w.capacity());
let expectedHits=0,expectedMisses=0,checks=0;
function compare(pcs,mode,kind,budget=1) {
  assert.equal(enabled.value,mode);
  const result=measure(pcs,(p,k)=>a(p,k,budget),(p,k)=>{
    const row=b(p,k,budget);
    if(p>=0x9e0000 && p<0xa00000 && budget) assert.equal(row.reason,3);
    if(!budget) assert.equal(row.reason,0);
    checks++;
    if(mode && kind==='hit') expectedHits++;
    if(mode && kind==='miss') expectedMisses++;
    if(hits.value!==expectedHits || misses.value!==expectedMisses)
      assert.fail('wrong counters at 0x'+p.toString(16)+' seed '+k+': '+[hits.value,misses.value]+
        ' expected '+[expectedHits,expectedMisses]);
    return row;
  });
  assert.deepEqual(result.errors,[],kind+' budget '+budget+' differences '+JSON.stringify(result.errors.slice(0,5)));
  return result;
}

// The last translated block ends at 0x9dd94d. Stay inside the guest image,
// beyond all translated entries, so the original dispatch must return false.
// Avoid targeting a REP slot even in a trial with a broken tag check.
const slot=pc=>Math.imul(pc,0x9e3779b1)>>>18;
const mapped=new Set(all.map(slot));
assert.equal(mapped.size,all.length);
const holes=new Map();
for(let p=0x9e0000;p<0xa00000 && holes.size<16384;p++)
  if(!holes.has(slot(p))) holes.set(slot(p),p);
assert.equal(holes.size,16384);
const collisions=added.map(p=>holes.get(slot(p)));
const empty=[...holes].filter(([i])=>!mapped.has(i)).map(([,p])=>p);
// A second collision resolves to an actual single-instruction RET rather
// than an unmapped exit. Both PCs use slot 9030 in the pinned module.
const ret=0x99c654,owner=0x576ac9;
assert.ok(added.includes(owner) && !all.includes(ret));
assert.equal(slot(ret),slot(owner));
function compareMemory() {
  const diff=guestDiff(guest(base.w),guest(trial.w));
  assert.deepEqual(diff,[],'guest differences '+JSON.stringify(diff.slice(0,5)));
  return diff;
}
await reset();
const addresses=layout(base.w);
const disabled=compare(added,0,'off');
assert.ok(disabled.complete);
const disabledGuestDiff=compareMemory();
// Individual probes can write elsewhere in guest memory. Start the
// enabled sweep from fresh modules, not the state left by the first sweep.
await reset();
enabled.value=1;
const active=compare(added,1,'hit');
assert.deepEqual(active,disabled);
const activeGuestDiff=compareMemory();
const zeroBudget=compare([added[0],ret,collisions[0]],1,'skip',0);
const stops=compare([0x20000,0xc00000,trial.w.dynamic_base(),0xffffffff],1,'skip');
const fallback=compare([ret],1,'miss');
assert.equal(fallback.complete,8);
const holesChecked=compare(collisions,1,'miss');
const vacant=compare(empty,1,'miss');
assert.equal(holesChecked.other,8*collisions.length);
assert.equal(vacant.other,8*empty.length);
enabled.value=0;
const restored=compare([added[0],ret,collisions[0]],0,'off');
const finalGuestDiff=compareMemory();
console.log(JSON.stringify({baseline,candidate,inventory,addresses,excluded:excluded.length,checks,
  hits:hits.value,misses:misses.value,disabled,active,disabledGuestDiff,activeGuestDiff,
  zeroBudget,stops,ret,owner,fallback,holesChecked,vacant,restored,finalGuestDiff}));
