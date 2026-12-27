import test from 'node:test';
import assert from 'node:assert/strict';
import {enterDungeon} from '../../tools/dungeon_input.mjs';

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
});
