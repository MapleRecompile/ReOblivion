import test from 'node:test';
import assert from 'node:assert/strict';
import {zombieWalk} from '../../tools/zombie_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

function fixture() {
  const player=0x10000,cell=0x11000,main=0x12000,zombie=0x20000;
  const values=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22ff6]]);
  [[0x491fc,0x51445],[0x387da,0x387d8],[0x387db,0x387d8],[0x387d9,0x521e3],
    [0x38172,0x2509b],[0x38173,0x2509b],[0x38171,0x2509b]].forEach(([id,base],i)=>{
    const actor=zombie+i*0x1000,link=cell+0x48+i*8;
    values.set(link,actor).set(link+4,i===6?0:link+8).set(actor+12,id).set(actor+28,actor+0x400);
    values.set(actor+0x40c,base).set(actor+44,1100).set(actor+48,i<4?2100-i*30:3900).set(actor+52,-65);
  });
  const get=p=>values.get(p)??0,events=[],route=zombieWalk();
  const rt={view:{getUint32:get,getFloat32:get},receiveInput:e=>events.push(e)};
  const state={x:1100,y:1960,z:-65,yaw:0,pitch:0,menus:[1004],cg:30,mq:52,main};
  const step=(n,dead=2)=>route.present(rt,n,state,{changes:[{dead}]});
  return {step,state,events,values,zombie,player,cell,record:route.record};
}

test('the ramp starts only after the first fight and validates each live reference',()=>{
  const f=fixture();
  f.step(651,1);
  assert.deepEqual(f.events,[]);
  f.values.set(f.zombie+0x40c,0x123);
  assert.throws(()=>f.step(654),/ramp actor/);
  const route={restoreDungeon:true,magic:{zombie:true}};
  const check=passageCheckpoint(true,false,false,false,undefined,false,false,route);
  assert.equal(check.begin(0),2200);
});

test('focus on zombie before switching to the nearest runner, release on modal and unload',()=>{
  const f=fixture();
  f.step(660);
  f.state.menus.push(1011);
  f.step(661);
  f.step(664);
  assert.deepEqual(f.record.keys,[[660,true],[661,false]]);
  f.values.set(f.zombie+0xb0,1);
  f.state.menus.pop();
  f.step(678);
  f.values.set(f.player+0x40,0);
  f.step(682);
  assert.deepEqual(f.record.attacks.map(a=>a.id),[0x491fc,0x387d9]);
  assert.deepEqual(f.events.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup','mousedown','mouseup']);
});

test('rats that ran back to the entrance cannot pull the player out of the west tunnel',()=>{
  const f=fixture();
  f.values.set(f.zombie+0xb0,2);
  for (let i=1;i<4;i++) f.values.set(f.zombie+i*0x1000+44,340).set(f.zombie+i*0x1000+48,240);
  let n=660;
  for (const [x,y,yaw] of [[1080,340,0],[1110,760,0],[1115,1320,0],[1110,1840,-0.24],
    [1030,2160,-Math.PI/2],[475,2176,-Math.PI/2],[-155,2176,0],[-160,2560,0],[-160,3060,0]]) {
    Object.assign(f.state,{x,y,yaw});
    f.step(n);
    n+=3;
  }
  assert.deepEqual(f.record.keys,[[660,true],[684,false]]);
  assert.equal(f.record.reached.length,9);
  assert.deepEqual(f.record.attacks,[]);
});
