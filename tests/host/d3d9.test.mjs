import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {direct3D} from '../../web/host/d3d9.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';

function setup() {
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout), d3d=direct3D(api);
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
  assert.equal(invoke(6,0,22),2);
  assert.equal(invoke(6,0,0xffff),0);
  const mode=()=>[0,4,8,12].map(i=>api.get(p+i));
  assert.equal(invoke(7,0,22,0,p),0);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(7,0,22,2,p),0x8876086c);
  assert.deepEqual(mode(),[800,600,60,22]);
  assert.equal(invoke(8,0,p),0);
  assert.deepEqual(mode(),[1024,768,60,22]);
  assert.equal(invoke(2).eax,0);
  assert.equal(api.stats().length,0);
});
