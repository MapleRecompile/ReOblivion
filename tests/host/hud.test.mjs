import {test} from 'node:test';
import assert from 'node:assert/strict';
import {menuSnapshot,mainMenuRun,activeMenuSnapshot} from '../../tools/hud_snapshot.mjs';

test('HUD requires reciprocal menu ownership and unique descendants',()=>{
  const mem=new Uint32Array(0x20000/4);
  const guest=new Uint8Array(mem.buffer);
  const menu=0x11000,root=0x12000,tile=0x13000;
  const put=(p,v)=>{mem[p/4]=v;};
  put(menu,0xa284c4);
  put(menu+4,root);
  put(menu+32,1004);
  put(root,0xa273ac);
  put(root+0x44,menu);
  put(menu+40,tile);
  put(menu+44,tile);
  put(menu+48,0xfffffffc);
  put(menu+52,root);
  put(menu+0x4c,tile+128);
  put(tile+16,root);
  put(tile+128+16,tile);
  const pool={base:0x10000,size:0x4000};
  const report=()=>menuSnapshot(guest,[pool,pool]);
  assert.deepEqual(report(),[{menuId:1004,bound:[1,91]}]);
  for (const [table,id] of [[0xa291a4,1044],[0xa29694,1015],[0xa28a9c,1007]]) {
    put(menu,table);
    assert.deepEqual(report(),[]);
    put(menu+32,id);
    assert.deepEqual(report(),[{menuId:id,bound:id===1007?[]:[2]}]);
  }
  put(menu,0xa284c4);
  put(menu+32,1004);
  put(tile+16,tile+128);
  assert.deepEqual(report(),[{menuId:1004,bound:[]}]);
  put(root+0x44,menu+4);
  assert.deepEqual(report(),[]);
  put(root+0x44,menu);
  assert.deepEqual(menuSnapshot(guest,[{base:menu,size:88},{base:menu,size:0xffffffff}]),[]);
});

test('menu continuity pins the first owner and checks all seven chains on every call',()=>{
  const guest=new Uint8Array(0x20000),mem=new DataView(guest.buffer);
  const put=(p,v)=>mem.setUint32(p,v,true);
  const root=0x11004,tile=0x12000;
  const next=mainMenuRun(guest,{startVA:0x10000,endVA:0x20000});
  assert.equal(next(),null);
  function install(owner) {
    put(root,0xa273ac);
    put(root+0x44,owner);
    put(owner,0xa291a4);
    put(owner+4,root);
    put(owner+32,1044);
    for (const i of [0,2,3,4,5,6,7]) {
      put(owner+40+4*i,tile+32*i);
      put(tile+32*i+16,root);
    }
  }
  install(0x14000);
  for (let i=0;i<120;i++) assert.deepEqual(next(),[2,3,4,5,6,7,8]);
  put(tile+16,0);
  assert.equal(next(),null);
  install(0x15000);
  assert.equal(next(),null);
});

test('inventory and sparse map bindings require live children and matching identities',()=>{
  const guest=new Uint8Array(0x20000),mem=new DataView(guest.buffer);
  const put=(p,v)=>mem.setUint32(p,v,true);
  const menu=0x11000,root=0x12000,a=0x13000,b=0x14000;
  const snapshot=()=>menuSnapshot(guest,[{base:root,size:0x48}]);
  put(root,0xa273ac);
  put(root+0x44,menu);
  put(menu,0xa28794);
  put(menu+4,root);
  put(menu+32,1002);
  put(menu+40,a);
  put(menu+56,b);
  put(a+16,root);
  put(b+16,a);
  assert.deepEqual(snapshot(),[{menuId:1002,bound:[9,13]}]);
  put(menu,0xa29324);
  assert.deepEqual(snapshot(),[]);
  put(menu+32,1023);
  put(menu+56,0);
  put(menu+116,b);
  assert.deepEqual(snapshot(),[{menuId:1023,bound:[9,63]}]);
  put(a+16,b);
  assert.deepEqual(snapshot(),[{menuId:1023,bound:[]}]);
});

test('unknown menu tables report candidate IDs only after reciprocal root validation',()=>{
  const guest=new Uint8Array(0x20000),mem=new DataView(guest.buffer);
  const put=(p,v)=>mem.setUint32(p,v,true);
  const root=0x11000,menu=0x12000,pool={base:root,size:0x48},unknown=new Map();
  put(root,0xa273ac);
  put(root+0x44,menu);
  put(menu,0xa00000);
  put(menu+32,9999);
  assert.deepEqual(menuSnapshot(guest,[pool],false,unknown),[]);
  assert.equal(unknown.size,0);
  put(menu+4,root);
  assert.deepEqual(menuSnapshot(guest,[pool,pool],false,unknown),[]);
  assert.deepEqual([...unknown],[[menu,{menuId:9999,table:0xa00000}]]);
});

test('live HUD scan follows replacement, checks slot and reciprocal links, and ignores retired roots',()=>{
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer),rt={guest,view};
  const put=(p,x)=>view.setUint32(p,x,true),table=0x20000;
  const unknown=new Map(),read=()=>activeMenuSnapshot(rt,unknown);
  assert.deepEqual(read(),[]);
  put(0xabee6c,table);
  view.setUint16(0xabee72,60,true);
  function install(root,menu,id,vtable) {
    put(root,0xa273ac);put(root+0x44,menu);
    put(menu,vtable);put(menu+4,root);put(menu+32,id);
    put(menu+40,menu+256);put(menu+272,root);
    put(table+4*(id-1001),root);
  }
  install(0x30000,0x31000,1004,0xa284c4);
  install(0x32000,0x33000,1009,0xa27e34);
  assert.deepEqual(read(),menuSnapshot(guest,[{base:0x30000,size:0x4000}]));
  put(table+32,0);put(table+16,0x32000);
  assert.deepEqual(read(),[{menuId:1004,bound:[1]}]);
  install(0x34000,0x35000,1004,0xa00000);
  assert.deepEqual(read(),[]);
  assert.deepEqual([...unknown.values()],[{menuId:1004,table:0xa00000}]);
  put(0x35000,0xa284c4);put(0x35004,0x30000);
  assert.deepEqual(read(),[]);
  put(table+12,0xfffffffc);
  assert.deepEqual(read(),[]);
  put(0xabee6c,guest.length-4);
  assert.throws(read,/table/);
  view.setUint16(0xabee72,129,true);
  put(0xabee6c,table);
  assert.throws(read,/table/);
});
