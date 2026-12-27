import assert from 'node:assert/strict';
import {obj as collector,put,get,bytes,v,slot} from './stream_fixture.mjs';

const record=collector+64;
bytes.fill(0,collector,record+32);
put(collector,0xa4dc70);
put(collector+4,0x7f7fffff);
put(collector+44,0x7f7fffff);
put(collector+48,0xdecafbad);
let saved;
for (const [tag,distance,replace] of [
  [1,3,true],[2,4,false],[3,3,false],[4,0.5,true],[5,-1,true],[6,NaN,false]
]) {
  for (let i=0;i<7;i++) put(record+4*i,0x80000000+tag*256+i);
  v.setFloat32(record+28,distance,true);
  if (replace) saved=bytes.slice(record,record+32);
  slot(collector,1,record);
  assert.equal(bytes[collector+8],1);
  assert.deepEqual(bytes.slice(collector+16,collector+48),saved);
  assert.equal(get(collector+4),get(collector+44));
  assert.equal(get(collector+48),0xdecafbad);
}
slot(collector,0,0);
assert.equal(get(collector),0xa11aac);
console.log('closest point retains the first minimum across ties and unordered comparisons');
