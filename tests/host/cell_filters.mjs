import assert from 'node:assert/strict';
import {cdecl,dest as ref,put} from './stream_fixture.mjs';

// Each callback returns a bool in AL, leaving both arguments on the stack.
for (const pc of [0x55b0c0,0x6158a0,0x61f990,0x61faf0,0x635630,0x635ab0,0x63f080])
  assert.equal(cdecl(pc,0,0)&255,0,pc.toString(16));

for (const pc of [0x635630,0x635ab0]) {
  assert.equal(cdecl(pc,ref,ref)&255,0);
  for (const flags of [1<<5,1<<14]) {
    put(ref+8,flags);
    assert.equal(cdecl(pc,ref,0)&255,0);
  }
}
put(ref+8,1<<11);
assert.equal(cdecl(0x635630,ref,0)&255,0);
put(ref+8,0);
assert.equal(cdecl(0x635630,ref,0)&255,1);
put(ref+0x100+0x58,0);
// A null context field branches to 006356A9 (AL=1).
assert.equal(cdecl(0x635630,ref,ref+0x100)&255,1);
console.log('Seven cell callbacks returned through cdecl with the expected AL');
