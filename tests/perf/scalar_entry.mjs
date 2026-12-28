// Compare a private scalar-entry host against the normal host with controllable
// stop, CPU, stdcall and retry state. No Wasm image or guest files required.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import {startupHost} from '../../web/host/startup.mjs';

const trial=process.argv[2];
if (!trial) throw Error('expected a private host tree with scalar_entry.patch');
const other=await import(pathToFileURL(resolve(trial,'web/host/startup.mjs')));
assert.notEqual(other.startupHost,startupHost);

function exercise(create,{mutable,legacy}) {
  const buffer=new ArrayBuffer(0x30000),view=new DataView(buffer);
  const get=p=>view.getUint32(p,true),put=(p,x)=>view.setUint32(p,x,true);
  const regs=3,stop=128,sp=0x18003,ret=0x401234,first=0x20000;
  let mismatch=0,wait=true;
  const w={memory:{buffer},regs:()=>regs,guest:()=>0,capacity:()=>buffer.byteLength,
    module_count:()=>1,module_table:()=>64,cpu_bytes:()=>36,
    stop_reason:()=>get(stop),pc:()=>get(regs+32)+mismatch};
  if (!legacy) w.stop_address=()=>stop;
  put(64,0x400000);
  put(68,0x2000);
  put(stop,2);
  const events=[];
  function dispatch(name,thread,arg) {
    events.push({name,thread,arg});
    if (wait) return {waitFor:7};
    if (name==='Zero') return thread;
    if (name==='Alias') put(arg,0);
    return arg;
  }
  const locals={mutableBindings:mutable,words:name=>name==='Zero'?0:1,
    scalar:name=>(thread,arg)=>dispatch(name,thread,arg),
    call:(name,[arg],thread)=>dispatch(name,thread,arg)};
  const rows=['Retry','Zero','Alias','Invalid'].map((name,i)=>({
    dll:'kernel32.dll',name,stubVA:first+16*i,stackWords:[1,0,1,2][i]}));
  rows.push({...rows[0],stubVA:first+96}); // Hole before an alias.
  const host=create(w,rows,{locals});
  function arm(offset=0,top=sp,arg=0xffffffff) {
    put(regs+32,first+offset);
    put(regs+16,top);
    if (top+8<=buffer.byteLength) {put(top,ret);put(top+4,arg);}
  }
  arm();
  const before=new Uint8Array(buffer).slice();
  const blocked=host.handle(5);
  assert.equal(blocked.owner,7);
  assert.deepEqual(new Uint8Array(buffer),before);
  assert.equal(host.completed().size,0);
  wait=false;
  put(sp+4,0x80000001);
  assert.equal(host.handle(5).eax,0x80000001);
  assert.equal(get(regs+16),sp+8);
  arm(16);
  assert.equal(host.handle(5).eax,5);
  assert.equal(get(regs+16),sp+4);
  arm(32,sp,sp);
  assert.equal(host.handle(5).eax,sp);
  assert.equal(get(sp),0);
  assert.equal(get(regs+32),ret);
  arm(96);
  assert.equal(host.handle(5).eax,0xffffffff);
  assert.equal(host.completed().get('kernel32.dll!Retry'),2);
  arm(48);
  assert.throws(()=>host.handle(),/signature/);
  for (const offset of [1,64,80]) {
    arm(offset);
    assert.throws(()=>host.handle(),/unexpected import/);
  }
  for (const top of [65535,buffer.byteLength-7,0xffffffff]) {
    arm(0,top);
    assert.throws(()=>host.handle(),/guest stack/);
  }
  arm();
  put(sp,0x402000);
  assert.throws(()=>host.handle(),/return PC/);
  arm();
  put(stop,0);
  assert.throws(()=>host.handle(),/no pending/);
  if (legacy) {
    put(stop,2);
    mismatch=16;
    assert.throws(()=>host.handle(),/unexpected import/);
  }
  assert.equal(events.length,5);
  return {events,blocked,calls:host.completed(),bytes:new Uint8Array(buffer)};
}

for (const mutable of [false,true]) for (const legacy of [false,true]) {
  const config={mutable,legacy};
  assert.deepEqual(exercise(other.startupHost,config),exercise(startupHost,config));
}
console.log('Scalar entry matches all four binding and stop combinations');
