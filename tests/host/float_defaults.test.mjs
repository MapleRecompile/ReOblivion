import test from 'node:test';
import assert from 'node:assert/strict';
import {packConstants} from '../../web/gpu/programmable.mjs';

test('shader DEFs keep byte-exact float rounding, special values, overlap and boundary checks',()=>{
  const bank={F:new Uint8Array(64),I:new Uint8Array(0),B:new Uint8Array(0)};
  const ref={kind:'pixel',floatRegionBytes:64,intRegionBytes:0,boolRegionBytes:0,
    uniformBytes:64,intDefaults:[],boolDefaults:[],floatDefaults:[]};
  const words=new Uint32Array([0xff800023,0x7f800011,0x80000000,1,0x7f800000,0xff800000,0xfffffffe,0]);
  bank.F.set(new Uint8Array(words.buffer));
  const raw=new Float32Array(words.buffer);
  const bytes=new Uint8Array(80).fill(0x77);
  const target=bytes.subarray(8,72),view=new Float32Array(target.buffer,8,16);
  const expected=new Uint8Array(bank.F),floats=new Float32Array(expected.buffer);
  const defaults=[
    {register:1,values:Array.from(raw.subarray(0,4))},
    {register:2,values:Array.from(raw.subarray(4))},
    {register:3,values:[-0,1/3,Number.MAX_VALUE,-1e-42]},
    {register:0,values:view.subarray(1,5)},
    {register:1,values:[-1.75,2]}
  ];
  const apply=()=>packConstants(target,ref,bank,1,1);
  for (const d of defaults) {
    ref.floatDefaults.push(d);
    floats.set(d.values.buffer===view.buffer?floats.subarray(1,5):d.values,d.register*4);
    apply();
    assert.deepEqual(target,expected);
  }
  // Mutating a previously used array is observable, even with the same
  // layout and source bank as the preceding draw.
  defaults[2].values[1]=42;
  apply();
  assert.equal(view[13],42);
  for (const register of [-1,4]) {
    ref.floatDefaults=[{register,values:[1,2,3,4]}];
    assert.throws(apply,RangeError);
    assert.deepEqual(target,bank.F);
  }
  assert.ok(bytes.slice(0,8).every(x=>x===0x77) && bytes.slice(72).every(x=>x===0x77));
});
