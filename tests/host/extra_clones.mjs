// Use a pre-existing pointer map entry so the real base clone updates its
// association without relying on the global map node pool.
import assert from 'node:assert/strict';
import {obj,ctrl,src,dest,bytes,put,get,slot,allocations} from './stream_fixture.mjs';

const map=ctrl+32,bucket=map+32,node=bucket+32;
put(ctrl,map);
put(map,0x9eedcc);
put(map+4,1);
put(map+8,bucket);
put(map+12,1);
put(bucket,node);
put(node+4,obj);
const name=src+256,copyName=dest+256,payload=dest+512;
for (const named of [false,true]) for (const [table,n] of [
  [0xa3dd68,-1],[0xa3dd68,0],[0xa3dd68,15],[0xa01e1c,0],[0xa01e1c,27],
  [0xa425c8,0],[0xa425c8,3]
]) {
  put(obj,table);
  put(obj+4,1);
  put(node+8,0);
  put(obj+8,named?name:0);
  const blocks=[[dest,table===0xa3dd68?16:20]];
  const copies=[];
  function copy(from,to,size) {
    for (let j=0;j<size;j++) bytes[from+j]=(j*31%251)+1;
    bytes[from+size-1]=0;
    blocks.push([to,size]);
    copies.push([from,to,size]);
  }
  if (named) copy(name,copyName,12);
  if (table===0xa425c8) {
    put(obj+12,n);
    put(obj+16,n?src:0);
    if (n) blocks.push([payload,4+8*n]);
    for (let j=0;j<n;j++) {
      put(src+j*8,0x3f000000+j);
      put(src+j*8+4,j?src+64*j:0);
      if (j) copy(src+64*j,payload+64*j,7+j);
    }
  } else {
    const size=table===0xa3dd68?n+1:n;
    put(obj+12,size?src:0);
    put(obj+16,n);
    if (size) copy(src,payload,size);
    if (table===0xa01e1c && size) bytes[src+3]=0;
  }
  allocations.push(...blocks);
  assert.equal(slot(obj,20)&255,1);
  assert.equal(slot(obj,6,ctrl),dest);
  assert.deepEqual([allocations.length,get(dest),get(dest+4),get(dest+8),get(node+4),get(node+8),get(map+12)],
    [0,table,0,named?copyName:0,obj,dest,1]);
  if (table===0xa425c8) {
    assert.deepEqual([get(dest+12),get(dest+16)],[n,n?payload+4:0]);
    if (n) assert.equal(get(payload),n);
    for (let j=0;j<n;j++) assert.deepEqual([get(payload+4+j*8),get(payload+8+j*8)],
      [get(src+j*8),j?payload+64*j:0]);
  } else {
    assert.equal(get(dest+12),copies.some(([from])=>from===src)?payload:0);
    if (table===0xa01e1c) assert.equal(get(dest+16),n);
  }
  for (const [from,to,size] of copies) {
    const before=bytes.slice(from,from+size);
    bytes.fill(0xcc,from,from+size);
    assert.deepEqual(bytes.subarray(to,to+size),before);
  }
  for (const [p,size] of blocks) assert.deepEqual([get(p-4),get(p+size)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('14 extra data clones, pointer map replacement, labels and deep copies passed');
