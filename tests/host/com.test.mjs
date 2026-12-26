import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {dynamicImports,boundModules} from '../../web/host/modules.mjs';

test('private stdcall slots preserve identity and cannot be resolved as guest module exports',()=>{
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const com=guestCom(guest,layout);
  const iid='0102030405060708090a0b0c0d0e0f10';
  com.define('Test',iid,[['Sum',3]]);
  com.define('Other','f'.repeat(32),[]);
  const imports=dynamicImports({dynamic_base:()=>0x30000},layout,[],[com.provider]);
  com.bind(imports);
  const bytes=(p,s)=>guest.set(Buffer.from(s,'hex'),p);
  const ptr=0x10010, out=0x10040;
  guest.set(Buffer.from('@com\0'),ptr);
  assert.equal(boundModules(imports,layout,guest).handle(ptr),undefined);
  let disposed=0;
  const h=com.make('Test',(n,[a,b])=>n==='Sum'?a+b:undefined,()=>disposed++);
  const invoke=(index,...args)=>com.provider.call(imports[index].name,[h,...args]);
  assert.equal(com.get(com.get(h)+12),imports[3].stubVA);
  assert.equal(invoke(3,2,4),6);
  assert.ok(invoke(4,ptr,out).pending);
  bytes(ptr,iid);
  assert.equal(invoke(0,ptr,ptr).eax,0);
  assert.equal(com.get(ptr),h);
  bytes(ptr,'0000000000000000c000000000000046');
  assert.equal(invoke(0,ptr,out).eax,0);
  assert.equal(com.get(out),h);
  assert.equal(invoke(0,ptr,h).eax,0x80004003);
  bytes(ptr,'f'.repeat(32));
  assert.equal(invoke(0,ptr,out).eax,0x80004002);
  assert.equal(com.get(out),0);
  assert.equal(invoke(1).eax,4);
  for (let n=3;n>=0;n--) assert.equal(invoke(2).eax,n);
  assert.equal(disposed,1);
  assert.equal(com.get(h),0);
  assert.ok(invoke(2).pending);
  assert.equal(com.stats().length,0);
});

test('secondary interface pointers share one IUnknown and disposal lifetime',()=>{
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout);
  api.define('Base','1'.repeat(32),[]);
  api.define('View','2'.repeat(32),[]);
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider]);
  api.bind(table);
  const root=api.make('Base'), view=api.make('View',undefined,undefined,root);
  const call=(slot,...args)=>api.provider.call(table[slot].name,args);
  guest.fill(0x22,0x10000,0x10010);
  assert.equal(call(0,root,0x10000,0x10100).eax,0);
  assert.equal(api.get(0x10100),view);
  guest.set(Buffer.from('0000000000000000c000000000000046','hex'),0x10000);
  assert.equal(call(3,view,0x10000,0x10100).eax,0);
  assert.equal(api.get(0x10100),root);
  assert.equal(call(2,root).eax,2);
  assert.equal(call(2,root).eax,1);
  assert.equal(call(5,view).eax,0);
  assert.equal(api.get(root),0);
  assert.equal(api.get(view),0);
  assert.deepEqual(api.stats(),[]);
});

test('each successful COM initialization needs one matching thread-local release',()=>{
  const api=guestCom(new Uint8Array(0x90000),{regions:{callbacks:{startVA:0x50000,endVA:0x90000}}});
  const call=api.ole.call;
  assert.equal(call('CoInitialize',[1],1),0x80070057);
  assert.equal(call('CoInitialize',[0],1),0);
  assert.equal(call('CoInitialize',[0],1),1);
  assert.equal(call('CoInitialize',[0],2),0);
  assert.equal(call('CoUninitialize',[],1),0);
  assert.deepEqual(api.apartments(),{1:1,2:1});
  assert.equal(call('CoUninitialize',[],1),0);
  assert.ok(call('CoUninitialize',[],1).pending);
  assert.equal(call('CoUninitialize',[],2),0);
  assert.deepEqual(api.apartments(),{});
});

test('inherited resource IIDs return the same receiver and increment the same count',()=>{
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout);
  assert.throws(()=>api.ancestor('R','1'.repeat(32),'T'),/invalid/);
  api.ancestor('R','1'.repeat(32));
  api.ancestor('B','2'.repeat(32),'R');
  api.define('T','3'.repeat(32),[],'B');
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider]);
  api.bind(table);
  assert.throws(()=>api.make('R'),/invalid/);
  const ptr=api.make('T');
  for (const value of [0x11,0x22,0x33]) {
    guest.fill(value,0x10000,0x10010);
    assert.equal(api.provider.call(table[0].name,[ptr,0x10000,0x10020]).eax,0);
    assert.equal(api.get(0x10020),ptr);
  }
  assert.equal(api.drop(ptr),3);
});
