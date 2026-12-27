import {test} from 'node:test';
import assert from 'node:assert/strict';
import {ambushWalk} from '../../tools/ambush_input.mjs';

function fixture() {
  const player=0x10000,cell=0x11000,main=0x12000,emperor=0x13000,manager=0x14000,layer=0x15000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22288],
    [cell+0x48,emperor],[emperor+12,0x32a18],[emperor+28,emperor+256],[emperor+268,0x23f2e],
    [emperor+48,100],[0xae14f0,manager],[manager+0x1c,1],[manager+0x68,layer],
    [layer+0x18,layer+64],[layer+72,layer+128],[layer+152,0xfae],[layer+132,2]]);
  const read=p=>fields.get(p)??0;
  const events=[],rt={guest:new Uint8Array(0x18000),view:{getUint32:read,getUint16:read,getFloat32:read},
    receiveInput:e=>events.push(e)};
  const path=Array.from({length:24},(_,i)=>[i===23?83:i,0,200*i,0]);
  const walk=ambushWalk(path,true);
  const state={x:0,y:0,z:0,yaw:0,pitch:0.15,main,cg:30,mq:82,menus:[1004]};
  return {fields,state,manager,emperor,events,step:n=>walk.present(rt,n,state),record:walk.record};
}

test('stop walking at detection and require a live emperor under the crosshair',()=>{
  const {fields,state,manager,emperor,events,step,record}=fixture();
  step(102);
  state.cg=40;
  step(103);
  assert.deepEqual(record.keys,[[102,true],[103,false]]);
  state.cg=42;
  step(105);
  step(107);
  assert.deepEqual(events.filter(e=>e.code==='ControlLeft').map(e=>e.type),['keydown','keyup']);
  fields.set(manager+0xc8,emperor+64);
  step(129);
  assert.equal(record.meeting.down,undefined);
  fields.set(manager+0xc8,emperor);
  fields.set(manager+0x1c,0);
  step(132);
  assert.equal(record.meeting.down,undefined);
  fields.set(manager+0x1c,1);
  step(135);
  step(137);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
  assert.equal(record.meeting.ref,0x32a18);
});

test('wrong actor or unexpected load cannot drive ambush movement',()=>{
  const {fields,emperor,state,step,events}=fixture();
  fields.set(emperor+268,0x23f2b);
  assert.throws(()=>step(102),/wrong ambush actor/);
  state.menus.push(1007);
  assert.throws(()=>step(105),/cell change/);
  assert.deepEqual(events,[]);
});
