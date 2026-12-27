import assert from 'node:assert/strict';
import {dest as list,bytes,get,put,invoke,w,r,rt,allocations} from './stream_fixture.mjs';

const manager=list+128,script=list+512,form=script+64,locals=form+64;
const value=locals+128,unknown=value+64,out=unknown+256;
w.enter(get(0x9eb064));
r[4]-=8;
put(r[4],0x818730);
put(r[4]+4,0xad5b00);
assert.equal(rt.run().reason,'returned');
put(0xad7800,manager);
put(0xad51a8,manager+192);
bytes[0xad7838]=0;
put(list+4,script);
put(script,0x9f1640);
bytes[script+4]=0x12;
put(script+8,unknown);
put(script+12,form);
put(form+12,0x12345678);
put(script+16,locals);
put(unknown+8,value);
bytes[value+4]=0x2a;
put(value+12,0xfedcba98);
for (const type of [0x10,0x13,0x5d]) {
  bytes[unknown+4]=type;
  for (const [mask,expected] of [
    [0,[0,0]],
    [0x4000000,[1,0,0x12,0x78,0x56,0x34,0x12,0,0,0]],
    [0x20,[2,0,0x12,0x78,0x56,0x34,0x12,0,0,0,0x2a,0x98,0xba]]
  ]) {
    bytes.fill(0xcd,out-4,out+96);
    put(manager+20,out);
    const n=invoke(list,0x421ca0,mask,0)&65535;
    assert.equal(n,expected.length);
    invoke(list,0x422270,mask,0);
    assert.equal(get(manager+20),out+n);
    assert.deepEqual([...bytes.slice(out,out+n)],expected);
    assert.deepEqual([get(out-4),get(out+n)],[0xcdcdcdcd,0xcdcdcdcd]);
  }
}
console.log('save extra-data sizes match script, masked, unknown and short value records');

// Exercise the independent read selector against a fresh list and compare
// the re-serialized bytes, including the optional versioned BLOK prefix.
const restored=out+256,node=restored+128;
put(list+4,value);
for (const version of [30,31,89,90]) {
  bytes[manager+0x80]=version;
  const framed=version>=31 && version<90;
  const size=invoke(list,0x421ca0,0x20,0)&65535;
  assert.equal(size,framed?11:5);
  put(manager+20,out);
  invoke(list,0x422270,0x20,0);
  assert.equal(get(manager+20),out+size);
  const encoded=bytes.slice(out,out+size);
  assert.deepEqual([...encoded],framed?[66,76,79,75,7,0,1,0,42,152,186]:[1,0,42,152,186]);
  bytes.fill(0,restored,restored+32);
  allocations.push([node,16]);
  put(manager+20,out);
  invoke(restored,0x4245c0,0x20,0,0);
  assert.equal(get(manager+20),out+size);
  assert.deepEqual(allocations,[]);
  assert.equal(get(restored+4),node);
  assert.equal(bytes[node+4],42);
  assert.equal(get(node+12)&65535,0xba98);
  assert.equal(bytes[restored+13]&4,4);
  bytes.fill(0xcc,out,out+size);
  put(manager+20,out);
  invoke(restored,0x422270,0x20,0);
  assert.deepEqual(bytes.slice(out,out+size),encoded);
  // A second load into the same list updates the existing node in place.
  bytes.set([0x34,0x12],out+size-2);
  put(manager+20,out);
  invoke(restored,0x4245c0,0x20,0,0);
  assert.equal(get(manager+20),out+size);
  assert.deepEqual([get(restored+4),get(node+8),get(node+12)&65535],[node,0,0x1234]);
}
console.log('guest serialization round-trips a short extra record across both BLOK version boundaries');
