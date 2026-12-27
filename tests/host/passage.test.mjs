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
