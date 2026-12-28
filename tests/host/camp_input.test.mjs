import test from 'node:test';
import assert from 'node:assert/strict';
import {campWalk} from '../../tools/camp_input.mjs';

function fixture(returnPath) {
  const player=0x10000,cell=0x11000,main=0x12000,menu=0x13000,root=0x14000;
  const actor=0x15000,manager=0x16000,tile=0x17000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x380bd],[0xabee6c,root-100],
    [root-60,root],[root+0x44,menu],[menu,0xa28384],[menu+4,root],[menu+32,1011],
    [player+0x5f4,main],[main+12,0x1e723],[0xae29dc,1],
    [0xae14f0,manager],[manager+0x1c,1],[manager+0x68,tile],
    [tile+0x18,tile+64],[tile+72,tile+128],[tile+152,0xfae],[tile+132,2]]);
  const guest=new Uint8Array(0x20000);
  const stage=i=>{
    const node=main+0x40+8*i,p=0x18000+2*i;
    if (i) fields.set(node-4,node);
    fields.set(node,p);
    return id=>guest.set([id,1],p);
  };
  stage(0)(82);
  const ids=[0x3b543,0x3b52f,0x3b52e,0x3b541,0x3816c];
  const bases=[0x3b542,0x3b517,0x3b52d,0x3b531,0x4f701];
  ids.forEach((id,i)=>{
    const p=actor+i*512,node=cell+0x48+i*8;
    fields.set(node,p).set(node+4,i===4?0:node+8).set(p+12,id).set(p+28,p+256)
      .set(p+268,bases[i]).set(p+48,3900).set(p+0xb0,2);
  });
  const read=p=>fields.get(p)??0;
  const events=[],rt={guest,view:{getUint32:read,getFloat32:read,getUint16:read},receiveInput:e=>events.push(e)};
  const path=Array.from({length:39},(_,i)=>[i===38?199:79+i,0,i*100,0]);
  const walk=campWalk(path,true,false,false,true,returnPath);
  assert.equal(walk.duration,12000);
  assert.equal(walk.record.liveEnd,walk.duration);
  assert.equal(campWalk(path,true).duration,8700);
  assert.equal(campWalk(path,true,true).duration,8850);
  const state={x:0,y:0,z:0,yaw:0,pitch:0.1,cg:30,mq:82,main,menus:[1004],cursor:[320,298]};
  return {state,events,stage,fields,cell,actor,manager,record:walk.record,step:n=>walk.present(rt,n,state)};
}

test('camp handles each fresh resource tutorial once and ignores unrelated prompts',()=>{
  const {stage,state,step,record,events}=fixture();
  step(100);
  for (const [i,id] of [73,72,74,75].entries()) {
    const n=200+i*60;
    stage(i+1)(id);
    state.menus.push(1011);
    for (const dt of [0,15,17,20,24]) step(n+dt);
    state.menus.pop();
    step(n+30);
  }
  assert.deepEqual(record.notices.map(r=>[r.stage,r.closed]),[[73,230],[72,290],[74,350]]);
  assert.equal(events.filter(e=>e.type==='mousedown').length,3);
  assert.equal(events.filter(e=>e.type==='mouseup').length,3);
});

test('camp door needs the actual crosshair and releases even as the cell changes',()=>{
  const {state,events,fields,cell,actor,manager,step,record}=fixture();
  const door=actor+4*512;
  for (let i=1;i<=38;i++) {
    state.y=i*100;
    step(102+i*3);
  }
  assert.equal(record.down,undefined);
  fields.set(manager+0xc8,door);
  step(219);
  assert.equal(record.down,219);
  fields.set(cell+12,0x22288).set(door+12,0x26c36).set(door+268,0x2485c);
  state.menus=[1007];
  step(221);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
  state.menus=[1004];
  step(240);
  assert.equal(record.trail.at(-1).back,0x2485c);
});

test('after the witch flees around a corner the walker retraces the ledge',()=>{
  const {state,fields,actor,events,step}=fixture();
  const witch=actor+2*512;
  fields.set(witch+0xb0,0).set(witch+44,300).set(witch+48,4200);
  Object.assign(state,{y:3900,yaw:0});
  step(102);
  state.x=300;
  step(105);
  state.y=4100;
  step(108);
  fields.set(witch+0xb0,1);
  state.yaw=Math.PI;
  step(111);
  assert.equal(events.at(-1).code,'KeyW');
  assert.equal(events.at(-1).type,'keydown');
  state.y=3900;
  step(114);
  // The next segment goes west to the start of the pursuit. Heading
  // straight to the next path node would keep the player facing south.
  assert.equal(events.findLast(e=>e.type==='mousemove').dx,Math.round(Math.PI*250));
  state.x=0;
  step(117);
  assert.equal(events.at(-1).code,'KeyW');
  assert.equal(events.at(-1).type,'keydown');
});

test('a fall after waypoint 271 uses the pit ramp without advancing the main route',()=>{
  const ramp=Array.from({length:23},(_,i)=>[i===22?271:222+i,4653,4439+i*100,-724+i*12]);
  const {state,record,step}=fixture(ramp);
  Object.assign(state,{x:4658,y:4441,z:-719});
  step(102);
  assert.equal(record.recovery,undefined);
  record.reached.push({node:271});
  step(105);
  assert.equal(record.recovery.start.node,222);
  step(108);
  assert.equal(record.recovery.steps.length,1);
  for (const [i,[,x,y,z]] of ramp.entries()) {
    Object.assign(state,{x,y,z});
    step(111+3*i);
  }
  assert.deepEqual(record.recovery.steps.map(e=>e.node),ramp.map(e=>e[0]));
  assert.equal(record.reached.length,1);
  assert.throws(()=>fixture(ramp.slice(1)),/pit return/);
});
