// Exercise the original packed collision reader and writer, including the
// unaligned third array after a 16-bit subshape count.
import assert from 'node:assert/strict';
import {v,bytes,get,put,obj,nif,stream,src,dest,invoke,slot,allocations} from './stream_fixture.mjs';

put(obj,0xa45538);
for (const [triangles,vertices,parts] of [[1,3,1],[2,4,2],[23,34,7]]) {
  invoke(stream,0x811150,0);
  let pos=src;
  const blocks=[];
  for (const [i,count,stride] of [[0,triangles,20],[1,vertices,12],[2,parts,12]]) {
    if (i===2) v.setUint16(pos,count,true);
    else put(pos,count);
    pos+=i===2?2:4;
    const addr=dest+2048+i*1024,size=stride*count;
    blocks.push([addr,size,pos]);
    allocations.push([addr,size]);
    for (let j=0;j<size;j++) bytes[pos++]=(j*37+i*71)&255;
  }
  const size=pos-src;
  put(stream+12,src);
  put(stream+16,0);
  put(stream+20,size);
  put(stream+24,size);
  slot(obj,7,nif);
  assert.deepEqual([allocations.length,get(stream+16),get(obj+8),get(obj+12),v.getUint16(obj+16,true)],
                   [0,size,triangles,vertices,parts]);
  for (const [i,[addr,n,start]] of blocks.entries()) {
    assert.equal(get(obj+20+i*4),addr);
    assert.deepEqual(bytes.subarray(addr,addr+n),bytes.subarray(start,start+n));
    assert.deepEqual([get(addr-4),get(addr+n)],[0xcdcdcdcd,0xcdcdcdcd]);
  }
  bytes.fill(0x93,dest-4,dest+size+4);
  put(stream+12,dest);
  put(stream+20,0);
  slot(obj,10,nif);
  assert.deepEqual([get(dest-4),get(stream+20),get(dest+size)],[0x93939393,size,0x93939393]);
  assert.deepEqual(bytes.subarray(dest,dest+size),bytes.subarray(src,src+size));
}
console.log('packed triangles, vertices and subshape memory streams passed');
