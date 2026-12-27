import assert from 'node:assert/strict';
import {dest as node,put,get,slot,bytes} from './stream_fixture.mjs';

const read=p=>[0,4,8,12].map(i=>get(node+p+i));
for (const table of [0xa5f468,0xa5f540]) {
  bytes.fill(0xcc,node,node+0x298);
  put(node,table);
  const sphere=[0x47634a80,0xc78abfff,0x44e3df0a,0x4473f3ac];
  slot(node,39,...sphere);
  assert.equal(slot(node,41),node+0x284);
  assert.deepEqual(read(0x284),sphere);
  assert.deepEqual(read(0x108),sphere);
  assert.equal(get(node+0x294),0xcccccccc);
  assert.equal(get(node+0x118),0xcccccccc);
  slot(node,40,0x12345678);
  assert.equal(get(node+0x280),0xcccc5678);
  slot(node,40,0);
  if (table===0xa5f540) {
    for (const i of [33,34]) {
      bytes.fill(0,node+0x108,node+0x118);
      slot(node,i,0);
      assert.deepEqual(read(0x108),sphere);
      assert.deepEqual(read(0x284),sphere);
    }
  }
}
