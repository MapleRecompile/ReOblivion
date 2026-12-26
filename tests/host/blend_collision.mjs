// Read synthetic collision records on each side of the version 8 cutoff.
import assert from 'node:assert/strict';
import {obj,ctrl,nif,stream,src,put,get,v,invoke,slot,allocations} from './stream_fixture.mjs';

allocations.push([ctrl,100],[obj,40]);
assert.equal(invoke(0,0x752400),ctrl);
assert.equal(invoke(0,0x7108b0),obj);
assert.equal(allocations.length,0);
assert.deepEqual([get(ctrl),slot(ctrl,1),get(ctrl+60),get(ctrl+84),get(ctrl+88),get(ctrl+92),
  get(ctrl+96)],[0xa40830,0xb497ac,0,4,0xbf800000,0xbf800000,0]);
assert.deepEqual([get(obj),slot(obj,1),get(obj+20),get(obj+24),get(obj+28),get(obj+32),get(obj+36)],
  [0xa3c680,0xb48690,0,0x3f800000,8,0,0]);
invoke(stream,0x811150,0);
put(stream+12,src);
put(nif+0x224,src+128);
put(nif+0x228,2);
for (const version of [7,8,11]) {
  put(nif+4,version);
  put(nif+0x22c,0);
  put(nif+0x230,0);
  put(stream+16,0);
  put(stream+20,32);
  put(stream+24,32);
  put(src,4);
  v.setUint16(src+4,0xa541,true);
  put(src+6,9);
  put(src+10,0x3e800000);
  put(src+14,0x3f400000);
  put(src+18,0x12345678);
  put(src+22,0xfedcba98);
  put(src+136,0xdeadc0de);
  slot(obj,7,nif);
  assert.equal(get(stream+16),version<8?26:18);
  assert.deepEqual([get(nif+0x22c),get(src+128),get(src+132),get(src+136)],[2,4,9,0xdeadc0de]);
  assert.deepEqual([v.getUint16(obj+12,true),get(obj+20),get(obj+24),get(obj+28)],
    [0xa541,0x3e800000,0x3f400000,8]);
}
for (const p of [obj-4,obj+40,ctrl-4,ctrl+100]) assert.equal(get(p),0xcdcdcdcd);
console.log('blend controller defaults, collision links and legacy stream lengths passed');
