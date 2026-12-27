import assert from 'node:assert/strict';
import {bytes,dest,put,get,slot,invoke,releases} from './stream_fixture.mjs';

const owner=dest+16,child=dest+128,queue=dest+256;
function init(table) {
  bytes.fill(0,dest,dest+512);
  put(owner,table);
}

for (const table of [0xa01d48,0xa01e9c]) for (const flags of [0,1]) {
  init(table);
  put(owner+4,4);
  put(owner+8,child);
  releases.push(child);
  if (flags) releases.push(owner);
  assert.equal(slot(owner,0,flags),owner);
  assert.equal(get(owner),0xa01d48);
  assert.deepEqual(releases,[]);
}

for (const [table,type] of [[0xa24584,0xb49cdc],[0xa245e4,0xae1200]]) {
  init(table);
  assert.equal(slot(owner,1),type);
  for (const flags of (table===0xa24584?[0,1]:[0,1,2,3])) {
    init(table);
    put(owner-4,2);
    put(owner+16,table);
    const base=flags&2?owner-4:owner;
    if (flags&1) releases.push(base);
    assert.equal(slot(owner,0,flags),base);
    assert.equal(get(owner),0x9fba10);
    assert.equal(get(owner+16),flags&2?0x9fba10:table);
    assert.deepEqual(releases,[]);
  }
}
init(0xa24584);
for (const state of [0,1,2,3,4,5]) {
  put(owner+8,state);
  assert.equal(slot(owner,21)&255,Number(state===3 || state===4));
}

init(0xa245e4);
invoke(0xae1180,0x401000);
put(0xae1100,queue);
put(0xae1104,4);
put(0xae1108,0);
put(owner+12,child);
put(child+4,2);
assert.equal(slot(owner,21)&255,1);
assert.deepEqual([get(owner+12),get(child+4),get(queue),get(0xae1108)],[0,1,owner,1]);
assert.equal(slot(owner,19)&255,1);
assert.deepEqual([get(0xae1108),get(0xae11fc),get(0xae11f8)],[1,0,0]);
console.log('Grass map release and task RTTI, status, deletion, references and queue deduplication passed');
