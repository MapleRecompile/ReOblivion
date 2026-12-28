import { test } from 'node:test';
import assert from 'node:assert/strict';
import { criticalSections } from '../../web/host/critical.mjs';

test('recursion, contention, release and retry use guest thread identities',()=>{
  const memory=new Uint8Array(0x20000), p=0x10000;
  const cs=criticalSections(memory);
  const call=(op,t=1)=>cs.call(op+'CriticalSection',[p],t);
  call('Initialize');
  assert.throws(()=>call('Initialize'),/already/);
  call('Enter');
  call('Enter');
  assert.equal(new DataView(memory.buffer).getUint32(p+8,true),2);
  assert.throws(()=>call('Leave',2),/non-owner/);
  assert.throws(()=>call('Delete'),/owned/);
  assert.equal(call('TryEnter',2).eax,0);
  call('Leave');
  assert.equal(call('Enter',2).waitFor,1);
  call('Leave');
  assert.equal(call('TryEnter',2).eax,1);
  call('Leave',2);
  call('Delete');
  assert.equal(cs.count(),0);
  assert.throws(()=>call('Enter'),/unknown/);
  assert.throws(()=>cs.call('InitializeCriticalSection',[0x1fffc],1),/address/);
});

test('scalar lock transitions preserve the guest record, ownership and wait protocol',()=>{
  const p=0x10000;
  const a=new Uint8Array(0x11000),b=new Uint8Array(a.length);
  const baseline=criticalSections(a),fast=criticalSections(b);
  for (const cs of [baseline,fast]) cs.call('InitializeCriticalSectionAndSpinCount',[p,0x80000100],1);
  for (const [op,id] of [['Enter',1],['Enter',1],['Enter',2],['Leave',1],['Enter',2],['Leave',1],
                         ['Enter',2],['Leave',2]]) {
    const name=op+'CriticalSection';
    const expected=baseline.call(name,[p],id);
    const result=fast.scalar(name)(id,p);
    assert.deepEqual(typeof result==='number'?{eax:result}:result,expected);
    assert.deepEqual(a.subarray(p,p+24),b.subarray(p,p+24));
    assert.equal(fast.available(p,1),baseline.available(p,1));
  }
  assert.throws(()=>fast.scalar('LeaveCriticalSection')(1,p),/non-owner/);
  assert.throws(()=>fast.scalar('EnterCriticalSection')(1,p+1),/address/);
  assert.equal(fast.scalar('TryEnterCriticalSection'),undefined);
});

test('colliding addresses retain independent ownership and delete invalidates cached records',()=>{
  const guest=new Uint8Array(new ArrayBuffer(0x13008),5,0x13000);
  const cs=criticalSections(guest),view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const enter=cs.scalar('EnterCriticalSection'),leave=cs.scalar('LeaveCriticalSection');
  const a=0x10000,b=a+4*509,owner=0xf0000001;
  const record=p=>Array.from({length:6},(_,i)=>view.getUint32(p+4*i,true));
  const init=(p,spin)=>cs.call('InitializeCriticalSectionAndSpinCount',[p,spin],1);
  init(a,0x80000041);
  init(b,42);
  assert.equal(enter(owner,a),1);
  assert.equal(enter(2,b),1);
  assert.deepEqual(enter(2,a),{waitFor:owner});
  assert.equal(cs.available(a,2),false);
  assert.equal(cs.call('TryEnterCriticalSection',[b],owner).eax,0);
  assert.equal(cs.available(b,2),true);
  const before=guest.slice();
  assert.throws(()=>leave(owner,b),/non-owner/);
  assert.throws(()=>cs.call('DeleteCriticalSection',[a],owner),/owned/);
  assert.throws(()=>enter(0,a),/caller/);
  assert.throws(()=>enter(1,a+1),/address/);
  assert.throws(()=>enter(1,b+4*509),/unknown/);
  assert.deepEqual(guest,before);
  guest.fill(0xcc,a,a+24);
  assert.equal(enter(owner,a),1);
  assert.deepEqual(record(a),[0,1,2,owner,0,65]);
  assert.deepEqual(record(b),[0,0,1,2,0,42]);
  assert.equal(leave(owner,a),0);
  assert.equal(leave(owner,a),0);
  assert.equal(leave(2,b),0);
  for (const p of [a,b]) {
    assert.equal(cs.call('DeleteCriticalSection',[p],1).eax,0);
    assert.throws(()=>enter(1,p),/unknown/);
    init(p,77);
    assert.equal(enter(3,p),1);
    assert.deepEqual(record(p),[0,0,1,3,0,77]);
    assert.equal(leave(3,p),0);
    assert.equal(cs.call('DeleteCriticalSection',[p],1).eax,0);
    assert.throws(()=>leave(3,p),/unknown/);
    assert.throws(()=>enter(3,p),/unknown/);
  }
  assert.equal(cs.count(),0);
});

test('startup retries a blocked Enter without charging a turn or disturbing the frame',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  for (const mutableBindings of [false,true]) {
    const guest=new Uint8Array(0x30000),{buffer}=guest,view=new DataView(buffer);
    const critical=criticalSections(guest),pc=0x20000,p=0x11000,ret=0x401001,sp=0x13000;
    critical.mutableBindings=mutableBindings;
    const name='EnterCriticalSection',symbol='kernel32.dll!'+name;
    const w={memory:{buffer},guest:()=>0,capacity:()=>guest.length,cpu_bytes:()=>36,
      module_count:()=>1,regs:()=>0,module_table:()=>64,stop_address:()=>80};
    const put=(p,x)=>view.setUint32(p,x,true),read=p=>view.getUint32(p,true);
    put(64,0x400000);
    put(68,0x10000);
    put(80,2);
    const turns=[];
    const scheduling={yields:()=>false,completed(event,yields,site){
      turns.push([event,yields,site]);
      return event;
    }};
    const host=startupHost(w,[{dll:'kernel32.dll',stubVA:pc,name}],{critical,scheduling});
    const arm=esp=>{put(32,pc);put(16,esp);put(esp,ret);put(esp+4,p);};
    const marker=Object.freeze({handled:true}),site=0x401010;
    critical.call('InitializeCriticalSection',[p],1);
    critical.call(name,[p],1);
    arm(sp);
    const before=guest.slice();
    assert.deepEqual(host.handle(2,site,marker),{handled:false,pc,symbol,reason:'wait',owner:1,address:p});
    assert.deepEqual(guest,before);
    assert.equal(host.completed().size,0);
    assert.deepEqual(turns,[]);
    critical.call('LeaveCriticalSection',[p],1);
    assert.equal(host.handle(2,site,marker),marker);
    assert.deepEqual(turns,[[marker,false,site]]);
    assert.equal(read(p+12),2);
    critical.call('LeaveCriticalSection',[p],2);
    // Successful sync overwrites an aliased frame after reading the return PC and argument.
    arm(p);
    assert.deepEqual(host.handle(1,site),{handled:true,pc,symbol,esp:p,next:ret,eax:1,site,thread:1});
    assert.deepEqual([read(0),read(16),read(32),read(p),read(p+4)],[1,p+8,ret,0,0]);
    assert.equal(turns.length,2);
    assert.equal(host.completed().get(symbol),2);
  }
});
