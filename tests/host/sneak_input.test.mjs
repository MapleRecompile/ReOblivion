import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sneakWalk} from '../../tools/sneak_input.mjs';

test('sneak toggle needs a closed stage 80 tutorial and releases even when the cell disappears',()=>{
  const path=Array.from({length:10},(_,i)=>[i===9?31:19+i,0,i*120,0]);
  assert.throws(()=>sneakWalk(path.slice(1)),/patrol path/);
  const route=sneakWalk(path),events=[];
  const player=0x10000,cell=0x11000,patrol=0x12000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x380bd],
    [cell+0x48,patrol],[patrol+12,0x3b526],[patrol+28,patrol+256],[patrol+268,0x3b525]]);
  const read=p=>fields.get(p)??0;
  const rt={view:{getUint32:read,getFloat32:read},guest:new Uint8Array(0x20000),receiveInput:e=>events.push(e)};
  const state={x:0,y:0,z:0,yaw:0,pitch:0.13,main:0x13000,cg:30,mq:76,menus:[1004]};
  route.present(rt,111,state);
  state.mq=80;
  route.present(rt,115,state);
  assert.deepEqual(events.map(e=>[e.type,e.code]),[['keydown','KeyW'],['keyup','KeyW']]);
  route.record.sneak.closed=120;
  route.present(rt,127,state);
  assert.equal(route.record.down,undefined);
  route.present(rt,128,state);
  fields.set(player+0x40,0);
  route.present(rt,130,state);
  assert.deepEqual(events.slice(-2),[{type:'keydown',code:'ControlLeft'},{type:'keyup',code:'ControlLeft'}]);
  assert.equal(route.record.up,130);
});
