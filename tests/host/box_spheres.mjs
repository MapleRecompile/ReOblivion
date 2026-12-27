import assert from 'node:assert/strict';
import {dest as box,bytes,put,get,slot,v} from './stream_fixture.mjs';

const info=box+128,out=box+256;
put(box,0xa45f80);
bytes.fill(0xaa,info-4,info+8);
assert.equal(slot(box,7,info),info);
assert.equal(get(info),8);
assert.equal(bytes[info+4],1);
assert.equal(get(info-4),0xaaaaaaaa);
assert.equal(get(info+4),0xaaaaaa01);
for (const [x,y,z,radius] of [[2,3,4,0.5],[0.5,8,9,0.125]]) {
  const vector=[x,y,z,radius];
  v.setFloat32(box+12,radius,true);
  vector.forEach((f,i)=>v.setFloat32(box+16+i*4,i===3?99:f,true));
  bytes.fill(0xcc,out-4,out+132);
  assert.equal(slot(box,8,out),out);
  for (let i=0;i<8;i++) {
    for (let j=0;j<4;j++)
      assert.equal(v.getFloat32(out+i*16+j*4,true),i & (1<<j)?-vector[j]:vector[j]);
  }
  assert.equal(get(out-4),0xcccccccc);
  assert.equal(get(out+128),0xcccccccc);
}
console.log('BoxShape collision sphere count, flag, signed corners, radius and bounds verified');
