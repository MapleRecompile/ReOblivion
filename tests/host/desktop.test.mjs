import {test} from 'node:test';
import assert from 'node:assert/strict';
import {desktop} from '../../web/host/desktop.mjs';

test('window lookups are case-insensitive, scoped and exclude child windows',()=>{
  const guest=new Uint8Array(0x11000);
  const windows=new Map();
  const [api]=desktop(guest,{windows});
  const find=(a,b)=>api.call('FindWindowA',[a,b]);
  guest.set(new TextEncoder().encode('OBLIVION\0Title\0'),65536);
  assert.deepEqual(find(65536,0),{eax:0});
  windows.set(1,{parent:4,className:'Oblivion',title:'Title'});
  assert.deepEqual(find(65536,0),{eax:0});
  windows.set(2,{className:'Oblivion',title:'Title'});
  assert.equal(find(65536,65545).eax,2);
  assert.equal(find(0,65545).eax,2);
  assert.equal(find(65545,0).eax,0);
  assert.ok(find(9,0).pending);
});
test('guest account includes NUL in the output length, short buffer stays intact',()=>{
  const guest=new Uint8Array(0x11000);
  const [,api]=desktop(guest);
  const call=()=>api.call('GetUserNameA',[65536,65600]);
  assert.equal(call().error,122);
  assert.equal(guest[65536],0);
  assert.equal(guest[65600],7);
  assert.equal(call().eax,1);
  assert.equal(new TextDecoder().decode(guest.slice(65536,65543)),'Player\0');
  assert.throws(()=>api.call('GetUserNameA',[65600,65600]),RangeError);
});

test('button swap state is private to the desktop and returns the previous setting',async()=>{
  const {windowClasses}=await import('../../web/host/windows.mjs');
  const guest=new Uint8Array(0x20000);
  const a=windowClasses(guest),b=windowClasses(guest);
  assert.equal(a.user.call('SwapMouseButton',[1]).eax,0);
  assert.equal(a.swapped(),true);
  assert.equal(b.swapped(),false);
  assert.equal(a.user.call('SwapMouseButton',[0]).eax,1);
  assert.equal(a.user.call('GetDoubleClickTime',[]).eax,500);
});
