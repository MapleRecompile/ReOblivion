// Check both the packed stream and the in-memory 16-byte array stride.
// Use distinct final bytes on input. The original writer repeats the first.
import assert from 'node:assert/strict';
import {v,bytes,obj,src,dest,nif,stream,put,get,invoke,slot,allocations,releases} from './stream_fixture.mjs';

const records=dest+2048;
for (const count of [0,1,5,31]) {
  invoke(stream,0x811150,0);
  allocations.push([obj,28],[obj+64,4]);
  releases.push(obj+64);
  assert.equal(invoke(0,0x743ff0),obj);
  assert.deepEqual([get(obj+64),releases.length,get(obj+8)],[0x004e5246,0,0]);
  assert.deepEqual([get(obj),slot(obj,1),get(obj+16)],[0xa3f7b0,0xb49450,0]);
  put(src,0);
  put(src+4,count);
  for (let i=0;i<count;i++) {
    const p=src+8+i*16;
    for (let axis=0;axis<3;axis++) v.setFloat32(p+axis*4,(i*3-axis)/8,true);
    v.setUint16(p+12,321+i,true);
    bytes[p+14]=i+1;
    bytes[p+15]=100+i;
  }
  const size=8+16*count;
  put(stream+12,src);
  put(stream+16,0);
  put(stream+20,size);
  put(stream+24,size);
  if (count) {
    allocations.push([records,16*count]);
    releases.push(0);
  }
  slot(obj,7,nif);
  assert.equal(releases.length,0);
  assert.deepEqual([allocations.length,get(stream+16),get(obj+16)],[0,size,count?records:0]);
  for (const offset of [20,22,24]) assert.equal(v.getUint16(obj+offset,true),count);
  const expected=bytes.slice(src,src+size);
  for (let i=0;i<count;i++) {
    const p=i*16;
    assert.deepEqual(bytes.slice(records+p,records+p+15),expected.slice(8+p,8+p+15));
    expected[8+p+15]=expected[8+p+14];
  }
  if (count) assert.deepEqual([get(records-4),get(records+16*count)],[0xcdcdcdcd,0xcdcdcdcd]);
  bytes.fill(0xbc,dest-4,dest+size+4);
  put(stream+12,dest);
  put(stream+20,0);
  slot(obj,10,nif);
  assert.deepEqual([get(stream+20),get(dest-4),get(dest+size)],[size,0xbcbcbcbc,0xbcbcbcbc]);
  assert.deepEqual(bytes.slice(dest,dest+size),expected);
}
console.log('furniture marker array stride, positions and repeated byte serialization passed');
