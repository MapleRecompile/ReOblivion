import assert from 'node:assert/strict';
import {dest as collector,put,get,bytes,slot,invoke} from './stream_fixture.mjs';

const bodies=collector+512,flags=bodies+16,info=flags+16,contact=info+96;
const a=contact+64,b=a+32,rootA=b+32,owner=rootA+64,rootB=owner+128;
bytes.fill(0,collector,rootB+64);
assert.equal(invoke(collector,0x7a28d0,0),collector);
assert.deepEqual([get(collector),get(collector+16),get(collector+24)],
                 [0xa483c4,collector+32,0x80000008]);
const counts=()=>[0x1a8,0x1b4,0x1c0].map(i=>get(collector+i));
for (const [offset,ptr] of [[0x1a4,bodies],[0x1b0,flags],[0x1bc,info]]) {
  put(collector+offset,ptr);
  put(collector+offset+8,0x80000002);
}
put(owner+4,0x30080);
put(a+4,13);
put(b+4,37);
put(a+12,rootA);
put(b+12,rootB);
put(rootB+16,owner-rootB);
put(contact+32,a);
put(contact+36,b);
for (let i=0;i<8;i++) put(contact+4*i,0x3f800000+i);
slot(collector,1,contact);
assert.deepEqual(counts(),[1,1,1]);
assert.deepEqual([get(bodies),get(flags),get(owner+4)],[owner,0,0x40080]);
assert.deepEqual(bytes.slice(info,info+32),bytes.slice(contact,contact+32));
assert.deepEqual([32,36,40,44].map(i=>get(info+i)),[rootA,13,rootB,37]);
// A repeated body advances a marked entry without taking another reference.
put(flags,1);
put(contact,0);
slot(collector,1,contact);
assert.deepEqual(counts(),[1,1,1]);
assert.deepEqual([get(flags),get(owner+4),get(info)],[2,0x40080,0x3f800000]);
// The layer test is independent of the owner list. Both matching contacts
// append 48-byte inline records even though the owner was already retained.
const sphere=rootB+64;
assert.equal(invoke(sphere,0x7d3c70,0x3f800000),sphere);
put(a,sphere);
put(b,sphere);
assert.equal(get(collector+20),0);
for (const [type,layer,index] of [[0,0x54,0],[1,0x15,1]]) {
  bytes[owner+0x2c]=type;
  put(owner+0x30,layer);
  slot(collector,1,contact);
  const dst=collector+32+48*index;
  assert.equal(get(collector+20),index+1);
  assert.deepEqual(bytes.slice(dst,dst+32),bytes.slice(contact,contact+32));
  assert.deepEqual([32,36,40,44].map(i=>get(dst+i)),[rootA,0,rootB,37]);
  assert.equal(get(owner+4),0x40080);
}
for (let i=0;i<2;i++) {
  slot(collector,2);
  assert.deepEqual(counts(),[0,0,0]);
  assert.equal(get(owner+4),0x30080);
}
slot(collector,0,0);
console.log('body contact collector retains roots and leaf keys and balances shared owner references');
