// Run the three stack adapters from the original vtables. An existing
// ret 4/8 block stands in for the nested collector so its args can be
// observed before the caller reuses its frame.
import assert from 'node:assert/strict';
import {bytes,get,put,obj,v,w,r} from './stream_fixture.mjs';

const outer=obj,inner=obj+128,table=obj+256,hit=obj+384;
const floats=(p,n)=>new Float32Array(v.buffer,v.byteOffset+p,n);
for (const [base,offset,ret] of [[0xa4d5c0,8,0x4012f4],[0xa4d5c8,32,0x4012f4],[0xa4d5d0,8,0x41458c]]) {
  const pair=offset===8 && ret===0x41458c;
  bytes.fill(0,outer,hit+48);
  put(outer,base);
  put(outer+offset,inner);
  put(outer+4,0x12345678);
  put(inner,table);
  put(inner+4,0x40000001);
  put(table+4,ret);
  floats(outer+16,4).set([3,4,5,0]);
  floats(hit,8).set([10,20,30,1,0,1,0,-2]);
  put(hit+32,11);
  put(hit+36,33);
  const original=bytes.slice(hit,hit+48);
  w.enter(get(base+4));
  const sp=r[4];
  r[1]=outer;
  put(sp+4,pair?11:hit);
  if (pair) put(sp+8,33);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),ret);
  assert.equal(r[1],inner);
  const arg=get(r[4]+4);
  if (pair) {
    assert.deepEqual([arg,get(r[4]+8)],[33,11]);
  } else {
    assert.equal(arg%16,0);
    assert.deepEqual([...floats(arg,3)],offset===8?[10,18,30]:[4,12,20]);
    assert.deepEqual([...floats(arg+16,4)],[-0,-1,-0,-2]);
    assert.deepEqual([get(arg+32),get(arg+36)],[33,11]);
  }
  assert.equal(w.run(4),1);
  assert.equal(r[4],sp+(pair?12:8));
  assert.equal(get(outer+4),pair?0x12345601:0x40000001);
  assert.deepEqual(bytes.slice(hit,hit+48),original);
}
console.log('reversed point, cast and pair callbacks forward arguments and copy collector state');
