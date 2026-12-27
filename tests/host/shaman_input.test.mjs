import assert from 'node:assert/strict';
import {test} from 'node:test';
import {searchShaman} from '../../tools/shaman_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

function fixture() {
  const values=new Map(),events=[];
  const player=0x10000,cell=0x11000,main=0x12000,rat=0x13000,body=0x14000,menu=0x15000;
  const root=0x16000,table=0x17000;
  values.set(0xad51d4,player).set(player+0x40,cell).set(player+0x5f4,main).set(main+12,0x1e723);
  values.set(cell+0x48,rat).set(cell+0x4c,cell+0x50).set(cell+0x50,body);
  for (const [actor,id,base] of [[rat,0x37e40,0x2509b],[body,0x15985a,0x159859]]) {
    values.set(actor+12,id).set(actor+28,actor+512).set(actor+524,base);
  }
  values.set(body+0xb0,2);
  values.set(0xabee6c,table).set(table+40,root).set(root+0x44,menu);
  values.set(menu,0xa28384).set(menu+4,root).set(menu+32,1011).set(0xae29dc,1);
  const read=p=>values.get(p)??0;
  const rt={view:{getUint32:read,getFloat32:read},receiveInput:e=>events.push(e)};
  const state={x:1380,y:3647,z:-871,yaw:Math.PI,pitch:0,menus:[1004,1011],main,cg:30,mq:52,cursor:[320,240]};
  const route=searchShaman();
  function run(start,end) {
    for (let n=start;n<=end;n++) route.present(rt,n,state);
  }
  return {values,events,run,state,menu,player,record:route.record};
}

test('a longer route requires the verified breach path',()=>{
  const gear={restore:true};
  assert.throws(()=>passageCheckpoint(true,false,false,false,gear,false,true),/breach/);
  assert.equal(passageCheckpoint(true,false,false,false,gear,true,true).begin(0),1500);
});

test('a different quest, stage, payload or menu cannot trigger the corridor walk',()=>{
  for (const change of [f=>f.state.mq=72,f=>f.state.cursor=null,f=>f.values.set(f.player+0x5f4,0),
    f=>f.values.set(f.menu+0x28,1),f=>f.values.set(f.menu+0x34,4),f=>f.values.set(f.menu,0)]) {
    const f=fixture();
    change(f);
    f.run(640,695);
    assert.deepEqual(f.events,[]);
  }
});

test('acknowledgement is paired and a new modal releases held movement',()=>{
  const {state,events,record,run}=fixture();
  run(640,664);
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousemove','mousedown','mouseup']);
  state.menus=[1004];
  run(665,690);
  assert.equal(record.closed,665);
  assert.deepEqual(record.keys,[[680,true]]);
  state.menus.push(1011);
  run(691,740);
  assert.deepEqual(record.keys,[[680,true],[691,false]]);
  assert.equal(events.at(-1).type,'keyup');
  assert.equal(record.clicks.length,1);
});
