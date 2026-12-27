import {test} from 'node:test';
import assert from 'node:assert/strict';
import {passageWalk} from '../../tools/passage_walk.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

const state={cg:19,mq:10,open:false,player:[786,-7,-111],menus:[1004]};

test('a passage checkpoint only requests F5 once and requires two successful polls in the closed cell',()=>{
  const cp=passageCheckpoint(false),events=[],rt={receiveInput:event=>events.push(event)};
  const end=cp.begin(2510);
  assert.throws(()=>cp.begin(2550),/start/);
  for (let i=2511;i<=end;i++) cp.present(rt,i,state);
  assert.deepEqual(events,[{type:'keydown',code:'F5'},{type:'keyup',code:'F5'}]);
  assert.throws(()=>cp.summary(end),/checkpoint/);
  cp.record.polls=2;
  cp.summary(end);
  assert.throws(()=>cp.summary(end-1),/checkpoint/);
  for (const change of [{open:true},{cg:17},{mq:0},{menus:[1009,1004]}]) {
    const first=cp.record.frames[0];
    cp.record.frames[0]={...first,...change};
    assert.throws(()=>cp.summary(end),/checkpoint/);
    cp.record.frames[0]=first;
  }
});

test('a restarted route samples the initial HUD without saving over it',()=>{
  const cp=passageCheckpoint(true),events=[];
  assert.throws(()=>cp.begin(1),/start/);
  const end=cp.begin(0);
  for (let i=0;i<=end;i++) cp.present({receiveInput:e=>events.push(e)},i,state);
  assert.equal(cp.record.frames[0].n,0);
  assert.deepEqual(events,[]);
  cp.summary(end);
  cp.record.polls=1;
  assert.throws(()=>cp.summary(end),/checkpoint/);
});


test('the player waits for all four actors and follows the tunnel and stair turns with normal input',()=>{
  const walk=passageWalk(),events=[],rt={receiveInput:e=>events.push(e)};
  const party={cg:19,open:false,positions:[[10,700],[20,650],[30,200],[40,620]]};
  const at=(n,x=786,y=-7,menus=[1004])=>walk.present(rt,n,{x,y,z:-111,yaw:5.134,menus},party);
  at(80);
  assert.deepEqual(events,[]);
  party.positions[2]=[25,510];
  at(81);
  assert.equal(events[0].type,'mousemove');
  assert.ok(Math.abs(events[0].dx)<200);
  at(87);
  assert.deepEqual(events.at(-1),{type:'keydown',code:'KeyW'});
  for (const [i,[x,y]] of [[702,59],[683,310],[681,686],[674,1193],[678,1369],
                           [1375,1410],[1406,1627],[1125,1657],[125,1661],[28,2012]].entries())
    at(100+i*30,x,y);
  assert.equal(walk.route.reached.length,10);
  assert.deepEqual(events.at(-1),{type:'keyup',code:'KeyW'});
  at(400);
  assert.equal(events.filter(e=>e.type==='keyup').length,1);
});

test('the optional pit walk waits for stage 28 and Baurus, then tracks a separate W hold',()=>{
  assert.throws(()=>passageCheckpoint(false,true),/Continue/);
  const cp=passageCheckpoint(true,true),end=cp.begin(0);
  assert.equal(end,1550);
  cp.present({},0,state);
  assert.throws(()=>cp.summary(1100),/checkpoint/);
  cp.summary(end);
  const walk=passageWalk({follow:true}),events=[],rt={receiveInput:e=>events.push(e)};
  const party={cg:19,open:false,positions:[[10,700],[20,650],[30,750],[40,620]]};
  const at=(n,x,y,menus=[1004])=>walk.present(rt,n,{x,y,z:-640,yaw:0.1,menus},party);
  at(80,786,-7);
  at(86,786,-7);
  walk.observe();
  for (const [i,[x,y]] of [[674,82],[681,370],[679,750],[669,1250],[681,1411],
                           [1416,1412],[1412,1660],[1070,1664],[90,1664],[33,2045]].entries())
    at(100+i*30,x,y);
  const first=events.length;
  party.cg=27;
  at(975,33,2045);
  party.cg=28;
  party.positions[2]=null;
  at(1000,33,2045);
  party.positions=[null,null,[-16,3260,-832],null];
  at(1025,33,2045,[1004,1009]);
  assert.equal(events.length,first);
  at(1050,33,2045);
  at(1056,33,2045);
  walk.observe();
  walk.observe();
  for (const [i,[x,y]] of [[10,2310],[-22,2610],[-20,2860],[26,3118]].entries())
    at(1100+i*25,x,y);
  assert.deepEqual(events.slice(first).filter(e=>e.code),
    [{type:'keydown',code:'KeyW'},{type:'keyup',code:'KeyW'}]);
  const {route}=walk;
  assert.equal(route.polls,1);
  assert.equal(route.up,370);
  assert.equal(route.follow.polls,2);
  assert.equal(route.follow.up,1175);
  assert.equal(route.follow.reached.length,4);
  at(1200,26,3118);
  assert.equal(events.filter(e=>e.type==='keyup').length,2);
});

test('only the extended pit route gets the extra combat and interaction window',()=>{
  assert.throws(()=>passageCheckpoint(true,false,true),/requires pit walk/);
  const cp=passageCheckpoint(true,true,true);
  assert.equal(cp.begin(0),1800);
  cp.present({},0,state);
  assert.throws(()=>cp.summary(1550),/checkpoint/);
  cp.summary(1800);
});
