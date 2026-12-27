import {test} from 'node:test';
import assert from 'node:assert/strict';
import {classInput} from '../../tools/class_input.mjs';

function fixture() {
  const table=0x10000,root=0x11000,menu=0x12000,selected=0x13000,manager=0x14000;
  const done=0x15000,dialogRoot=0x16000,dialog=0x17000,confirm=0x18000;
  const player=0x19000,base=0x1a000;
  const fields=new Map([[0xad51d4,player],[player+28,base],[0xabee6c,table],[0xae14f0,manager],
    [table+29*4,root],[root+0x44,menu],[menu,0xa279f4],[menu+4,root],[menu+32,1030],
    [menu+0x3c,selected],[selected+12,0x23787],[manager+0x98,done],[root+0x34,root+100],
    [root+108,done],[done+16,root],[table,dialogRoot],[dialogRoot+0x44,dialog],[dialog,0xa2952c],
    [dialog+4,dialogRoot],[dialog+32,1001],[dialog+0x38,confirm]]);
  for (const [tile,id] of [[done,4],[confirm,5]]) {
    let link=tile+0x18;
    for (const [key,value] of [[0xfa1,2],[0xfa8,id],[0xfac,280],[0xfad,400],[0xfc9,2],
                               [0xfca,60],[0xfcb,160],[0xfdd,1]]) {
      const node=tile+(key-0xfa0)*64+128;
      fields.set(link,node).set(node+8,node+16).set(node+40,key).set(node+20,value);
      link=node;
    }
  }
  const read=p=>fields.get(p)??0;
  const events=[],rt={view:{getUint32:read,getFloat32:read,getUint16:read},receiveInput:e=>events.push(e)};
  const record={clicks:[],notice:{clicks:[],closed:100}};
  const state={menus:[1004,1030],cg:87,mq:84,stages:[84]};
  return {state,fields,selected,base,manager,confirm,dialog,record,events,
    step:n=>classInput(rt,n,record,state,{walk(){}})};
}

test('confirm only the recommended playable class through its own message callback',()=>{
  const {fields,step,state,selected,base,manager,confirm,dialog,record,events}=fixture();
  step(120);
  step(123);
  assert.equal(record.chosen,0x23787);
  state.menus.push(1001);
  fields.set(manager+0x98,confirm).set(dialog+0x5c,0x5c6470);
  step(144);
  assert.equal(record.clicks.length,1);
  fields.set(dialog+0x5c,0x589b30);
  step(148);
  fields.set(base+0x104,selected);
  state.menus=[1004];
  step(151);
  assert.equal(record.applied.id,0x23787);
  assert.deepEqual(record.clicks.map(e=>e.button),[4,5]);
  assert.deepEqual(events.map(e=>e.type),['mousedown','mouseup','mousedown','mouseup']);
});

test('leave custom or changed recommendations untouched',()=>{
  const {fields,step,selected,events}=fixture();
  fields.set(selected+12,0xdeadbeef);
  step(120);
  fields.set(selected+12,0x23787);
  step(124);
  assert.deepEqual(events,[]);
});

test('only the class tutorial accepts a cleared active quest at MQ01 stage 84',()=>{
  const player=0x1000,table=0x2000,root=0x3000,menu=0x4000,main=0x5000;
  const fields=new Map([[0xad51d4,player],[0xabee6c,table],[table+40,root],[root+0x44,menu],
    [menu,0xa28384],[menu+4,root],[menu+32,1011],[main+12,0x1e723]]);
  const events=[];
  const rt={view:{getUint32:p=>fields.get(p)??0},receiveInput:e=>events.push(e)};
  function run(override={}) {
    const record={clicks:[],notice:{clicks:[]}};
    const state={cg:87,mq:84,stages:[82,84],menus:[1011,1030],...override};
    for (let n=100;n<=125;n++)
      classInput(rt,n,record,state,{main,cursor:[320,298],duration:300,walk(){}});
    return record.notice;
  }
  run({cg:86});
  run({stages:[82]});
  run({menus:[1011,1030,1009]});
  fields.set(main+12,0x1e724);
  run();
  fields.set(main+12,0x1e723).set(player+0x5f4,0x6000);
  run();
  assert.deepEqual(events,[]);
  fields.set(player+0x5f4,0);
  assert.deepEqual(run().clicks,[[120,320,298]]);
  assert.deepEqual(events.slice(-2).map(e=>e.type),['mousedown','mouseup']);
});
