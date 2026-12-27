// Save preview depth buffer. Test the actual factory, its NiRTTI check,
// resource accounting, and cleanup after the renderer rejects a format.
import assert from 'node:assert/strict';
import {dest as buf,bytes,get,put,slot,cdecl,allocations,releases,w,r,rt} from './stream_fixture.mjs';

const format=buf+64,renderer=buf+256;
const create=()=>cdecl(0x702cc0,17,9,0,format);
const counts=()=>[get(0xb48420),get(0xb48424)];
put(0xae8000,0);
const before=counts();
put(format+4,14);
assert.equal(create(),0);
bytes[format+1]=32;
put(format+4,15);
allocations.push([buf,24]);
assert.equal(create(),buf);
assert.deepEqual([get(buf),slot(buf,1),get(buf+8),get(buf+12),get(buf+16),get(buf+20)],
  [0xa3b050,0xb48428,17,9,0,612]);
assert.deepEqual(counts(),[before[0]+612,before[1]+4096-612]);
put(0xae8000,renderer);
put(renderer,0xa36bf0);
assert.equal(slot(buf,21,0)&255,0);
put(buf+16,1);
assert.equal(slot(buf,21,0)&255,1);
put(buf+16,0);
releases.push(buf);
slot(buf,0,1);
assert.deepEqual(counts(),before);
assert.deepEqual([get(buf-4),get(buf+24)],[0xcdcdcdcd,0xcdcdcdcd]);
assert.deepEqual(releases,[]);
console.log('save depth format, renderer check, aligned byte accounting and release passed');

// Cached D3DFMT_UNKNOWN forces the DX9 surface factory to fail. The outer
// factory must delete the newly allocated wrapper without charging bytes.
put(format+12,0);
allocations.push([buf,24]);
releases.push(buf);
assert.equal(create(),0);
assert.deepEqual(allocations,[]);
assert.deepEqual(releases,[]);
assert.deepEqual(counts(),before);
console.log('rejected DX9 depth surface releases its wrapper exactly once');

// The explicit depth data inherits the same binder as the main surface.
// A missing surface cannot bind and an absent parent cannot be reset.
const data=buf+1024,extra=data+128;
put(data,0xa37758);
put(data+12,0);
put(data+16,extra);
put(data+20,0);
assert.equal(slot(data,4),0xae7080);
assert.equal(slot(data,14,0)&255,0);
assert.equal(slot(data,12,0)&255,0);
releases.push(extra);
slot(data,15);
assert.equal(get(data+16),0);
assert.deepEqual(releases,[]);
console.log('additional depth RTTI, unbound paths and auxiliary allocation release passed');

// A preview owner may hold the same child in multiple face slots.
// Only the final depth reference and the deleting owner should be freed.
const owner=buf+2048,shared=owner+128;
put(0xae8000,0);
allocations.push([buf,24]);
assert.equal(create(),buf);
put(buf+4,1);
put(shared+4,3);
put(owner-4,0x12345678);
put(owner+36,0x87654321);
put(owner,0xa5a3b4);
put(owner+4,0);
[shared,0,0,0,0,shared,buf].forEach((child,i)=>put(owner+8+i*4,child));
const objects=get(0xb493c8);
releases.push(buf,owner);
assert.equal(slot(owner,0,1),owner);
assert.deepEqual(Array.from({length:7},(_,i)=>get(owner+8+i*4)),Array(7).fill(0));
assert.equal(get(shared+4),1);
assert.equal(get(0xb493c8),(objects-2)>>>0);
assert.deepEqual([get(owner-4),get(owner+36)],[0x12345678,0x87654321]);
assert.deepEqual(counts(),before);
assert.deepEqual(releases,[]);
console.log('preview owner releases shared faces and the final depth reference exactly once');

// A one-argument stdcall probe in slot 2 lets us count each guest Release.
// InterlockedDecrement changes the synthetic receiver's table pointer, so
// a second call on the same reference also fails the dispatch check.
const table=owner+256,texture=table+16,surface=table+32;
put(table+8,get(0x9eb07c));
for (const reset of [true,false]) {
  put(texture,table);
  put(surface,table);
  put(data,0xa37610);
  put(data+12,surface);
  put(data+16,extra);
  put(data+20,texture);
  const previous=get(0xb493c8);
  assert.equal(slot(data,4),0xae7088);
  releases.push(extra);
  if (reset) slot(data,15);
  else {
    releases.push(data);
    assert.equal(slot(data,0,1),data);
  }
  assert.deepEqual([get(texture),get(surface)],[table-1,table-1]);
  assert.deepEqual([get(data+12),get(data+16),get(data+20)],[0,0,0]);
  assert.equal(get(0xb493c8),(previous-Number(!reset))>>>0);
  assert.deepEqual(releases,[]);
}
console.log('texture buffer reset and deletion each release both guest COM references once');

// Use the renderer's real lookup table, removal routine and free-list lock.
const dx=buf+4096,map=dx+0x8c0,buckets=dx+0x1000,entry=buckets+32;
const other=entry+16,rendered=entry+64,state=dx+0x2000;
w.enter(get(0x9eb064));
r[4]-=8;
put(r[4],0x818730);
put(r[4]+4,0xad7f00);
assert.equal(rt.run().reason,'returned');
put(dx,0xa36bf0);
put(dx+0x8ac,state);
put(state,0xa386d0);
put(map,0xa36b98);
put(map+4,4);
put(map+8,buckets);
for (const [size,padding,del] of [[0,0,0],[262144,0,1],[4097,4095,1],[4095,1,0]]) {
  put(0xae69fc,123+size);
  put(0xae6a00,456+padding);
  put(0xad7ef0,0);
  put(rendered+0x10c,data);
  put(texture,table);
  put(data,0xa36210);
  put(data+4,rendered);
  put(data+8,dx);
  put(data+0x50,size?texture:0);
  put(data+0x60,size);
  const collision=padding!==0;
  put(map+12,collision?2:1);
  put(buckets,collision?other:entry);
  put(other,entry);
  put(other+4,rendered+4);
  put(entry,0);
  put(entry+4,rendered);
  put(entry+8,data);
  if (del) releases.push(data);
  assert.equal(slot(data,0,del),data);
  assert.deepEqual([get(0xae69fc),get(0xae6a00)],[123,456]);
  assert.deepEqual([get(rendered+0x10c),get(data+0x50),get(texture)],[0,0,size?table-1:table]);
  assert.equal(get(map+12),Number(collision));
  assert.equal(get(buckets),collision?other:0);
  if (collision) assert.equal(get(other),0);
  assert.deepEqual([get(0xad7ef0),get(entry),get(entry+4),get(entry+8)],[entry,0,0,0]);
  assert.equal(get(0xad7f00+0x7c),0);
  assert.deepEqual(releases,[]);
}
console.log('rendered texture bytes, page slack, collision unlink and renderer free list passed');
