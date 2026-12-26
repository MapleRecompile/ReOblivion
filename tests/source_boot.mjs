// Exercise the sealed, dependency-free client. Nothing is fetched or imported.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { join } from 'node:path';

const bytes = await readFile(join(process.argv[2] ?? 'build/web', 'oblivion.wasm'));
assert.ok(WebAssembly.validate(bytes));
const module = await WebAssembly.compile(bytes);
assert.deepEqual(WebAssembly.Module.imports(module), []);
const { exports: w } = await WebAssembly.instantiate(module, {});
assert.equal(w.probe_version(), Number(process.argv[3] ?? 1));
assert.equal(w.module_count(), 1);
const info = new Uint32Array(w.memory.buffer, w.module_table(), 3);
assert.deepEqual([...info], [0x400000, 0x759000, 0x9641bc]);
const regs = new Uint32Array(w.memory.buffer, w.regs(), 8);
const mem = new DataView(w.memory.buffer, w.guest(), w.capacity());
const get = va => mem.getUint32(va, true);
const put = (va, value) => mem.setUint32(va, value, true);
w.initialize_sections();
w.bind_imports();

const [budget, returned, host, unknown, invalid] = [0, 1, 2, 3, 4];
w.enter(0x5101e0);
const top = regs[4];
put(top + 4, 0xabcdef00);
assert.equal(w.run(2), returned);
assert.equal(regs[0], 0xf);
assert.equal(regs[4], top + 4);
w.enter(0x4f00b0);
put(top + 4, 0x18401);
put(top + 8, 0x1840b);
put(0x18401, 0x12345678);
assert.equal(w.run(2), returned);
assert.equal(get(0x1840b), 0x12345678);
w.enter(0x61c110);
regs[1] = 0x18400;
put(top + 4, 0xffc00007);
put(0x18648, 0x40000000);
assert.equal(w.run(2), returned);
assert.equal(get(0x18648), 0xffc00007);
assert.equal(regs[4], top + 8);
w.enter(0x5d30d0);
put(0xadd338, 0x40000000);
put(0xadd588, 0x40400000);
for (const next of [0x53bd30, 0x5d30db, 0x20000]) {
  assert.equal(w.run(1), budget);
  assert.equal(w.pc(), next);
}
assert.equal(w.run(1), returned);
assert.equal(w.st0(), 6);
assert.equal(regs[4], top + 4);

w.enter(0x9641bd);
assert.equal(w.run(1), unknown);
w.enter(0xc00671);
assert.equal(w.run(1), invalid);
w.enter(0);
assert.equal(w.run(1), invalid);
// A larger stack allocation takes the loop, with one iteration per dispatch budget.
w.enter(0x9620e0);
regs[0] = 0x3010;
assert.equal(w.run(3), budget);
assert.equal(w.pc(), 0x9620fa);
assert.equal(w.run(10), returned);
assert.equal(regs[4], top + 4 - 0x3010);

// Reset the input mapping before the real entry probe.
w.initialize_sections();
w.bind_imports();
w.enter(info[2]);
const trace = [];
for (const expected of [0x9641bc, 0x966478, 0x9641c8, 0x9620e0, 0x9620e7, 0x9641d4]) {
  assert.equal(w.pc(), expected);
  trace.push(expected.toString(16));
  assert.equal(w.run(1), budget);
  assert.equal(w.last(), expected);
}
assert.equal(w.run(1), host);
assert.equal(w.stop_reason(), host);
assert.equal(w.pc(), 0xc00670);
assert.equal(get(0x9eb1b0), w.pc());
assert.equal(get(regs[4]), 0x9641e2);
assert.equal(get(get(regs[4] + 4)), 148);
assert.equal(get(0xe00000), top - 20);
assert.equal(get(get(0xe00000)), 0xffffffff);
assert.equal(get(get(0xe00000) + 4), 0x964530);
console.log(JSON.stringify({ trace, reason: 'needs-host', api: 'KERNEL32.GetVersionExA',
  stub: w.pc().toString(16), continuation: get(regs[4]).toString(16), version: w.probe_version() }));
