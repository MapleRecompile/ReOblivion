import test from 'node:test';
import assert from 'node:assert/strict';
import {zombieWalk} from '../../tools/zombie_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

function fixture(hall=false,save=false) {
  const player=0x10000,cell=0x11000,main=0x12000,zombie=0x20000;
  const values=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22ff6]]);
  [[0x491fc,0x51445],[0x387da,0x387d8],[0x387db,0x387d8],[0x387d9,0x521e3],
    [0x38172,0x2509b],[0x38173,0x2509b],[0x38171,0x2509b],
    [0x38175,0x2509b],[0x38176,0x2509b],[0x38818,0x2509b]].forEach(([id,base],i)=>{
    const actor=zombie+i*0x1000,link=cell+0x48+i*8;
    values.set(link,actor).set(link+4,i===9?0:link+8).set(actor+12,id).set(actor+28,actor+0x400);
    values.set(actor+0x40c,base).set(actor+44,1100).set(actor+48,i<4?2100-i*30:3900).set(actor+52,-65);
  });
  const get=p=>values.get(p)??0,events=[],route=zombieWalk(hall,save);
  const guest=new Uint8Array(0x30000);
  const rt={guest,view:{getUint32:get,getFloat32:get},receiveInput:e=>events.push(e)};
  const state={x:1100,y:1960,z:-65,yaw:0,pitch:0,menus:[1004],cg:30,mq:52,main};
  const step=(n,dead=2)=>route.present(rt,n,state,{changes:[{dead}]});
  return {step,state,events,values,zombie,player,cell,guest,route,record:route.record};
}

test('the ramp starts only after the first fight and validates each live reference',()=>{
  const f=fixture();
  f.step(651,1);
  assert.deepEqual(f.events,[]);
  f.values.set(f.zombie+0x40c,0x123);
  assert.throws(()=>f.step(654),/ramp actor/);
  const route={restoreDungeon:true,magic:{zombie:zombieWalk()}};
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

test('extend the hall only by request and click only the active low-health warning',()=>{
  const {state,guest,route,values,player,events,step,record}=fixture(true);
  const check=passageCheckpoint(true,false,false,false,undefined,false,false,
    {restoreDungeon:true,magic:{zombie:route}});
  assert.equal(check.begin(0),4200);
  const root=0x15100,menu=0x15300,stage=0x15500;
  values.set(0xabee6c,0x15000).set(0x15000+40,root).set(root+0x44,menu)
    .set(menu,0xa28384).set(menu+4,root).set(menu+32,1011)
    .set(player+0x5f4,state.main).set(state.main+12,0x1e723).set(state.main+0x40,stage);
  guest.set([72,1],stage);
  state.cursor=[320,240];
  state.menus.push(1011);
  step(3500);
  step(3520);
  state.mq=72;
  values.set(menu+0x28,1);
  step(3560);
  values.set(menu+0x28,0).set(player+0x5f4,0);
  step(3600);
  assert.deepEqual(events,[]);
  values.set(player+0x5f4,state.main);
  step(3635);
  state.cursor=[320,340];
  step(3640);
  values.set(0xae29dc,1);
  state.menus.pop();
  step(3642);
  step(3644);
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousedown','mouseup']);
  assert.equal(record.button,1);
  assert.equal(record.closed,3642);
  assert.deepEqual(record.clicks,[[3640,320,340]]);
});

test('fourth F5 allows a surviving distant rat but never a nearby or dying one',()=>{
  for (const scenario of ['near','dying','far']) {
    const {route,record,state,zombie,values,step,events}=fixture(true,true);
    const checkpoint=passageCheckpoint(true,false,false,false,undefined,false,false,
      {restoreDungeon:true,magic:{zombie:route}});
    assert.equal(checkpoint.begin(0),4350);
    Object.assign(state,{x:-2403,y:4061,z:-388});
    record.hall.length=17;
    for (let i=4;i<10;i++) values.set(zombie+0x1000*i+0xb0,2);
    const rat=zombie+0x9000;
    values.set(rat+0xb0,scenario==='dying'?1:0).set(rat+44,scenario==='near'?-2410:-3006)
      .set(rat+48,4061).set(rat+52,-388);
    step(4200);
    step(4205);
    step(4207);
    step(4350);
    if (scenario!=='far') {
      assert.deepEqual(events,[]);
      continue;
    }
    assert.deepEqual(events,[{type:'keydown',code:'F5'},{type:'keyup',code:'F5'}]);
    assert.deepEqual(record.save.samples.map(s=>s.n),[4205,4350]);
    assert.deepEqual(record.save.samples[0].dead,[2,2,2,2,2,0]);
  }
});
