// Full NiMorphData stream round trip. Supply a guarded block only at each
// original allocator call. The controller resolves names through its vtable.
import assert from 'node:assert/strict';
import {v,bytes,get,put,obj,ctrl,nif,stream,src,dest,invoke,slot,allocations} from './stream_fixture.mjs';

put(ctrl,0xa3e478);
assert.equal(slot(ctrl,29),0);
put(ctrl+80,obj);
const table=dest+2048;
for (const [count,vertices] of [[1,1],[3,7],[4,17]]) for (const relative of [0,1]) {
  invoke(stream,0x811150,0);
  const blocks=[[table,4+count*12]];
  put(src,count);
  put(src+4,vertices);
  bytes[src+8]=relative;
  let pos=src+9;
  for (let j=0;j<count;j++) {
    const name='test'+j;
    put(pos,name.length);
    bytes.set(new TextEncoder().encode(name),pos+4);
    pos+=4+name.length;
    const label=table+256+512*j;
    blocks.push([label,name.length+1],[label+64,12*vertices]);
    for (let i=0;i<vertices*3;i++,pos+=4) v.setFloat32(pos,(i-j*47)/16,true);
  }
  const size=pos-src;
  put(stream+12,src);
  put(stream+16,0);
  put(stream+20,size);
  put(stream+24,size);
  put(obj,0xa42b10);
  allocations.push(...blocks);
  slot(obj,7,nif);
  assert.equal(allocations.length,0);
  assert.deepEqual([get(stream+16),get(obj+8),get(obj+12),get(obj+16),bytes[obj+20]],
    [size,count,vertices,table+4,relative]);
  assert.equal(slot(ctrl,29)&65535,count);
  for (let j=0;j<count;j++) {
    const name=slot(ctrl,30,j);
    assert.equal(name,blocks[1+2*j][0]);
    assert.equal(new TextDecoder().decode(bytes.subarray(name,name+6)),'test'+j+'\0');
    assert.equal(get(table+4+j*12),name+64);
  }
  bytes.fill(0x93,dest-4,dest+size+4);
  put(stream+12,dest);
  put(stream+20,0);
  slot(obj,10,nif);
  assert.deepEqual([get(dest-4),get(stream+20),get(dest+size)],[0x93939393,size,0x93939393]);
  assert.deepEqual(bytes.subarray(dest,dest+size),bytes.subarray(src,src+size));
  for (const [addr,n] of blocks) assert.deepEqual([get(addr-4),get(addr+n)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('six morph data round trips, relative flags, names and vertex storage passed');
