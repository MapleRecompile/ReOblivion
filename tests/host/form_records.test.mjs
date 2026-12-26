import test from 'node:test';
import assert from 'node:assert/strict';
import {globalsFromGroup,checkGlobals} from './form_records.mjs';

function group() {
  const b=Buffer.alloc(66);
  b.write('GRUP');
  b.writeUInt32LE(b.length,4);
  b.write('GLOB',8);
  b.write('GLOB',20);
  b.writeUInt32LE(26,24);
  b.writeUInt32LE(42,32);
  b.write('EDID',40);
  b.writeUInt16LE(3,44);
  b.write('xy',46);
  b.write('FNAM',49);
  b.writeUInt16LE(1,53);
  b.write('f',55);
  b.write('FLTV',56);
  b.writeUInt16LE(4,60);
  b.writeFloatLE(1.25,62);
  return b;
}

test('GLOB checker rejects malformed source fields and repeated form IDs',()=>{
  for (const offset of [0,4,8,12,20,24,40,44,48,49,53,56,60]) {
    const b=group();
    b[offset]^=1;
    assert.throws(()=>globalsFromGroup(b));
  }
  const b=Buffer.concat([group(),group().subarray(20)]);
  b.writeUInt32LE(b.length,4);
  assert.throws(()=>globalsFromGroup(b));
});

test('GLOB verification compares the entire list and detects cycles',()=>{
  const records=globalsFromGroup(group());
  const guest=Buffer.alloc(128);
  guest.writeUInt32LE(32,8);
  guest[36]=4;
  guest.writeUInt32LE(42,44);
  guest.writeUInt32LE(100,56);
  guest.writeUInt16LE(2,60);
  guest.write('f',64);
  guest.writeFloatLE(1.25,68);
  guest.write('xy',100);
  const verify=()=>checkGlobals(records,guest,p=>guest.readUInt32LE(p),8);
  assert.equal(verify(),1);
  for (const offset of [36,44,56,60,64,68,100,102]) {
    guest[offset]^=1;
    assert.throws(verify);
    guest[offset]^=1;
  }
  guest.writeUInt32LE(8,12);
  assert.throws(verify);
  assert.throws(()=>checkGlobals(records,guest,()=>0,0));
});
