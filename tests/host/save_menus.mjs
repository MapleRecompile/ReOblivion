// Exercise the real save/load click handlers with synthetic lists. Stop
// before constructing each dialog, then exercise its cancellation path.
import assert from 'node:assert/strict';
import {w,r,v,get,put,bytes,obj as menu,slot,cdecl} from './stream_fixture.mjs';

const tile=menu+256,link=tile+64,trait=link+32,rows=trait+64,input=menu+2048;
const registry=menu+4096,root=registry+256;
put(0xabee6c,registry);
v.setUint16(0xabee72,51,true);
put(root,0xa273ac);
put(root+0x44,menu);
put(0xae14f0,input);
put(0xad51d4,0);
put(tile+0x18,link);
put(link+8,trait);
v.setUint16(trait+24,0xfae,true);
put(rows,menu+512);
put(rows+4,rows+8);
put(rows+8,menu+768);

for (const [table,flag,onConfirm,onDelete] of [
  [0xa28d1c,0x64,0x59fff0,0x5a0df0],
  [0xa29d6c,0x5c,0x5c3e10,0x5c46d0]
]) {
  const load=table===0xa28d1c;
  for (const deleting of [false,true]) {
    bytes.fill(0,menu,menu+128);
    put(menu,table);
    put(menu+0x54,rows);
    put(input+0x118,deleting?4:0);
    assert.equal(slot(menu,13),load?1038:1039);
    bytes[menu+flag]=1;
    slot(menu,3,102,tile);
    bytes[menu+flag]=0;
    slot(menu,3,100,tile);
    if (load) {
      v.setFloat32(trait+4,2,true);
      slot(menu,3,103,tile); // Out of range
      v.setFloat32(trait+4,1,true);
    } else if (deleting) {
      slot(menu,3,101,tile); // New save row cannot be deleted
    }
    assert.deepEqual([get(menu+0x4c),get(menu+0x58),bytes[menu+flag]],[0,0,0]);
    w.enter(get(table+12));
    const sp=r[4];
    r[1]=menu;
    put(sp+4,102);
    put(sp+8,tile);
    for (let n=0;n<200 && w.pc()!==0x56d020;n++)
      assert.equal(w.run(1),0,'unexpected stop at '+w.pc().toString(16));
    assert.equal(w.pc(),0x56d020);
    const reply=get(r[4]+8);
    assert.equal(reply,deleting?onDelete:onConfirm);
    assert.equal(get(r[4]+12),1);
    if (load) assert.equal(get(menu+0x4c),menu+768);
    if (deleting || !load) assert.equal(get(menu+0x58),tile);

    // Load uses button 2 to cancel. Save and both deletes use it to accept.
    put(registry+4*(1038-1001),load?root:0);
    put(registry+4*(1039-1001),load?0:root);
    bytes[input+0xb0]=load && !deleting?2:1;
    bytes[menu+flag]=1;
    cdecl(reply);
    assert.deepEqual([bytes[input+0xb0],bytes[menu+flag]],[0xff,0]);
  }
}
console.log('load and save selections, invalid rows, busy state and four cancellation callbacks passed');
