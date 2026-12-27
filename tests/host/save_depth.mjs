// Save preview depth buffer. Test the actual factory, its NiRTTI check,
// resource accounting, and cleanup after the renderer rejects a format.
import assert from 'node:assert/strict';
import {dest as buf,bytes,get,put,slot,cdecl,allocations,releases} from './stream_fixture.mjs';

const format=buf+64,renderer=buf+256;
const create=()=>cdecl(0x702cc0,17,9,0,format);
const counts=()=>[get(0xb48420),get(0xb48424)];
put(0xae8000,0);
const before=counts();
put(format+4,14);
assert.equal(create(),0);
bytes[format+1]=32;
put(format+4,15);
allocations.push([buf,24]);
assert.equal(create(),buf);
assert.deepEqual([get(buf),slot(buf,1),get(buf+8),get(buf+12),get(buf+16),get(buf+20)],
  [0xa3b050,0xb48428,17,9,0,612]);
assert.deepEqual(counts(),[before[0]+612,before[1]+4096-612]);
put(0xae8000,renderer);
put(renderer,0xa36bf0);
assert.equal(slot(buf,21,0)&255,0);
put(buf+16,1);
assert.equal(slot(buf,21,0)&255,1);
put(buf+16,0);
releases.push(buf);
slot(buf,0,1);
assert.deepEqual(counts(),before);
assert.deepEqual([get(buf-4),get(buf+24)],[0xcdcdcdcd,0xcdcdcdcd]);
assert.deepEqual(releases,[]);
console.log('save depth format, renderer check, aligned byte accounting and release passed');

// Cached D3DFMT_UNKNOWN forces the DX9 surface factory to fail. The outer
// factory must delete the newly allocated wrapper without charging bytes.
put(format+12,0);
allocations.push([buf,24]);
releases.push(buf);
assert.equal(create(),0);
assert.deepEqual(allocations,[]);
assert.deepEqual(releases,[]);
assert.deepEqual(counts(),before);
console.log('rejected DX9 depth surface releases its wrapper exactly once');
