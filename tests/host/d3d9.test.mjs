import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';

function setup(profile) {
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout), d3d=direct3D(api,profile);
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider,d3d.provider]);
  api.bind(table);
  assert.equal(d3d.provider.call('Direct3DCreate9',[31]),0);
  const ptr=d3d.provider.call('Direct3DCreate9',[32]);
  const invoke=(index,...args)=>{
    const row=table.find(x=>x.stubVA===api.get(api.get(ptr)+index*4));
    assert.equal(row.stackWords,args.length+1);
    return api.provider.call(row.name,[ptr,...args],1);
  };
  return {guest,api,invoke};
}

test('D3D9 adapter enumeration bounds, mode layout, failure and final release',()=>{
  const {guest,api,invoke}=setup();
  const p=0x11001;
  guest.fill(0xcc,p-1,p+1101);
  assert.equal(invoke(4),1);
  assert.equal(invoke(5,1,0,p),0x8876086c);
  assert.equal(guest[p],0xcc);
  assert.equal(invoke(5,0,0,p),0);
  assert.equal(guest[p-1],0xcc);
  assert.equal(guest[p+1100],0xcc);
  assert.equal(invoke(6,0,22),3);
  assert.equal(invoke(6,0,0xffff),0);
  const mode=()=>[0,4,8,12].map(i=>api.get(p+i));
  assert.equal(invoke(7,0,22,0,p),0);
  assert.deepEqual(mode(),[640,480,60,22]);
  assert.equal(invoke(7,0,22,1,p),0);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(7,0,22,3,p),0x8876086c);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(8,0,p),0);
  assert.deepEqual(mode(),[1024,768,60,22]);
  assert.equal(invoke(2).eax,0);
  assert.equal(api.stats().length,0);
});

test('adapter flags follow the tested format subset and failed checks preserve outputs',()=>{
  const {guest,api,invoke}=setup({bc:true,limits:{maxTextureDimension2D:2048,maxVertexBuffers:4}});
  const p=0x12000;
  guest.fill(0xad,p-1,p+305);
  assert.equal(invoke(14,0,2,p),0x8876086a);
  assert.equal(api.get(p),0xadadadad);
  assert.equal(invoke(14,0,1,p),0);
  assert.equal(api.get(p+88),2048);
  assert.equal(api.get(p+188),4);
  assert.equal(api.get(p+196),0xfffe0200);
  assert.equal(api.get(p+204),0xffff0200);
  assert.equal(guest[p-1],0xad);
  assert.equal(guest[p+304],0xad);
  assert.equal(invoke(9,0,1,22,21,1),0);
  assert.equal(invoke(10,0,1,22,0,3,0x31545844),0);
  assert.equal(setup().invoke(10,0,1,22,0,3,0x31545844),0x8876086a);
  assert.equal(invoke(10,0,1,22,2,1,75),0);
  assert.equal(invoke(12,0,1,22,21,80),0);
  assert.equal(invoke(12,0,1,22,21,77),0x8876086a);
  api.put(p,42);
  assert.equal(invoke(11,0,1,21,1,4,p),0x8876086a);
  assert.equal(api.get(p),42);
  assert.equal(invoke(11,0,1,21,1,0,p),0);
  assert.equal(api.get(p),1);
});
