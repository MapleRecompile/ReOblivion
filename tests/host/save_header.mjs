import assert from 'node:assert/strict';
import {dest as stream,put,get,bytes,cdecl,w,r,rt} from './stream_fixture.mjs';

// Keep the actual signature in PE memory. Exercise the guest callback and
// BSFile slot 15, including the odd tail of a subsequent buffered write.
const buf=stream+512,src=buf+96;
put(stream,0x9f216c);
put(stream+8,0x42eb70);
put(stream+12,64);
put(stream+20,0);
put(stream+24,buf);
put(stream+0x148,0);
bytes.fill(0xcd,buf-4,buf+68);
const write=(at,n)=>cdecl(get(stream+8),stream,at,n,0,1);
bytes[stream+0x24]=0;
assert.equal(write(0x9f4bdc,12),0);
assert.equal(get(stream+20),0);
assert.equal(get(stream+0x148),0);
bytes[stream+0x24]=1;
assert.equal(write(0x9f4bdc,12),12);
assert.equal(new TextDecoder().decode(bytes.slice(buf,buf+12)),'TES4SAVEGAME');
assert.equal(get(stream+20),12);
assert.equal(get(stream+0x148),12);
bytes.set([1,2,3,4,5,6,7],src);
assert.equal(write(src,7),7);
assert.deepEqual([...bytes.slice(buf+12,buf+19)],[1,2,3,4,5,6,7]);
assert.equal(get(stream+20),19);
assert.equal(get(stream+0x148),19);
assert.deepEqual([get(buf-4),get(buf+19)],[0xcdcdcdcd,0xcdcdcdcd]);
console.log('original save signature, unaligned tail and disabled writer passed');

// Enter the original copy loop with a nonzero destination level offset.
// Stop immediately before UnlockRect, without stubbing the pixel conversion.
const image=stream+1024,bgra=image+256,rgb=bgra+256*256*4+32;
for (const [width,height] of [[0,3],[3,2],[256,256]]) {
  const count=width*height;
  const expected=new Uint8Array(count*3);
  for (let i=0;i<count;i++) {
    const x=i%width,y=Math.floor(i/width);
    bytes.set([x,y,x^y,197],bgra+4*i);
    expected.set([x^y,y,x],3*i);
  }
  bytes.fill(0xcd,rgb-8,rgb+count*3+4);
  w.enter(0x411870);
  r[3]=image+128;
  r[7]=image+132;
  r[5]=image;
  put(r[3],width);
  put(r[7],height);
  put(image+0x50,rgb-7);
  put(image+0x5c,image+136);
  put(image+136,7);
  put(r[4]+0x44,bgra);
  rt.step(count?count+2:1);
  assert.equal(w.pc(),0x4118b9);
  assert.deepEqual(bytes.slice(rgb,rgb+count*3),expected);
  assert.deepEqual([get(rgb-4),get(rgb+count*3)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('original preview loop converts BGRX into tightly packed RGB at the selected offset');
