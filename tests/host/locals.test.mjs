import test from 'node:test';
import assert from 'node:assert/strict';
import {threadLocals} from '../../web/host/locals.mjs';

function setup() {
  const guest=new Uint8Array(3*65536), mem=new DataView(guest.buffer);
  const layout={regions:{tebTls:{startVA:65536,endVA:guest.length}},tebTlsStride:65536,threadSlots:2};
  const state=threadLocals(guest,layout);
  for (let i=1;i<=2;i++) {
    mem.setUint32(i*65536+0x18,i*65536,true);
    mem.setUint32(i*65536+0x2c,0x87654321,true);
    state.attach(i,i-1);
  }
  function call(name,args=[],tid=1) {
    const {eax,error}=state.call(name,args,tid);
    if (error!==undefined) state.setError(tid,error);
    return eax;
  }
  return {state,mem,call};
}
test('last error and dynamic TLS values follow thread, slot free/reuse resets every value',()=>{
  const {state,call,mem}=setup();
  call('SetLastError',[57],2);
  const slot=call('TlsAlloc');
  assert.equal(slot,0);
  assert.equal(call('TlsSetValue',[slot,0x5555]),1);
  assert.equal(call('TlsGetValue',[slot],2),0);
  assert.equal(call('GetLastError',[],2),0);
  assert.equal(call('TlsGetValue',[slot]),0x5555);
  assert.equal(mem.getUint32(0x1002c,true),0x87654321);
  assert.equal(call('TlsFree',[slot],2),1);
  assert.equal(call('TlsSetValue',[slot,1]),0);
  assert.equal(call('GetLastError'),87);
  assert.equal(call('GetLastError',[],2),0);
  assert.equal(call('TlsAlloc'),slot);
  assert.equal(call('TlsGetValue',[slot]),0);
  assert.equal(call('GetLastError'),0);
  assert.throws(()=>state.attach(3,0),/occupied/);
  state.detach(2);
  assert.throws(()=>call('GetLastError',[],2),/unknown/);
});
test('expansion slots, exhaustion, identity and single-worker atomic updates',()=>{
  const {call}=setup();
  for (let i=0;i<1088;i++) assert.equal(call('TlsAlloc'),i);
  assert.equal(call('TlsAlloc'),0xffffffff);
  assert.equal(call('TlsSetValue',[1087,7]),1);
  assert.equal(call('TlsGetValue',[1087]),7);
  assert.equal(call('GetCurrentThreadId',[],2),2);
  assert.equal(call('InterlockedExchange',[0x1f000,0xffffffff]),0);
  assert.equal(call('InterlockedIncrement',[0x1f000]),0);
  assert.equal(call('InterlockedDecrement',[0x1f000]),0xffffffff);
  assert.throws(()=>call('InterlockedIncrement',[0]),/address/);
});

test('null source process does not duplicate the current thread pseudo-handle',()=>{
  const {call,mem,state}=setup();
  const p=0x11000;
  mem.setUint32(p,0x87654321,true);
  const args=[0,call('GetCurrentThread'),0,p,0,0,0];
  assert.equal(call('DuplicateHandle',args),0);
  assert.equal(call('GetLastError'),6);
  assert.equal(mem.getUint32(p,true),0x87654321);
  args[0]=args[2]=call('GetCurrentProcess');
  assert.ok(state.call('DuplicateHandle',args,1).pending);
});

test('only well-formed MSVC debugger notifications can name an attached thread',()=>{
  const {state,mem}=setup();
  const p=0x11000, args=[0x406d1388,0,4,p];
  const invoke=(a=args)=>state.call('RaiseException',a,1);
  [0x1000,p+16,0xffffffff,0].forEach((n,i)=>mem.setUint32(p+i*4,n,true));
  new Uint8Array(mem.buffer,p+16,6).set(Buffer.from('Guest\0'));
  assert.equal(invoke().eax,0);
  mem.setUint32(p+8,2,true);
  assert.equal(invoke().eax,0);
  assert.deepEqual(state.names(),{1:'Guest',2:'Guest'});
  assert.ok(invoke([0xe06d7363,0,4,p]).pending);
  assert.ok(invoke([args[0],1,4,p]).pending);
  mem.setUint32(p+12,1,true);
  assert.ok(invoke().pending);
  state.detach(2);
  assert.deepEqual(state.names(),{1:'Guest'});
});

test('scalar CRT calls match ordinary TLS and last-error handling across threads and slots',()=>{
  const a=setup(),b=setup();
  const read=b.state.scalar('TlsGetValue');
  const error=b.state.scalar('GetLastError');
  const set=b.state.scalar('SetLastError');
  assert.equal(b.state.scalar('TlsSetValue'),undefined);
  for (let i=0;i<=65;i++) {
    assert.equal(a.call('TlsAlloc'),i);
    assert.equal(b.call('TlsAlloc'),i);
  }
  for (const i of [0,63,64,65]) {
    for (const x of [a,b]) x.call('TlsSetValue',[i,0xf0000000+i],2);
  }
  for (const x of [a,b]) x.call('TlsFree',[65]);
  for (const thread of [1,2]) for (const i of [0,63,64,65,1088,0xffffffff]) {
    assert.equal(set(thread,0xabcdef01),a.call('SetLastError',[0xabcdef01],thread));
    assert.equal(error(thread),a.call('GetLastError',[],thread));
    assert.equal(read(thread,i),a.call('TlsGetValue',[i],thread));
    for (const t of [1,2]) assert.equal(error(t),a.call('GetLastError',[],t));
  }
  assert.throws(()=>read(3,0),/unknown guest thread/);
});

test('scalar thread and reference count calls keep validation and wrapping arithmetic',()=>{
  const {state,mem}=setup(),p=0x12000;
  const increase=state.scalar('InterlockedIncrement'),decrease=state.scalar('InterlockedDecrement');
  assert.equal(state.scalar('GetCurrentThreadId')(2),2);
  assert.equal(decrease(1,p),0xffffffff);
  assert.equal(mem.getUint32(p,true),0xffffffff);
  assert.equal(increase(2,p),0);
  for (const addr of [0,p+1,mem.byteLength]) assert.throws(()=>increase(1,addr),/address/);
  state.detach(2);
  assert.throws(()=>decrease(2,p),/unknown guest thread/);
  assert.equal(mem.getUint32(p,true),0);
  assert.equal(state.scalar('InterlockedExchange'),undefined);
});

test('cached TEB follows live guest writes, detach and reassignment of both thread IDs',()=>{
  const {state,mem,call}=setup();
  const read=state.scalar('TlsGetValue'),error=state.scalar('GetLastError'),set=state.scalar('SetLastError');
  for (let i=0;i<1088;i++) assert.equal(call('TlsAlloc'),i);
  const first=65536,second=2*first,high=0x4000+4*(1087-64);
  for (const [tid,base] of [[1,first],[2,second],[1,first]]) {
    assert.equal(state.teb(tid),base);
    mem.setUint32(base+0x34,0xffffffff,true);
    assert.equal(error(tid),0xffffffff);
    mem.setUint32(base+high,0x80000000+tid,true);
    assert.equal(read(tid,1087),0x80000000+tid);
    assert.equal(error(tid),0);
  }
  state.detach(1);
  for (const tid of [0,1,undefined]) {
    assert.throws(()=>error(tid),/unknown guest thread/);
    assert.throws(()=>set(tid,77),/unknown guest thread/);
    assert.throws(()=>read(tid,1087),/unknown guest thread/);
  }
  state.detach(2);
  state.attach(1,1);
  state.attach(2,0);
  assert.equal(read(1,1087),0);
  assert.equal(read(2,1087),0);
  set(1,37);
  assert.equal(mem.getUint32(second+0x34,true),37);
  assert.equal(error(2),0);
  assert.equal(call('TlsFree',[1087],2),1);
  assert.equal(read(1,1087),0);
  assert.equal(error(1),87);
  assert.equal(call('TlsAlloc'),1087);
  assert.equal(read(1,1087),0);
  assert.equal(error(1),0);
});
