import assert from 'node:assert/strict';
import {dest as node,put,get,slot} from './stream_fixture.mjs';

const a=node+1024,b=a+64,info=b+64;
put(node,0xa5b980);
put(node+0x280,0);
put(a+4,3);
put(b+4,5);
for (const [pointer,refsA,refsB] of [[a,4,5],[a,4,5],[b,3,6],[0,3,5]]) {
  slot(node,31,pointer);
  assert.equal(slot(node,30),pointer);
  assert.equal(get(a+4),refsA);
  assert.equal(get(b+4),refsB);
}
for (const [raw,normalized] of [[0,3],[1,3],[2,3],[3,0]]) {
  slot(node,33,raw);
  assert.equal(slot(node,32),raw);
  assert.equal(slot(node,34),normalized);
}
for (const [mode,value] of [[1,1],[0,3],[4,3],[2,1]]) {
  slot(node,35,mode);
  assert.equal(slot(node,32),value);
}
put(node+0x288,0);
slot(node,29,123,42);
assert.equal(slot(node,27),0);
assert.equal(slot(node,28),0);
put(node+0x288,info);
put(info+12,0xcccccccc);
slot(node,29,0x12345678,0xabcdef12);
assert.equal(slot(node,27),0x12345678);
assert.equal(slot(node,28),0xef12);
assert.equal(get(info+12),0xccccef12);
put(node+0x300,info);
assert.equal(slot(node,39),info);
assert.equal(slot(node,40),0x12345678);
