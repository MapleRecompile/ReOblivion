// Run against a fresh Wasm instance, before any guest code or host writes.
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFile } from 'node:fs/promises';

const [wasm, json] = process.argv.slice(2);
assert(wasm && json, 'usage: node tests/initializers.mjs client.wasm initializers.json');
const meta = JSON.parse(await readFile(json, 'utf8'));
const { layout, tls, stages } = meta;
assert.equal(meta.schema, 1);
const { instance } = await WebAssembly.instantiate(await readFile(wasm), {});
const api = instance.exports;
const origin = api.guest() >>> 0;
assert(origin + layout.guestBytes <= api.memory.buffer.byteLength, 'guest arena unavailable');
const bytes = new Uint8Array(api.memory.buffer, origin, layout.guestBytes);
const view = new DataView(bytes.buffer, origin, bytes.length);
const u32 = va => view.getUint32(va, true);
const hash = (va, n) => createHash('sha256').update(bytes.subarray(va, va + n)).digest('hex');
const base = Number(meta.module.mappedBase);
const size = meta.module.size;
const tebStart = Number(layout.regions.tebTls.startVA);
const tebEnd = Number(layout.regions.tebTls.endVA);
const stride = layout.tebTlsStride;

function checkImage(name) {
  const stage = stages[name];
  for (const section of meta.sections) {
    assert.equal(hash(base + section.rva, section.size), stage.sections[section.name],
      name + ' ' + section.name);
  }
  assert.equal(hash(base, size), stage.sha256, name + ' complete mapped image');
}

// Poison BSS and padding so a missing zero-fill cannot pass by accident.
bytes.fill(0xa5, base, base + size);
bytes.fill(0xa5, tebStart, tebEnd);
api.initialize_sections();
checkImage('initialize');
api.bind_imports();
checkImage('bind');
for (const [address, target] of meta.imports) assert.equal(u32(address), target);
assert.equal(hash(tls.templateVA, tls.bytes), tls.sha256);
assert.equal(tls.threads.length, layout.threadSlots);
assert.equal(tebStart + stride * layout.threadSlots, tebEnd);
// The pinned image already contains a zero TLS index. Force a visible write.
view.setUint32(tls.indexVA, 0xdeadbeef, true);
for (const [slot, thread] of tls.threads.entries()) {
  const teb = tebStart + slot * stride;
  const result = api.init_tls(slot);
  assert.equal(teb, thread.teb);
  if (result !== undefined) assert.equal(result >>> 0, teb);
  assert.equal(u32(tls.indexVA), 0);
  assert.equal(u32(teb), 0xffffffff);
  assert.equal(u32(teb + 4), Number(layout.regions.stacks.startVA) + (slot + 1) * layout.stackStride);
  assert.equal(u32(teb + 8), thread.stackBase - layout.stackReserve);
  assert.equal(u32(teb + 0x18), teb);
  assert.equal(u32(teb + 0x2c), teb + tls.vectorOffset);
  assert.equal(u32(teb + tls.vectorOffset), teb + tls.templateOffset);
  assert.equal(hash(teb + tls.templateOffset, tls.bytes), tls.sha256);
}
// Out-of-range thread numbers must not clear either neighboring allocation.
const neighbors = [tebStart - stride, tebEnd];
const previous = neighbors.map(va => hash(va, stride));
for (const slot of [layout.threadSlots, 0xffffffff]) {
  const result = api.init_tls(slot);
  if (result !== undefined) assert.equal(result, 0);
}
assert.deepEqual(neighbors.map(va => hash(va, stride)), previous);
for (const thread of tls.threads) assert.equal(hash(thread.teb, stride), thread.sha256);
checkImage('tls');
console.log('Initialized', size, 'bytes,', meta.imports.length, 'imports,', layout.threadSlots, 'threads');
