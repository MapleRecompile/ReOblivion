// Read extra geometry stream descriptors via the actual NiStream factory.
import assert from 'node:assert/strict';
import {obj,src,dest,nif,stream,v,bytes,get,put,invoke,slot,allocations,releases} from './stream_fixture.mjs';

invoke(stream,0x811150,0);
for (const count of [0,2]) {
  allocations.push([obj,44]);
  assert.equal(invoke(0,0x7459b0),obj);
  assert.deepEqual([get(obj),get(obj+4),slot(obj,1),get(obj+16),get(obj+20),get(obj+40)],
    [0xa01d6c,0,0xb49470,0,0,65536]);
  const length=10+25*count;
  put(stream+12,src);
  put(stream+16,0);
  put(stream+20,length);
  put(stream+24,length);
  v.setUint16(src,37,true);
  put(src+2,count);
  for (let i=0;i<count;i++) {
    const record=src+6+25*i;
    for (let j=0;j<6;j++) put(record+4*j,32*i+j+1);
    bytes[record+24]=i;
  }
  put(src+length-4,0);
  if (count) allocations.push([dest,28*count]);
  slot(obj,7,nif);
  assert.deepEqual([get(stream+16),v.getUint16(obj+12,true),get(obj+16),get(obj+20)],
    [length,37,count,count?dest:0]);
  assert.equal(allocations.length,0);
  for (let i=0;i<count;i++) {
    assert.equal(bytes[dest+28*i],i);
    for (let j=0;j<6;j++) assert.equal(get(dest+28*i+4*j+4),32*i+j+1);
  }
  const output=dest+512;
  bytes.fill(0xab,output-4,output+length+4);
  put(stream+12,output);
  put(stream+20,0);
  slot(obj,10,nif);
  assert.deepEqual([get(output-4),get(stream+20),get(output+length)],[0xabababab,length,0xabababab]);
  assert.deepEqual(bytes.slice(output,output+length),bytes.slice(src,src+length));
  for (const p of [obj-4,obj+44,...(count?[dest-4,dest+28*count]:[])])
    assert.equal(get(p),0xcdcdcdcd);
}
console.log('additional geometry factory, empty and two packed stream descriptor round trips passed');

const block=dest+1024,stored=block+128,other=stored+128;
allocations.push([block,16]);
assert.equal(slot(obj,20),block);
assert.deepEqual([get(block),get(block+4),get(block+8),bytes[block+12]],[0xa3f898,0,0,0]);
for (const owned of [0,1]) for (const explicit of [0,other]) {
  put(block+8,stored);
  bytes[block+12]=owned;
  releases.push(explicit || (owned?stored:0));
  slot(block,3,explicit);
  assert.deepEqual(releases,[]);
}
console.log('additional geometry block allocation and explicit/owned/borrowed releases passed');
