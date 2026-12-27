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
test('UTC conversion uses exact FILETIME ticks and XP calendar fields',()=>{
  const guest=new Uint8Array(0x11000).fill(0xff), mem=new DataView(guest.buffer);
  const {call}=processClock(guest);
  const original=BigInt(Date.UTC(2000,1,29,23,59,59,999))*10000n+116444736000009999n;
  mem.setBigUint64(out,original,true);
  assert.equal(call('FileTimeToLocalFileTime',[out,out+8]).eax,1);
  assert.equal(mem.getBigUint64(out+8,true),original);
  assert.equal(call('FileTimeToSystemTime',[out+8,out+16]).eax,1);
  const parts=()=>Array.from({length:8},(_,i)=>mem.getUint16(out+16+i*2,true));
  assert.deepEqual(parts(),[2000,2,2,29,23,59,59,999]);
  mem.setBigUint64(out,0n,true);
  call('FileTimeToSystemTime',[out,out+16]);
  assert.deepEqual(parts(),[1601,1,1,1,0,0,0,0]);
  mem.setBigUint64(out,1n<<63n,true);
  assert.equal(call('FileTimeToSystemTime',[out,out+16]).error,87);
  assert.throws(()=>call('FileTimeToSystemTime',[out,0x10ff8]),RangeError);
  assert.throws(()=>call('GetTimeZoneInformation',[out],1,{start:out+170,end:out+180}),RangeError);
  assert.equal(call('GetTimeZoneInformation',[out]).eax,0);
  assert.equal(mem.getUint32(out,true),0);
  for (const offset of [4,88]) {
    assert.equal(Buffer.from(guest.slice(out+offset,out+offset+6)).toString('utf16le'),'UTC');
    assert.equal(mem.getUint16(out+offset+64,true),0);
  }
  assert.equal(guest[out+172],255);
});

test('autosave GetSystemTime matches FILETIME conversion and never overlaps the call frame',()=>{
  const guest=new Uint8Array(0x11000).fill(0xa5);
  const v=new DataView(guest.buffer);
  let utc=Date.UTC(2024,1,29,23,59,59,999);
  const {call,words}=processClock(guest,{utc:()=>utc});
  assert.equal(words('GetSystemTime'),1);
  assert.equal(words('GetLocalTime'),1);
  assert.equal(call('GetSystemTime',[out]).eax,0);
  assert.deepEqual(Array.from({length:8},(_,i)=>v.getUint16(out+2*i,true)),[2024,2,4,29,23,59,59,999]);
  assert.equal(guest[out-1],0xa5);
  assert.equal(guest[out+16],0xa5);
  call('GetSystemTimeAsFileTime',[out+32]);
  call('FileTimeToSystemTime',[out+32,out+48]);
  assert.deepEqual(guest.slice(out,out+16),guest.slice(out+48,out+64));
  assert.equal(call('GetLocalTime',[out+80]).eax,0);
  assert.deepEqual(guest.slice(out,out+16),guest.slice(out+80,out+96));
  const before=guest.slice();
  assert.throws(()=>call('GetLocalTime',[out],1,{start:out+10,end:out+19}),RangeError);
  assert.throws(()=>call('GetSystemTime',[out],1,{start:out+15,end:out+19}),RangeError);
  assert.throws(()=>call('GetSystemTime',[0x10ff1]),RangeError);
  utc=NaN;
  assert.throws(()=>call('GetSystemTime',[out]),RangeError);
  assert.deepEqual(guest,before);
});

test('CompareFileTime preserves sub-millisecond order and unsigned high words',()=>{
  const guest=new Uint8Array(0x12000);
  const view=new DataView(guest.buffer),clock=processClock(guest);
  assert.equal(clock.words('CompareFileTime'),2);
  const q=out+9;
  view.setBigUint64(out,0x8000000000000000n,true);
  view.setBigUint64(q,0x7fffffffffffffffn,true);
  const cmp=(a,b)=>clock.call('CompareFileTime',[a,b]).eax;
  assert.equal(cmp(out,q),1);
  assert.equal(cmp(q,out),0xffffffff);
  assert.equal(cmp(q,q),0);
  assert.throws(()=>cmp(out,guest.length-7),RangeError);
  assert.throws(()=>clock.call('CompareFileTime',[out,q],1,{start:q+7,end:q+12}),RangeError);
});
