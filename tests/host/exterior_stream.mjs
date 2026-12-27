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

// The indexed variant shifts the pointer accessors by one slot and
// checks the requested count before touching the element storage.
const owner=node+2048,request=owner+1024,descriptor=request+640;
put(owner,0xa5bbd8);
put(owner+0x300,0);
assert.equal(slot(owner,26,0),0);
slot(owner,43,0x12345678,6);
assert.equal(slot(owner,42),0);
put(request+0x208,descriptor);
put(descriptor+8,7);
assert.equal(slot(owner,26,request),0);
put(owner+0x300,info);
put(info+12,0xaaaa0000);
slot(owner,43,0x12345678,0xbeef0006);
assert.equal(slot(owner,41),0x12345678);
assert.equal(slot(owner,42),6);
assert.equal(get(info+12),0xaaaa0006);
assert.equal(slot(owner,26,request),0);
assert.equal(get(info+8),0x12345678);
assert.equal(get(info+12),0xaaaa0006);
