import assert from 'node:assert/strict';
import {get,put,bytes,dest,slot,invoke} from './stream_fixture.mjs';

const a=dest+512,b=a+64,fixed=b+64,list=fixed+64,answer=list+32;
bytes.fill(0,dest,answer+16);
put(dest,0xa4bdd8);
put(a+4,0x10040);
put(b+4,0x10040);
put(fixed+4,0x70000);
// Detached phantom, two listener holes. Replacement must compact the list
// without notifying a missing listener or releasing a borrowed shape.
put(dest+0x5c,list);
put(dest+0x60,2);
put(dest+0x64,0x80000002);
for (const shape of [a,b,b,fixed,a]) {
  assert.equal(slot(dest,2,shape),1);
  assert.equal(get(dest+0x14),shape);
  assert.equal(get(dest+0x60),0);
  assert.equal(get(a+4)>>>16,1+Number(shape===a));
  assert.equal(get(b+4)>>>16,1+Number(shape===b));
  assert.equal(get(fixed+4),0x70000);
}
put(dest+0x120,list);
put(list,a);
put(list+4,b);
for (const length of [0,1,2]) {
  put(dest+0x124,length);
  for (const candidate of [a,b,fixed]) {
    put(answer,0xcdcdcdcd);
    assert.equal(slot(dest,7,answer,candidate),answer);
    assert.equal(get(answer)>>>8,0xcdcdcd);
    assert.equal(bytes[answer],Number([a,b].slice(0,length).includes(candidate)));
  }
}
console.log('detached phantom shape references, listener holes and overlap membership passed');

// A locked world defers replacement. The queued operation owns both
// arguments until the world processes it.
const world=dest+1024,queue=world+512,record=queue+128;
put(dest+4,0x10130);
put(dest+8,world);
put(world+0x80,queue);
put(world+0x88,1);
put(queue,record);
put(queue+8,0x80000001);
put(queue+12,world);
invoke(queue+16,0x401000); // InitializeCriticalSection
assert.equal(slot(dest,2,b),0);
assert.equal(get(dest+0x14),a);
assert.equal(get(queue+4),1);
assert.equal(get(world+0x84),1);
assert.deepEqual([bytes[record],get(record+4),get(record+8)],[5,dest,b]);
for (const item of [dest,a,b]) assert.equal(get(item+4)>>>16,2);
console.log('locked world defers phantom replacement and retains its operands');

// The AABB phantom has a different layout from the shape phantom.
// Use bit patterns including signed zero and NaN to test the vector copies.
const box=dest+2048,input=box+512,output=input+64;
const vectors=[0x80000000,0xff800000,0xc0200000,0x7fc00123,
               0x3f000000,0x7f800000,0x40800000,0x12345678];
vectors.forEach((word,i)=>put(input+4*i,word));
assert.equal(invoke(box,0x79f090,input,0),box);
assert.deepEqual([get(box),get(box+0x90),get(box+0x94),get(box+0x98)],
                 [0xa45e14,0,0,0x80000000]);
bytes.fill(0,input,input+32);
for (const table of [0xa45e14,0xa3b380]) {
  put(box,table);
  put(box+0x90,list);
  put(box+0x94,1);
  bytes.fill(0xcd,output-4,output+36);
  assert.equal(slot(box,5,output),output);
  assert.deepEqual(Array.from({length:10},(_,i)=>get(output-4+i*4)),[0xcdcdcdcd,...vectors,0xcdcdcdcd]);
  for (const candidate of [a,b]) {
    assert.equal(slot(box,7,answer,candidate),answer);
    assert.equal(bytes[answer],Number(candidate===a));
  }
}
console.log('AABB phantom and avoid box vector copies, output bounds and membership passed');
