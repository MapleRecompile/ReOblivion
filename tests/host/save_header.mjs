import assert from 'node:assert/strict';
import {dest as stream,put,get,bytes,cdecl} from './stream_fixture.mjs';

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
