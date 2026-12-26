import {test} from 'node:test';
import assert from 'node:assert/strict';
import {processClock} from '../../web/host/time.mjs';

const out=0x10001;
function fixture() {
  const guest=new Uint8Array(0x11000);
  const values={now:0,utc:0};
  const clock=processClock(guest,{now:()=>values.now,utc:()=>values.utc});
  const read=()=>new DataView(guest.buffer).getBigUint64(out,true);
  const get=name=>{ clock.call(name,[out]); return read(); };
  return {get,values,clock};
}
test('FILETIME epoch and UTC jumps are independent of elapsed time',()=>{
  const {get,values}=fixture();
  values.now=123.5;
  assert.equal(get('QueryPerformanceFrequency'),1000000n);
  assert.equal(get('QueryPerformanceCounter'),123500n);
  assert.equal(get('GetSystemTimeAsFileTime'),116444736000000000n);
  values.utc=-1;
  values.now=50;
  assert.equal(get('GetSystemTimeAsFileTime'),116444735999990000n);
  assert.equal(get('QueryPerformanceCounter'),123500n);
});
test('32-bit tick wrap, nonfinite time and invalid output validation',()=>{
  const {clock,values}=fixture();
  values.now=2**32+7.99;
  assert.equal(clock.call('GetTickCount',[]).eax,7);
  assert.throws(()=>clock.call('QueryPerformanceCounter',[0x10ffc]),RangeError);
  assert.throws(()=>clock.call('QueryPerformanceFrequency',[out],1,{start:out+4,end:out+8}),RangeError);
  values.now=NaN;
  assert.throws(()=>clock.microseconds(),RangeError);
});
