import {test} from 'node:test';
import assert from 'node:assert/strict';
import {gearTarget} from '../../tools/pit_gear.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

function fixture(container) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,x)=>view.setUint32(p,x,true);
  const root=0x2000,menu=0x2200,tile=0x3000;
  put(0xad51d4,0x8000);
  put(0x8040,0x9000);
  put(0x9048,0xa000);
  put(0xa00c,0x32a15);
  put(0xabee6c,0x1000);
  put(0x1000+(container?28:4),root);
  put(root+0x44,menu);
  put(menu,container?0xa27b0c:0xa28794);
  put(menu+4,root);
  put(menu+32,container?1008:1002);
  put(menu+0x44,0xa000);
  guest[menu+0x64]=1;
  put(root+0x34,0x2800);
  put(0x2808,tile);
  put(tile+16,root);
  let p=tile+128;
  put(tile+24,p);
  const values={0xfa1:2,0xfa8:container?32:1001,0xfac:600,0xfad:120,0xfaf:0,0xfc9:2,0xfca:50,0xfcb:360};
  for (const [id,v] of Object.entries(values)) {
    put(p,+id===0xfcb?0:p+48);
    put(p+8,p+12);
    view.setFloat32(p+16,v,true);
    if (+id===0xfaf) put(p+20,0x4000);
    view.setUint16(p+36,+id,true);
    p+=48;
  }
  guest.set(new TextEncoder().encode('Steel Shortsword'),0x4000);
  return {guest,put,read:(owned=[],source)=>gearTarget({guest,view},container,owned,undefined,source)};
}

test('take all requires the captain on the source side of the active container',()=>{
  const {read,put,guest}=fixture(true);
  assert.deepEqual(read(),{tile:0x3000,id:32,form:0,center:[150,312]});
  guest[0x2264]=0;
  assert.equal(read(),null);
  guest[0x2264]=1;
  put(0x2244,0x1000);
  assert.equal(read(),null);
  put(0x2244,0xa000);
  put(0x2800,0x2800);
  assert.throws(read,/menu tree/);
});

test('the thief and captain cannot substitute for one another on Take All',()=>{
  const {read,put}=fixture(true);
  assert.equal(read([],0x26be1),null);
  put(0xa00c,0x26be1);
  assert.equal(read(),null);
  assert.equal(read([],0x26be1).id,32);
  put(0x2244,0);
  put(0x9048,0);
  assert.equal(read([],0x26be1),null);
});

test('inventory choice requires a matching owned weapon and exact row label',()=>{
  const {read,put,guest}=fixture(false);
  assert.equal(read([0x66c44]),null);
  assert.equal(read([0x47abf]).form,0x47abf);
  guest[0x4000+16]=65;
  assert.equal(read([0x47abf]),null);
  put(0x3010,0);
  assert.throws(()=>read([0x47abf]),/menu tree/);
});

test('only the gear route extends past the captain interaction',()=>{
  assert.throws(()=>passageCheckpoint(true,true,false,true),/requires captain/);
  assert.equal(passageCheckpoint(true,true,true,true).begin(0),2250);
});

test('a gear restore uses a shorter passive window without changing the original stage 19 gate',()=>{
  const state={cg:30,mq:28,open:false,menus:[1004],player:[-100,3340,-821]};
  const rt={receiveInput(){assert.fail('unexpected key on Continue');}};
  const restore=passageCheckpoint(true,false,false,false,{restore:true});
  assert.equal(restore.begin(0),100);
  for (let n=0;n<=100;n++) restore.present(rt,n,state);
  restore.summary(100);
  restore.record.polls=1;
  assert.throws(()=>restore.summary(100),/invalid passage/);
  assert.throws(()=>passageCheckpoint(true,true,false,false,{restore:true}),/invalid gear/);
  const normal=passageCheckpoint(true);
  normal.begin(0);
  normal.present(rt,0,state);
  assert.throws(()=>normal.summary(1100),/invalid passage/);
});

test('gear save is not armed until the HUD settles and no quest modal is active',async()=>{
  const {gearCheckpoint}=await import('../../tools/gear_checkpoint.mjs');
  const check=gearCheckpoint();
  const rt={receiveInput(){assert.fail('premature save');}};
  check.present(rt,1700,{menus:[1004]},undefined);
  check.present(rt,1719,{menus:[1004]},1700);
  for (const menus of [[1004,1011],[1004,1008],[1004,1009],[]])
    check.present(rt,1720,{menus},1700);
  assert.equal(check.record.down,undefined);
  assert.deepEqual(check.record.samples,[]);
});

test('only exact healing potion stacks permit offscreen row lookup for scrolling',()=>{
  const {read,guest}=fixture(false);
  const data=new DataView(guest.buffer);
  data.setFloat32(0x3000+128+2*48+16,1100,true);
  assert.throws(()=>read([0x47abf]),/bounds/);
  for (const label of ['Weak Potion of Healing','Weak Potion of Healing (3)','Weak Potion of Healing (2)']) {
    guest.set(new TextEncoder().encode(label+'\0'),0x4000);
    assert.deepEqual(read([0x9310]).center,[150,562]);
    assert.equal(read([0x47abf]),null);
  }
  guest.set(new TextEncoder().encode('Weak Potion of Healing (20)\0'),0x4000);
  assert.equal(read([0x9310]),null);
});
