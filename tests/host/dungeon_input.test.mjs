import test from 'node:test';
import assert from 'node:assert/strict';
import {enterDungeon,keyMessage} from '../../tools/dungeon_input.mjs';

test('only a matching actionable door starts travel, with a key release during cell unload',()=>{
  const events=[],route=enterDungeon();
  const player=0x10000,cell=0x11000,door=0x12000,manager=0x13000,tile=0x14000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x1fbb9],
    [cell+0x48,door],[door+12,0x248b2],[door+28,door+256],[door+268,0x4e86f],
    [0xae14f0,manager],[manager+0x1c,1],[manager+0x68,tile],[manager+0xc8,door],
    [tile+0x18,tile+64],[tile+72,tile+128],[tile+152,0xfae],[tile+132,2]]);
  const read=p=>fields.get(p)??0;
  const rt={view:{getUint32:read,getFloat32:read,getUint16:read},receiveInput:e=>events.push(e)};
  const step=(n,menus=[1004])=>route.present(rt,n,{menus,x:2100,y:2960,z:-870},{n:1000});
  step(1007);
  step(1008,[1004,1011]);
  fields.set(manager+0xc8,0);
  step(1009);
  assert.deepEqual(events,[]);
  fields.set(manager+0xc8,door);
  step(1010);
  fields.set(player+0x40,0);
  step(1011,[1007]);
  step(1012,[1007]);
  assert.deepEqual(events,[{type:'keydown',code:'Space'},{type:'keyup',code:'Space'}]);
  fields.set(player+0x40,cell).set(cell+12,0x22ff6).set(door+12,0x25041).set(door+268,0x2485c);
  step(1020);
  assert.deepEqual(route.record.changes.map(r=>r.id),[0x1fbb9,0,0x22ff6]);
  assert.equal(route.record.trail.at(-1).back,0x2485c);
});

test('only the single hovered confirmation for this pending key use receives a click',()=>{
  const player=0x10000,cell=0x11000,door=0x12000,manager=0x13000,button=0x14000;
  const table=0x15000,root=0x16000,menu=0x17000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x1fbb9],
    [cell+0x48,door],[door+12,0x248b2],[0xae14f0,manager],[manager+0x98,button],
    [0xabee6c,table],[table,root],[root+0x44,menu],[menu,0xa2952c],[menu+4,root],
    [menu+32,1001],[menu+0x34,button],[menu+0x5c,0x4ae820],[0xadac5c,door]]);
  const read=p=>fields.get(p)??0;
  const events=[],route=enterDungeon();
  const rt={view:{getUint32:read,getFloat32:read,getUint16:read},receiveInput:e=>events.push(e)};
  const step=n=>route.present(rt,n,{menus:[1004,1001],x:2100,y:2960,z:-870});
  route.record.down=1000;
  let node=button+128;
  fields.set(button+24,node);
  for (const [id,val] of [[0xfa1,2],[0xfac,500],[0xfad,600],[0xfc9,2],[0xfca,48],[0xfcb,80],[0xfdd,1]]) {
    fields.set(node+8,node+12).set(node+12+24,id).set(node+16,val);
    fields.set(node,id===0xfdd?0:node+48);
    node+=48;
  }
  for (const [p,value] of [[menu+0x5c,0x5a7940],[0xadac5c,0],[menu+0x38,button]]) {
    const old=read(p);
    fields.set(p,value);
    step(1012);
    fields.set(p,old);
  }
  assert.deepEqual(events,[]);
  fields.set(manager+0x98,0);
  step(1016);
  assert.deepEqual(events.pop(),{type:'mousemove',dx:320,dy:262});
  fields.set(manager+0x98,button);
  step(1020);
  step(1023);
  step(1024);
  assert.deepEqual(events,[{type:'mousedown',button:0},{type:'mouseup',button:0}]);
  events.length=0;
  const exit={down:1100};
  const confirm=(n,id)=>keyMessage(rt,n,exit,[1001],id,0x22282,0x2282e);
  confirm(1112,0x22282); // the prison door is still pending
  fields.set(cell+12,0x22282).set(door+12,0x2282e);
  confirm(1116,0x1fbb9);
  assert.deepEqual(events,[]);
  confirm(1120,0x22282);
  confirm(1123,0x22282);
  assert.deepEqual(events,[{type:'mousedown',button:0},{type:'mouseup',button:0}]);
});

test('only the completed stage 34 tutorial permits a reply and a single F5 in the new cell',()=>{
  for (const scenario of ['callback','wrong-stage','other-cell','valid']) {
    const player=0x10000,cell=0x11000,main=0x12000,stage=0x13000,menu=0x14000;
    const table=0x15000,root=0x16000,door=0x17000;
    const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,scenario==='other-cell'?0x1fbb9:0x22ff6],
      [player+0x5f4,main],[main+12,0x1e723],[main+0x40,stage],[cell+0x48,door],
      [door+12,0x25041],[door+28,door+256],[door+268,0x2485c],[0xabee6c,table],[table+40,root],
      [root+0x44,menu],[menu,0xa28384],[menu+4,root],[menu+32,1011],[0xae29dc,1],
      [menu+0x28,scenario==='callback'?0x651db0:0]]);
    const guest=new Uint8Array(0x20000);
    guest.set([scenario==='wrong-stage'?52:34,1],stage);
    const events=[],route=enterDungeon(true);
    const rt={guest,view:{getUint32:p=>fields.get(p)??0},receiveInput:e=>events.push(e)};
    route.record.down=1000;
    for (let n=1050;n<1150;n++) {
      const menus=n<1080?[1004,1011]:n===1107?[1007]:[1004];
      route.present(rt,n,{x:14,y:383,z:130,menus,main,mq:52,cg:30,cursor:[320,298]});
    }
    assert.deepEqual(events.map(e=>e.code??e.type),scenario==='valid'?
      ['mousemove','mousemove','mousedown','mouseup','F5','F5']:[]);
    if (scenario==='valid') {
      assert.equal(route.record.save.down,1105);
      assert.equal(route.record.save.up,1107);
    }
  }
});
