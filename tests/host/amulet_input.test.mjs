import {test} from 'node:test';
import assert from 'node:assert/strict';
import {amuletWalk} from '../../tools/amulet_input.mjs';

function fixture() {
  const player=0x10000,cell=0x11000,gate=0x12000,emperor=0x13000,assassin=0x14000;
  const manager=0x15000,layer=0x16000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22282],[0xae14f0,manager],
    [manager+0x1c,1],[manager+0x68,layer],[layer+0x18,layer+64],[layer+72,layer+128],
    [layer+152,0xfae],[layer+132,2],[emperor+48,80],[assassin+48,95]]);
  for (const [i,p,id] of [[0,gate,0x1760f],[1,emperor,0x32a18],[2,assassin,0x1e703]]) {
    const node=cell+0x48+i*8;
    fields.set(node,p).set(node+4,i===2?0:node+8).set(p+12,id).set(p+28,p+256);
  }
  const read=p=>fields.get(p)??0;
  const guest=new Uint8Array(0x20000);
  guest[gate+260]=0x18;
  const events=[],rt={guest,view:{getUint32:read,getUint16:read,getFloat32:read},receiveInput:e=>events.push(e)};
  const path=Array.from({length:25},(_,i)=>[i===24?108:i,0,i*120,0]);
  const walk=amuletWalk(path,true);
  walk.record.heal.hud=280;
  const state={x:0,y:0,z:0,yaw:0,pitch:0.18,cg:72,mq:82,menus:[1004],main:0x17000};
  return {state,fields,manager,player,emperor,assassin,events,guest,record:walk.record,
    step:n=>walk.present(rt,n,state)};
}

test('do not start the final conversation before the stage or with a different speaker',()=>{
  const {state,fields,manager,emperor,assassin,events,step,record}=fixture();
  fields.set(manager+0xc8,emperor);
  step(900);
  state.cg=73;
  fields.set(manager+0xc8,assassin);
  step(903);
  assert.equal(record.down,undefined);
  fields.set(manager+0xc8,emperor);
  step(906);
  state.cg=74;
  step(908);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
});

test('attack only after the game restores controls, stop when the assassin falls',()=>{
  const {state,fields,manager,assassin,player,guest,step,events,record}=fixture();
  fields.set(manager+0xc8,assassin);
  guest[player+0x5c0]=1;
  state.cg=74;
  step(1200);
  state.cg=80;
  step(1203);
  assert.equal(record.attacks.length,0);
  guest[player+0x5c0]=0;
  step(1206);
  fields.set(assassin+0xb0,1);
  step(1210);
  step(1230);
  assert.deepEqual(events.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup']);
  assert.equal(record.attacks[0].target,0x1e703);
});
