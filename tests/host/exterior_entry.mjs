import assert from 'node:assert/strict';
import {dest as owner,put,get,slot,bytes,allocations} from './stream_fixture.mjs';

const entry=owner+32,old=owner+64,fresh=owner+96;
for (const table of [0xa58478,0xa583c4,0xa58b94,0xa58bc8]) {
  put(owner,table);
  put(entry,0x12345678);
  put(entry+12,0x87654321);
  for (const [previous,next] of [[0,fresh],[old,fresh],[old,old],[old,0],[0,0]]) {
    put(entry+4,0);
    put(entry+8,previous);
    // The caller owns a temporary reference on entry. Assignment consumes
    // it even when the old and incoming pointers already match.
    put(old+4,4);
    put(fresh+4,4);
    if (next) put(next+4,5);
    slot(owner,3,entry,6618,next);
    assert.equal(get(entry+4),6618);
    assert.equal(get(entry+8),next);
    for (const p of [old,fresh])
      assert.equal(get(p+4),4+Number(p===next)-Number(p===previous));
    assert.equal(get(entry),0x12345678);
    assert.equal(get(entry+12),0x87654321);
  }
}

// With the copy flag set, even an empty key owns a distinct buffer.
const key=owner+128,owned=owner+256;
put(owner+0x10,1);
for (const text of [[],[65,0xfe,97]]) {
  const data=[...text,0];
  bytes.set(data,key);
  put(entry+8,0);
  allocations.push([owned,data.length]);
  slot(owner,3,entry,key,0);
  assert.equal(allocations.length,0);
  assert.equal(get(entry+4),owned);
  bytes[key]^=0xff;
  assert.deepEqual(Array.from(bytes.slice(owned-1,owned+data.length+1)),[0xcd,...data,0xcd]);
}
