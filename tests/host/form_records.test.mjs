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

test('ESP fixture keeps header-only mode and adds exactly one master edit and one local form',async()=>{
  const {testPlugin}=await import('./test_plugin.mjs');
  const base=testPlugin(),mod=testPlugin({records:true});
  assert.equal(base.bytes.length,71);
  assert.equal(mod.name,base.name);
  const b=Buffer.from(mod.bytes);
  assert.equal(b.length,202);
  assert.equal(b.readUInt32LE(4),51);
  assert.equal(b.readUInt32LE(30),3);
  assert.equal(b.readUInt32LE(34),0x801);
  assert.equal(b.toString('ascii',44,56),'Oblivion.esm');
  const rows=globalsFromGroup(mod.bytes.subarray(71));
  assert.deepEqual([...rows.keys()],[0x14d24,0x01000800]);
  assert.deepEqual([...rows.values()].map(row=>[Buffer.from(row.name).toString(),row.type,row.valueBits]),
    [['HasGrace',115,0x40e00000],['ReOblivionProbe',115,0x42f60000]]);
});
