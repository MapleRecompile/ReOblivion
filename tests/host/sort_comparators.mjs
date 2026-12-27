import assert from 'node:assert/strict';
import {rt,cdeclWithTls,bytes,get,put,v,obj,cdecl,invoke,allocations} from './stream_fixture.mjs';

const a=obj,b=a+0x400,c=b+0x400,d=c+0x400,list=d+0x400;
bytes.fill(0,a,list+0x100);
function pair(pc,x=a,y=b,compare=cdecl) {
  const cmp=(l,r)=>Math.sign(compare(pc,l,r)|0);
  const order=cmp(x,y);
  assert.equal(cmp(x,x),0,pc.toString(16));
  assert.ok(order!==0 && order===-cmp(y,x),pc.toString(16));
  return order;
}
// Both halves of the cached FILETIME are unsigned. Newer saves come first.
for (const p of [a,b]) bytes[p+0x154]=1;
put(a+0x158,0xffffffff);
put(b+0x158,1);
assert.equal(pair(0x451fc0),-1);
put(b+0x15c,0x80000000);
assert.equal(pair(0x451fc0),1);
allocations.push([list+16,8]);
put(list,a);
invoke(list,0x605590,b,0x451fc0);
assert.equal(get(list),b);
assert.equal(get(get(list+4)),a);

// Supply the CRT's C-locale TLS slot without running WinMain.
const tls=list+0x100,index=rt.locals.call('TlsAlloc',[],1).eax;
put(0xad3c4c,index);
put(0xb54658,get(0x9eb1e0));
put(0xb54a84,tls+0x100);
put(tls+0x60,get(0xb54a84));
put(tls+0x64,get(0xad382c));
const localized=cdeclWithTls.bind(null,index,tls);
bytes.set([65,0],c);
bytes.set([66,0],d);
for (const offset of [0,0x1c,0x3c]) {
  put(a+offset,c);
  put(b+offset,d);
}
for (const pc of [0x416450,0x589900,0x5c9990,0x767cb0]) pair(pc,a,b,localized);
put(0xabdec0+40*4,c);
put(0xabdec0+41*4,d);
pair(0x5c60a0,40,41,localized);
v.setUint16(a+10,5,true);
pair(0x44cd70);
put(c+0x24,25);
pair(0x6a0240);
put(c,a+0x100);
put(d,b+0x100);
put(a+0x308,1);
pair(0x859800);
put(c+0x10,0);
put(d+0x10,0);
assert.equal(cdecl(0x6029f0,a,b),0);
bytes.fill(0,a,c);
v.setFloat32(a+4,4,true);
v.setFloat32(b+4,1,true);
pair(0x768540);
pair(0x598830);
put(0xae61c4,c);
bytes.fill(0,c,d);
put(c,0xa302ac);
assert.equal(cdecl(0x68dcc0,a,a),0);
for (const [i,n] of [7,1,65535,2,0,6,5,4,3].entries()) v.setUint16(a+i*2,n,true);
cdecl(0x963ef0,a,9,2,0x768580);
assert.deepEqual(Array.from({length:9},(_,i)=>v.getUint16(a+i*2,true)),[0,1,2,3,4,5,6,7,65535]);
console.log('14 comparators, ordered FILETIME insertion and unsigned array sort');
