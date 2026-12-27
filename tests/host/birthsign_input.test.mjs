import {test} from 'node:test';
import assert from 'node:assert/strict';
import {birthsignInput} from '../../tools/birthsign_input.mjs';

function fixture() {
  const player=0x10000,table=0x11000,root=0x12000,menu=0x13000,pane=0x14000;
  const manager=0x15000,box=0x16000,dialog=0x17000,done=0x18000,yes=0x19000;
  const fields=new Map([[0xad51d4,player],[0xabee6c,table],[table+31*4,root],[root+0x44,menu],
    [menu,0xa29e7c],[menu+4,root],[menu+32,1032],[menu+0x3c,3],[menu+0x28,pane],[menu+0x34,done],
    [0xae14f0,manager],[table,box],[box+0x44,dialog],[dialog,0xa2952c],[dialog+4,box],
    [dialog+32,1001],[dialog+0x38,yes],[dialog+0x5c,0x5c6470]]);
  const read=p=>fields.get(p)??0,events=[];
  const rt={view:{getUint32:read,getUint16:read,getFloat32:read},receiveInput:e=>events.push(e)};
  function traits(tile,id,index=0) {
    const entries=[[0xfa1,2],[0xfa8,id],[0xfaa,index],[0xfb0,0x1fd91+index],[0xfc9,2],
      [0xfca,40],[0xfcb,80],[0xfdd,1]];
    fields.set(tile+24,tile+128);
    entries.forEach(([key,val],i)=>{
      const ptr=tile+128+i*64;
      fields.set(ptr,i+1<entries.length?ptr+64:0).set(ptr+8,ptr+12).set(ptr+36,key).set(ptr+16,val);
    });
  }
  traits(done,4);
  traits(yes,5);
  const row=0x20000;
  for (let i=0;i<13;i++) {
    const tile=row+i*1024,node=pane+128+i*16;
    fields.set(node,read(pane+0x34)).set(pane+0x34,node).set(node+8,tile).set(tile+16,pane);
    traits(tile,99,i);
  }
  const record={clicks:[]};
  function step(n,hover,menus=[1032]) {
    fields.set(manager+0x98,hover);
    birthsignInput(rt,n,record,menus);
  }
  return {step,record,events,player,fields,row,done,yes,menu,dialog};
}

test('select by displayed order, confirm only the same sign, release across menu teardown',()=>{
  const {step,record,events,player,fields,row,done,yes,menu,dialog}=fixture();
  step(200,0);
  step(224,0);
  assert.equal(events.at(-1).type,'mousemove');
  step(228,row);
  step(231,row);
  fields.set(menu+0x48,row).set(menu+0x40,0x1fd99);
  step(244,done);
  assert.equal(record.clicks.length,1);
  fields.set(menu+0x40,0x1fd91);
  step(248,done);
  step(251,0);
  fields.set(dialog+0x5c,0);
  step(264,yes,[1001,1032]);
  assert.equal(record.clicks.length,2);
  fields.set(dialog+0x5c,0x5c6470);
  step(268,yes,[1001,1032]);
  fields.set(player+0x644,0x40000).set(0x4000c,0x1fd91);
  step(271,0,[1004]);
  assert.deepEqual(record.applied,{n:271,id:0x1fd91});
  assert.deepEqual(record.clicks.map(c=>c.kind),['select','done','confirm']);
  assert.equal(events.filter(e=>e.type==='mouseup').length,3);
});

test('birthsign selection rejects a different SkillsMenu mode or corrupted list',()=>{
  const {fields,menu,step,row}=fixture();
  fields.set(menu+0x3c,2);
  assert.throws(()=>step(200,row),/wrong birthsign/);
  fields.set(menu+0x3c,3);
  step(200,row);
  fields.set(0x14000+128,0x14000+128);
  assert.throws(()=>step(224,row),/invalid birthsign list/);
});
