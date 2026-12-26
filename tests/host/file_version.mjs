import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {fileVersion} from '../../web/host/file_version.mjs';
import {moduleResources} from '../../web/host/windows.mjs';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
const get=p=>view.getUint32(p,true);
const {call,words}=fileVersion(guest,{writable:(p,n)=>p>=0x1000000 && p+n<=0x1001000});
const size='GetFileVersionInfoSizeA',copy='GetFileVersionInfoA',query='VerQueryValueA';
assert.deepEqual([size,copy,query].map(words),[2,4,4]);
const file=0xa29254,key=0xa2922c,handle=0x1000000,out=handle+4,len=out+4,buf=handle+513;
const row=moduleResources(guest).lookup(16,1);
assert.deepEqual(row,{ptr:0xb57190,bytes:804});
guest.fill(0xcc,handle,handle+4096);
const n=call(size,[file,handle]);
assert.equal(get(handle),0);
assert.equal(call(size,[file,0]),n);
assert.equal(call(size,[0xffffffff,handle]).error,2);
assert.equal(call(size,[file,file]).error,998);
assert.equal(call(copy,[file,0,n-1,buf]).error,122);
assert.equal(call(copy,[file,0,n,buf],1,{start:buf+n-1,end:buf+n+4}).error,998);
assert.equal(guest[buf],0xcc);
assert.equal(call(copy,[file,0,n,buf]),1);
assert.deepEqual(guest.subarray(buf,buf+row.bytes),guest.subarray(row.ptr,row.ptr+row.bytes));
assert.equal(call(query,[buf,key,buf+1,len]).error,998);
assert.equal(call(query,[buf,key,out,out+1]).error,998);
assert.ok(call(query,[buf,file,out,len]).pending);
assert.equal(get(out),0xcccccccc);
assert.equal(call(query,[buf,key,out,len]),1);
const value=get(out);
assert.equal(get(len),8);
assert.ok(value>=buf+row.bytes && value+8<=buf+n);
assert.equal(String.fromCharCode(...guest.subarray(value,value+8)),'1.0.228\0');
assert.equal(guest[buf-1],0xcc);
assert.equal(guest[buf+n],0xcc);
// A copied block must be self-contained. Changing the copy must never
// affect the resource, and a corrupt record must not walk into its neighbor.
const index=Buffer.from(guest.subarray(buf,buf+row.bytes)).lastIndexOf(Buffer.from('1.0.228','utf16le'));
assert.ok(index>0);
guest[buf+index]=50;
assert.equal(call(query,[buf,key,out,len]),1);
assert.equal(guest[get(out)],50);
assert.equal(guest[row.ptr+index],49);
for (const size of [0,7,805,65535]) {
  view.setUint16(buf,size,true);
  assert.equal(call(query,[buf,key,out,len]).error,13);
}
console.log('translated module version, copied string query and bounds passed');
