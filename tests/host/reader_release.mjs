import assert from 'node:assert/strict';
import {dest,get,bytes,invoke,slot,allocations,releases,rt} from './stream_fixture.mjs';

const p=dest+4096;
invoke(0xb48600,0x401000); // NiStream registry critical section
for (const [ctor,table] of [[0x7b7140,0xa4b2c4],[0x7b8220,0xa4b2d8],
                            [0x7b90e0,0xa4b318],[0x7b9a90,0xa4b328],[0x7baf00,0xa4b338]]) {
  for (const flags of [0,1]) {
    bytes.fill(0,p,p+2048);
    const before=rt.stats().criticalSections;
    if (ctor===0x7b7140) allocations.push([p+4096,0x94],[p+5120,0x210]);
    assert.equal(invoke(p,ctor),p);
    assert.equal(get(p),table);
    assert.equal(rt.stats().criticalSections,before+1);
    if (ctor===0x7b7140) releases.push(p+5120,p+4096,0,0,0);
    if (ctor===0x7b8220) releases.push(0,0);
    if (flags) releases.push(p);
    assert.equal(slot(p,0,flags),p);
    assert.equal(get(p),0xa4b2b4);
    assert.equal(rt.stats().criticalSections,before);
    assert.deepEqual([allocations.length,releases.length],[0,0]);
  }
}
console.log('five image readers release their critical sections and honor deletion flags');
