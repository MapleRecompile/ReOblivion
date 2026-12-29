import assert from 'node:assert/strict';
import test from 'node:test';
import {rewrite} from '../../tools/perf/watch_pair.mjs';

const loads=[65,0,40,2,8,65,0,40,2,4,0x72];
const guard=[...loads,0x45,13,0];
const paired=[65,0,41,2,4,0x50,13,0];
const size=items=>[...(items.length<128?[items.length]:[items.length%128+128,items.length>>7]),...items];
const section=(id,payload)=>[id,...size(payload)];
const custom=(name,bytes)=>section(0,[...size(Buffer.from(name)),...bytes]);

function fixture(check=guard,{shared=false,pad=0,debug=false}={}) {
  // Return one when either control is active, zero otherwise.
  const body=[0,2,64,...Array(pad).fill(1),...check,65,1,15,11,65,0,11];
  return Buffer.from([0,97,115,109,1,0,0,0,
    ...section(1,[1,96,0,1,127]),...section(3,[1,0]),
    ...section(5,[1,shared?3:1,1,1]),
    ...section(7,[2,1,102,0,0,1,109,2,0]),
    ...custom('untouched',guard),
    ...section(10,[1,...size(body)]),
    ...custom('name',[1,4,1,0,1,102]),
    ...(debug?custom('.debug_line',guard):[])]);
}
function instance(b) {
  return new WebAssembly.Instance(new WebAssembly.Module(b)).exports;
}

test('only the guard changes, including across body and section LEB boundaries',()=>{
  for(const pad of [0,104,107,130]) {
    const original=fixture(guard,{pad,debug:true});
    const {binary,sites,functions,removed}=rewrite(original,4);
    assert.deepEqual(removed,['.debug_line']);
    assert.equal(sites,1);
    assert.equal(functions,1);
    assert.deepEqual(binary,fixture(paired,{pad}));
    assert.deepEqual(original,fixture(guard,{pad,debug:true}));
    const a=instance(original),b=instance(binary);
    for(const watch of [0,1,0x80000000,0xffffffff]) for(const dirty of [0,1,4,0x80000000]) {
      for(const w of [a,b]) new Uint32Array(w.m.buffer).set([1,watch,dirty,1]);
      assert.equal(a.f(),+(!!watch||!!dirty));
      assert.equal(b.f(),a.f());
    }
  }
});

test('do not alter an OR used as a value, another offset, or a raw branch',()=>{
  for(const check of [[...loads,15],[...loads,13,0],[...guard.slice(0,4),9,...guard.slice(5)]]) {
    const original=fixture(check);
    const {binary,sites}=rewrite(original,4);
    assert.equal(sites,0);
    assert.deepEqual(binary,original);
  }
});

test('a match starting inside an immediate is not an instruction sequence',()=>{
  // In unreachable code, the first 65 is the immediate of i32.const.
  const original=fixture([0,65,...guard]);
  assert.ok(original.includes(Buffer.from(guard)));
  assert.equal(rewrite(original,4).sites,0);
});

test('reject shared or out-of-bounds controls and malformed modules',()=>{
  assert.throws(()=>rewrite(fixture(guard,{shared:true}),4),/unshared/);
  assert.throws(()=>rewrite(fixture(),65532),/outside/);
  assert.throws(()=>rewrite(fixture().subarray(0,-1),4),/invalid input/);
});
