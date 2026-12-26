import {test} from 'node:test';
import assert from 'node:assert/strict';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {readFiles} from '../../web/vfs/read_files.mjs';

test('a split BSA read retries atomically after a short second range',async()=>{
  const guest=new Uint8Array(512*1024), view=new DataView(guest.buffer);
  const path=65536, count=66000, out=70000, size=256*1024;
  const log=[];
  let fault=true;
  const source={files:[{path:'Data/Test.bsa',bytes:size}],async readAt(name,start,n) {
    log.push([name,start,n]);
    return new Uint8Array(n-(fault && start?1:0)).fill(start?2:1);
  }};
  const mount=mountReadOnly([{id:'game',source}],1);
  const {call,stats}=readFiles(guest,{mount});
  function open(name) {
    guest.set(Buffer.from(name+'\0'),path);
    return call('CreateFileA',[path,0x80000000,3,0,3,128,0]);
  }
  assert.ok(open('../Data/test.bsa').pending);
  assert.equal(open('Data/missing.bsa').error,2);
  const h=open('DATA\\test.BSA').eax;
  const args=[h,out,size,count,0];
  assert.throws(()=>call('ReadFile',[h,out,size,out,0]),/overlapping/);
  assert.throws(()=>call('ReadFile',args,1,{start:out,end:out+4}),/invalid/);
  const failed=call('ReadFile',args,1);
  assert.equal(failed.pending,'io');
  assert.equal(call('ReadFile',args,1).ready,failed.ready);
  assert.equal(call('ReadFile',args,2).pending,'file busy');
  assert.equal(call('SetFilePointer',[h,0,0,0]).pending,'file busy');
  await assert.rejects(failed.ready,/short read/);
  assert.equal(stats().read,0);
  fault=false;
  await call('ReadFile',args,1).ready;
  assert.equal(call('ReadFile',[h,out+1,size,count,0],1).pending,'file busy');
  assert.equal(guest[out],0);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(call('ReadFile',args,1).eax,1);
  assert.equal(view.getUint32(count,true),size);
  assert.equal(guest[out],1);
  assert.equal(guest[out+size-1],2);
  assert.deepEqual(log,[0,1,0,1].map(i=>['Data/Test.bsa',i*131072,131072]));
  assert.equal(call('ReadFile',args,1).eax,1);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.deepEqual(stats(),{opens:1,read:size,handles:0});
});
