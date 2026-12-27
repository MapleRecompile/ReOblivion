import assert from 'node:assert/strict';
import {dest as list,bytes,get,put,invoke,w,r,rt} from './stream_fixture.mjs';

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
