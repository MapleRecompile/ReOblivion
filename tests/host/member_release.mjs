import assert from 'node:assert/strict';
import {dest,bytes,put,get,slot,releases} from './stream_fixture.mjs';

const owner=dest,child=dest+128,live=0xb493c8;
for (const [table,offset] of [[0xa40e2c,8],[0xa4fed8,40]]) {
  for (const refs of [0,1,2]) for (const flags of [0,1]) {
    bytes.fill(0,owner,child+64);
    put(owner,table);
    put(owner+offset,refs?child:0);
    put(child,table);
    put(child+4,refs);
    put(live,10);
    if (refs===1) releases.push(child);
    if (flags) releases.push(owner);
    assert.equal(slot(owner,0,flags),owner);
    assert.equal(get(owner),0x9fba10);
    assert.equal(get(child+4),Math.max(0,refs-1));
    assert.equal(get(child),refs===1?0x9fba10:table);
    assert.equal(get(live),refs===1?8:9);
    assert.equal(releases.length,0);
  }
}
console.log('Both member offsets passed null, shared and last-reference cleanup with both delete flags');
