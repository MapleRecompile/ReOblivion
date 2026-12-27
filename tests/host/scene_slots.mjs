import assert from 'node:assert/strict';
import {bytes,put,slot,dest} from './stream_fixture.mjs';

const obj=dest,other=obj+512,a=other+512,b=a+48;
bytes.fill(0,obj,b+48);
for (const table of [0xa3dd68,0xa3ae20,0xa43d00,0xa429e0,0xa40d68]) {
  put(obj,table);
  put(other,table);
  assert.equal(slot(obj,11,other)&255,1,table.toString(16));
}
put(obj,0xa3dd68);
put(other,0xa3dd68);
put(obj+12,a);
put(other+12,b);
bytes.set([65,0],a);
bytes.set([66,0],b);
assert.equal(slot(obj,11,other)&255,0);
bytes[b]=65;
assert.equal(slot(obj,11,other)&255,1);

const keys=(table,channel)=>{
  put(obj,table);
  return [39,40,41,42,43].map(i=>slot(obj,i,channel)&255);
};
for (const [ptr,v] of [[a,10],[b,20]]) {
  put(ptr+8,v+1);
  put(ptr+16,v+2);
  put(ptr+12,v+3);
  bytes[ptr+20]=v+4;
}
put(obj+16,0);
assert.deepEqual(keys(0xa43d00,0),[0,0,5,0,0]);
put(obj+16,a);
assert.deepEqual(keys(0xa43d00,0),[11,12,5,13,14]);
put(obj+24,a);
put(obj+28,b);
assert.deepEqual(keys(0xa429e0,0),[11,12,1,13,14]);
assert.deepEqual(keys(0xa429e0,1),[21,22,0,23,24]);
assert.deepEqual(keys(0xa429e0,2),[0,0,6,0,0]);
// NiFloatInterpolator::GetChannelPosed. A cached finite value only
// counts without a key data object. -FLT_MAX is the invalid sentinel.
put(obj,0xa40d68);
put(obj+16,0);
for (const [value,posed] of [[0xff7fffff,0],[0,1],[0x3f800000,1],[0xbf800000,1]]) {
  put(obj+12,value);
  assert.equal(slot(obj,44,0)&255,posed);
}
put(obj+16,a);
assert.equal(slot(obj,44,0)&255,0);
put(obj,0xa40288);
assert.equal(slot(obj,6,0,0,0,0)&65535,0);
assert.equal(slot(obj,11,0,0,0,0,0,0,0),1);
console.log('Scene object comparisons, float, boolean and path channels, and phantom listener returns passed');
