import {test} from 'node:test';
import assert from 'node:assert/strict';
import {windowClasses} from '../../web/host/windows.mjs';

const p=0x10004,hwnd=0x65000000,proc=0x405b00;
function fixture() {
  const guest=new Uint8Array(0x11000).fill(0xaa);
  const {user,post}=windowClasses(guest,new Map([[hwnd,{hwnd,thread:1,proc}]]));
  const peek=(id,handle=0,min=0,max=0,flags=1)=>user.call('PeekMessageA',[p,handle,min,max,flags],id);
  return {guest,user,post,peek,fields:new Uint32Array(guest.buffer,p,7)};
}

test('movie worker cannot remove or overwrite the main thread MSG',()=>{
  const {user,post,peek,fields,guest}=fixture();
  assert.equal(user.words('PeekMessageA'),5);
  post(1,{hwnd,msg:5,w:7,l:8,time:13,x:-1,y:23});
  assert.throws(()=>post(4,{hwnd,msg:5}),/owner/);
  assert.equal(peek(4).eax,0);
  assert.equal(peek(4,hwnd).error,1400);
  assert.equal(peek(1,0,6,7).eax,0);
  assert.ok(guest.every(b=>b===0xaa));
  assert.equal(peek(1,hwnd,5,5,0).eax,1);
  assert.deepEqual([...fields],[hwnd,5,7,8,13,0xffffffff,23]);
  assert.equal(peek(1).eax,1);
  assert.equal(peek(1).eax,0);
  assert.equal(guest[p+28],0xaa);
  assert.equal(user.call('TranslateMessage',[p],1).eax,0);
  const {sequence}=user.call('DispatchMessageA',[p],1);
  assert.deepEqual(sequence.next().value,{target:proc,args:[hwnd,5,7,8],data:undefined});
  assert.deepEqual(sequence.next({eax:123}),{done:true,value:123});
});

test('MSG checks bounds before removal and preserves filtered queue order',()=>{
  const {user,post,peek,fields}=fixture();
  post(1,{hwnd,msg:0x100});
  post(1,{msg:0x12,w:7});
  assert.throws(()=>user.call('PeekMessageA',[p,0,0,0,1],1,{start:p+27,end:p+32}),/buffer/);
  assert.throws(()=>user.call('PeekMessageA',[0x10fe5,0,0,0,1],1),/buffer/);
  assert.ok(peek(1,0,0,0,0x10001).pending);
  assert.equal(peek(1,0xffffffff,1,2).eax,1);
  assert.equal(fields[1],0x12);
  assert.equal(user.call('DispatchMessageA',[p],1).eax,0);
  assert.equal(peek(1).eax,1);
  assert.equal(fields[1],0x100);
  assert.ok(user.call('TranslateMessage',[p],1).pending);
  assert.equal(peek(1).eax,0);
});
