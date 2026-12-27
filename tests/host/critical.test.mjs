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
