import assert from 'node:assert/strict';
import test from 'node:test';
import {magicWalk} from '../../tools/magic_input.mjs';

function fixture(extended=false) {
  const player=0x10000,cell=0x12000,rat=0x13000,root=0x14000,camera=0x15000;
  const words=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22ff6],
    [cell+0x48,rat],[rat+12,0x38819],[rat+28,rat+256],[rat+268,0xcd335],
    [rat+44,950],[rat+52,100],[0xad52dc,root],[root+0x280,camera],[camera,0xa3b528],
    [camera+0x178,124]]);
  const get=p=>words.get(p)??0,events=[];
  const rt={view:{getUint32:get,getFloat32:get},receiveInput:e=>events.push(e)};
  const walk=magicWalk(extended);
  const state={x:0,y:0,z:100,yaw:Math.PI/2,pitch:0,main:0x16000,cg:30,mq:52,menus:[1004]};
  const step=n=>{
    words.set(camera+0x170,state.x);
    walk.present(rt,n,state);
  };
  return {words,state,step,events,record:walk.record,rat};
}

test('passive restore precedes movement, casts are paired and a modal stops movement',()=>{
  const {step,state,events,record}=fixture();
  for (let i=100;i<111;i++) step(i);
  assert.deepEqual(events,[]);
  step(111);
  state.x=300;
  step(114);
  state.menus.push(1011);
  for (let i=115;i<200;i++) step(i);
  assert.deepEqual(record.keys,[[111,true],[115,false]]);
  assert.deepEqual(record.casts,[114]);
  assert.deepEqual(events.map(e=>[e.code,e.type]),[
    ['KeyW','keydown'],['KeyC','keydown'],['KeyW','keyup'],['KeyC','keyup']]);
});

test('casting requires the live tutorial rat in front of the player and within range',()=>{
  const {words,state,step,events,rat}=fixture();
  state.x=500;
  state.yaw=0;
  step(120);
  state.yaw=Math.PI/2;
  words.set(rat+0xb0,1);
  step(123);
  assert.ok(events.every(e=>e.type==='mousemove'));
  words.set(rat+268,0x2509b);
  assert.throws(()=>step(126),/tutorial rat/);
});

test('a single cast leads into paired melee input, death releases held controls',()=>{
  const {words,state,step,events,rat,record}=fixture();
  state.x=300;
  for (let i=111;i<=160;i++) step(i);
  state.x=820;
  for (let i=161;i<=165;i++) step(i);
  words.set(rat+0xb0,1);
  for (let i=166;i<=200;i++) step(i);
  assert.deepEqual(record.casts,[111]);
  assert.deepEqual(record.attacks,[162]);
  assert.deepEqual(events.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup']);
  assert.equal(record.keys.at(-1)[1],false);
});

test('a dying rat at the handoff is sampled through death without further controls',()=>{
  const {step,words,rat,record,events}=fixture();
  words.set(rat+0xb0,1);
  step(628);
  step(650);
  for (let n=651;n<690;n++) step(n);
  words.set(rat+0xb0,2);
  step(690);
  assert.deepEqual(record.changes.map(r=>[r.n,r.dead]),[[628,1],[690,2]]);
  assert.equal(record.trail.at(-1).n,650);
  assert.deepEqual(events,[]);
});

test('live fight can still approach and land its first strike after frame 650',()=>{
  const {step,state,words,record,rat,events}=fixture(true);
  state.x=300;
  step(114);
  step(117);
  words.set(rat+44,1434);
  state.x=1032;
  step(624);
  step(650);
  step(651);
  assert.deepEqual(record.keys,[[114,true]]);
  state.x=1310;
  step(750);
  step(754);
  words.set(rat+0xb0,1);
  step(755);
  words.set(rat+0xb0,2);
  step(830);
  assert.deepEqual(record.keys.at(-1),[755,false]);
  assert.deepEqual(record.attacks,[750]);
  assert.deepEqual(events.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup']);
  assert.equal(record.changes.at(-1).dead,2);
  assert.equal(record.trail.at(-1).n,830);
});
