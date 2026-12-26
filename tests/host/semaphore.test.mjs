import {test} from 'node:test';
import assert from 'node:assert/strict';
import {semaphores} from '../../web/host/semaphore.mjs';

function start() {
  const guest=new Uint8Array(0x11000);
  let now=100;
  const api=semaphores(guest,{microseconds:()=>now});
  const create=(n,m)=>api.call('CreateSemaphoreA',[0,n,m,0],1);
  const wait=(h,ms)=>api.call('WaitForSingleObject',[h,ms],1);
  const release=(h,n,p=0)=>api.call('ReleaseSemaphore',[h,n,p],2);
  const close=h=>api.call('CloseHandle',[h],2);
  return {guest,api,create,wait,release,close,advance:ms=>now+=1000*ms};
}
test('wait consumes exactly one count and wakeup retry preserves the original deadline',()=>{
  const {guest,create,wait,release,close,advance}=start();
  const h=create(1,2).eax;
  assert.equal(wait(h,0).eax,0);
  assert.equal(wait(h,0).eax,258);
  const pending=wait(h,20);
  assert.equal(pending.deadline,20100);
  advance(19);
  assert.deepEqual(wait(h,20),pending);
  assert.ok(close(h).pending);
  assert.equal(release(h,2).eax,1);
  assert.equal(wait(h,20).eax,0);
  assert.equal(release(h,1,65536).eax,1);
  assert.equal(guest[65536],1);
  assert.equal(release(h,1).error,298);
  assert.equal(close(h).eax,1);
  assert.equal(wait(h,0).error,6);
});
test('invalid requests preserve counts, timeout and unbounded wait are distinct',()=>{
  const {api,create,wait,release,advance}=start();
  assert.equal(create(2,1).error,87);
  assert.ok(api.call('CreateSemaphoreA',[0,1,1,1],1).pending);
  const h=create(0,1).eax;
  assert.throws(()=>release(h,1,1),RangeError);
  assert.equal(wait(h,10).pending,'wait');
  advance(10);
  assert.equal(wait(h,10).eax,258);
  assert.equal(wait(h,0xffffffff).deadline,Infinity);
  advance(100000);
  release(h,1);
  assert.equal(wait(h,0xffffffff).eax,0);
});
