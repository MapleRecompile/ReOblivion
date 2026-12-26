import { test } from 'node:test';
import assert from 'node:assert/strict';
import { boundModules } from '../../web/host/modules.mjs';

test('named modules are case-insensitive, symbols preserve case and ordinal identity',()=>{
  const bytes=new Uint8Array(0x40000);
  const put=(ptr,s)=>bytes.set(new TextEncoder().encode(s+'\0'),ptr);
  put(0x10000,'FiLe.dll'); put(0x10100,'Test'); put(0x10200,'test'); put(0x10300,'#11');
  const imports=[{dll:'file.dll',name:'Test',stubVA:0x20000},
                 {dll:'file.dll',ordinal:11,stubVA:0x20010}];
  const layout={regions:{imports:{startVA:0x20000,endVA:0x40000}}};
  const api=boundModules(imports,layout,bytes);
  const handle=api.handle(0x10000);
  assert.equal(handle,0x30000);
  assert.equal(api.address(handle,0x10100),0x20000);
  assert.equal(api.address(handle,11),0x20010);
  for (const p of [0x10200,0x10300,12]) assert.equal(api.address(handle,p),undefined);
  assert.equal(api.address(handle+1,11),undefined);
  assert.throws(()=>api.handle(1),/invalid ANSI/);
  bytes.fill(65,0x20000,0x20200);
  assert.throws(()=>api.handle(0x20000),/terminated/);
  assert.throws(()=>boundModules([{...imports[0],stubVA:handle}],layout,bytes),/collision/);
});
