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
