import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const [wasm, profile] = process.argv.slice(2);
const {instance: {exports: {plain, slots}}} = await WebAssembly.instantiate(readFileSync(wasm));
const zones = JSON.parse(readFileSync(0));
let checked = 0;
for (const [key, pcs] of Object.entries(zones)) {
  for (let pc = +key; pc < +key + 512; pc++) {
    const expected = pcs.includes(pc) ? pc : 0;
    assert.equal(plain(pc), expected);
    assert.equal(slots(pc), expected);
    checked++;
  }
}

// The profile is a histogram. Shuffle deterministically, without claiming to
// reproduce actual branch history, translated instructions or frame times.
const stream = [];
for (const rows of Object.values(JSON.parse(readFileSync(profile)).edges)) {
  for (const [, pc, , n] of rows) {
    if (zones[pc & ~511]?.includes(pc)) for (let i=0; i<n; i++) stream.push(pc);
  }
}
assert.ok(stream.length);
let seed = 12345;
for (let i=stream.length-1; i>0; i--) {
  seed = (Math.imul(seed, 1664525)+1013904223) >>> 0;
  const j = seed % (i+1);
  [stream[i], stream[j]] = [stream[j], stream[i]];
}
function elapsed(fn) {
  const start = performance.now();
  for (const pc of stream) fn(pc);
  return performance.now()-start;
}
const deltas = [];
for (let i=0; i<26; i++) {
  const diff = i%2 ? elapsed(plain)-elapsed(slots) : -elapsed(slots)+elapsed(plain);
  if (i>=5) deltas.push(diff);
}
console.log({checked, samples:stream.length, medianPlainMinusSlotsMs:deltas.sort((a,b)=>a-b)[10]});
