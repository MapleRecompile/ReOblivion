import {test} from 'node:test';
import assert from 'node:assert/strict';
import {menuSnapshot} from '../../tools/hud_snapshot.mjs';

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
