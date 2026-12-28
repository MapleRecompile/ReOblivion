import {test} from 'node:test';
import assert from 'node:assert/strict';
import {pitLoot} from '../../tools/pit_loot.mjs';

function fixture(extraFrames=0) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const coord=(p,v)=>view.setFloat32(p,v,true);
  const events=[],loot=pitLoot(extraFrames),combat={closed:10};
  const rt={guest,view,receiveInput:e=>events.push(e)};
  const state={main:0x1000,cg:29,mq:28,menus:[1004],cursor:[320,240],x:0,y:0,pitch:0,yaw:0};
  const actors=[0x2000,0x2400,0x2800],player=0x3000;
  put(0xad51d4,player);
  put(player+0x40,0x4000);
  put(player+0x5f4,state.main);
  put(state.main+12,0x1e723);
  put(state.main+0x40,0x1100);
  guest[0x1100]=15;
  for (const [i,p] of actors.entries()) {
    put(p,0x5000);
    put(p+12,[0x37e42,0x37e41,0x32a15][i]);
    put(p+28,i===2?0x5500:0x5400);
    put(0x4048+i*8,p);
    if (i<2) put(0x404c+i*8,0x4050+i*8);
  }
  put(0x5198,0x5d8470);
  put(0x540c,0x4e870);
  put(0x550c,0x2349f);
  put(0x28b0,2);
  put(0xad51b0,0x6000);
  put(0x608c,0x6100);
  put(0x6100,0x5400);
  put(0xabee6c,0x7000);
  put(0x7028,0x7100);
  put(0x7144,0x7200);
  put(0x7200,0xa28384);
  put(0x7204,0x7100);
  put(0x7220,1011);
  put(0xae29dc,1);
  put(0xad52dc,0x8000);
  put(0x8280,0x8400);
  put(0x8400,0xa3b528);
  put(0xae14f0,0x9000);
  put(0x901c,1);
  put(0x9068,0x9100);
  put(0x9118,0x9200);
  put(0x9208,0x9300);
  put(0x9318,0xfae);
  view.setFloat32(0x9304,2,true);
  const run=(start,end)=>{
    let live;
    for (let i=start;i<=end;i++) live=loot.present(rt,i,state,combat);
    return live;
  };
  run(12,15);
  put(0x20b0,2);
  put(0x24b0,1);
  put(0x6104,2);
  put(0x366c,2);
  guest[0x1101]=1;
  state.menus.push(1011);
  return {state,put,coord,events,run,record:loot.record,combat};
}

test('pit input waits for both deaths, quest completion and an identified notification',()=>{
  for (const [addr,value] of [[0x1101,0],[0x20b0,6],[0x6104,1],[0x7228,1],[0x7234,5],[0x35f4,0]]) {
    const {put,run,events}=fixture();
    put(addr,value);
    run(16,60);
    assert.deepEqual(events,[]);
  }
});

test('pit activation requires the dead captain in the HUD and releases Space',()=>{
  const {state,put,events,run,record,combat}=fixture();
  run(16,42);
  assert.equal(combat.completed,16);
  assert.deepEqual(events.slice(-2),[{type:'mousedown',button:0},{type:'mouseup',button:0}]);
  state.menus=[1004];
  put(0x90c8,0x2000);
  run(43,47);
  assert.equal(record.activate,undefined);
  put(0x90c8,0x2800);
  run(48,55);
  assert.deepEqual(events.filter(e=>e.code),[{type:'keydown',code:'Space'},{type:'keyup',code:'Space'}]);
  assert.equal(record.target,0x32a15);
});

test('ignore the dead rat and keep tracking a moving survivor across stage 30',()=>{
  const {state,put,run,events,combat}=fixture();
  state.menus=[1004];
  put(0x24b0,0);
  put(0x6104,1);
  put(0x1101,0);
  put(0x242c,0x42c80000);
  assert.deepEqual(run(16,20),[null,[100,0,0]]);
  state.cg=30;
  put(0x242c,0x42480000);
  assert.deepEqual(run(21,25),[null,[50,0,0]]);
  assert.equal(combat.completed,undefined);
  assert.deepEqual(events,[]);
});

test('a low health notification is not a loot prompt',()=>{
  const {state,run,events}=fixture();
  state.cg=30;
  state.mq=72;
  run(16,60);
  assert.deepEqual(events,[]);
});

function obstructed() {
  const f=fixture();
  const {state,run,put,coord}=f;
  run(16,42);
  state.menus=[1004];
  // Simulated frame snapshots. The player is already centred on the
  // captain but the HUD ray reports the closer of the two dead rats.
  coord(0x2800+44,35);
  coord(0x8400+0x170+8,100);
  state.yaw=Math.PI/2;
  state.pitch=Math.atan2(85,35);
  put(0x90c8,0x2400);
  return f;
}

test('a rat at range 35 triggers a short retreat and offset looks, then a sidestep and exact activation',()=>{
  const {state,run,put,coord,record,events}=obstructed();
  const keys=()=>events.filter(e=>e.code).map(e=>[e.type,e.code]);
  run(43,52);
  assert.deepEqual(keys(),[]);
  assert.deepEqual(record.aim.map(row=>row.slice(1)),[[35,0,0,0x37e41],[35,0,0,0x37e41]]);
  run(53,53);
  assert.deepEqual(keys(),[['keydown','KeyS']]);
  state.x=-41;
  coord(0x8400+0x170,state.x);
  run(54,123);
  assert.deepEqual(keys(),[['keydown','KeyS'],['keyup','KeyS']]);
  assert.ok(record.aim.some(([,range,dx])=>range===76 && dx>0));
  assert.ok(record.aim.some(([,range,dx])=>range===76 && dx<0));
  assert.equal(record.activate,undefined);
  run(124,128);
  assert.deepEqual(keys().at(-1),['keydown','KeyA']);
  // A different object with a copied form ID is not the cell reference.
  put(0x90c8,0x9400);
  put(0x940c,0x32a15);
  run(129,130);
  assert.equal(record.activate,undefined);
  put(0x90c8,0x2800);
  run(131,137);
  assert.equal(record.activate,131);
  assert.equal(record.target,0x32a15);
  assert.deepEqual(keys().slice(3),[['keyup','KeyA'],['keydown','Space'],['keyup','Space']]);
});

test('retreat ends even when blocked, and interruption releases movement without opening a rat',()=>{
  const {run,events,state,record}=obstructed();
  run(43,73);
  assert.deepEqual(events.filter(e=>e.code),[
    {type:'keydown',code:'KeyS'},{type:'keyup',code:'KeyS'}]);
  run(74,143);
  assert.deepEqual(events.at(-1),{type:'keydown',code:'KeyA'});
  state.menus.push(1008);
  run(144,150);
  assert.deepEqual(events.at(-1),{type:'keyup',code:'KeyA'});
  assert.equal(record.activate,undefined);
  assert.equal(events.some(e=>e.code==='Space'),false);
});

test('normal approach retains the range gate and activates the captain without an evasive move',()=>{
  const {run,put,coord,events,record}=obstructed();
  coord(0x2800+44,162);
  put(0x90c8,0x2800);
  run(43,47);
  assert.equal(record.activate,undefined);
  coord(0x2800+44,144);
  run(48,53);
  assert.equal(record.activate,48);
  assert.equal(record.recovery,undefined);
  assert.deepEqual(events.filter(e=>e.code).map(e=>[e.type,e.code]),[
    ['keydown','KeyW'],['keyup','KeyW'],['keydown','Space'],['keyup','Space']]);
});

test('missed live Space reacquires only the exact captain after a full idle HUD interval',()=>{
  const {state,put,run,record,events}=fixture(4150);
  run(16,42);
  state.menus=[1004];
  put(0x9008,1);
  put(0x90c8,0x2800);
  run(43,72);
  assert.equal(record.activate,43);
  put(0x90c8,0x2000);
  run(73,78);
  assert.deepEqual(record.missed,[43]);
  assert.equal(record.activate,undefined);
  put(0x90c8,0x2800);
  run(79,200);
  assert.deepEqual(record.missed,[43,79,109]);
  assert.equal(record.activate,139);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),
    Array(4).fill(['keydown','keyup']).flat());
});

test('a container observed in any frame prevents all later activation retries',()=>{
  const {state,put,run,record,events}=fixture(4150);
  run(16,42);
  state.menus=[1004];
  put(0x9008,1);
  put(0x90c8,0x2800);
  run(43,50);
  state.menus=[1004,1008];
  run(51,53);
  state.menus=[1004];
  run(54,200);
  assert.equal(record.activate,43);
  assert.equal(record.missed,undefined);
  assert.equal(events.filter(e=>e.code==='Space').length,2);
});

function pitWall(extra=4150,wall=0x3c26f) {
  const f=fixture(extra);
  const {state,coord,put,run}=f;
  run(16,42);
  Object.assign(state,{menus:[1004],x:-45,y:2976,z:-791,yaw:Math.atan2(-239,-33)});
  put(0x90c8,0x9400);
  put(0x940c,wall);
  for (const [i,v] of [-284,2943,-760].entries()) coord(0x2800+44+4*i,v);
  for (const [i,v] of [-45,2976,-730].entries()) coord(0x8400+0x170+4*i,v);
  return f;
}

test('when the wall blocks both slopes, walk around the end and wait for the exact captain',()=>{
  const {run,state,record,events,put}=pitWall();
  run(43,67);
  assert.equal(record.bend,undefined);
  run(68,68);
  assert.equal(record.bend.n,68);
  assert.equal(events.at(-1).type,'keyup');
  const path=[[3,2892,-738],[3,2795,-704],[-76,2692,-704],[-170,2697,-704],
    [-254,2804,-704],[-251,2907,-754]];
  let frame=69;
  for (const [x,y,z] of path) {
    Object.assign(state,{x,y,z});
    run(frame,frame+4);
    frame+=5;
  }
  assert.deepEqual(record.bend.steps.map(p=>p.node),[72,66,67,68,69,76]);
  assert.equal(record.activate,undefined);
  put(0x90c8,0x2800);
  run(frame,frame+3);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
});

test('an unrelated reference, changed distance, other elevation or isolated F5 cannot trigger the bend',()=>{
  const above=pitWall();
  above.state.z=-550;
  for (const f of [pitWall(0),pitWall(4150,0x37e42),above]) {
    f.run(43,67);
    f.run(68,110);
    assert.equal(f.record.bend,undefined);
  }
  const f=pitWall();
  f.run(43,67);
  f.state.x-=14;
  f.run(68,72);
  assert.equal(f.record.bend,undefined);
});
