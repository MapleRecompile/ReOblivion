import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sanctumWalk} from '../../tools/sanctum_input.mjs';

function fixture(hold=0,save=false) {
  const player=0x10000,cell=0x11000,door=0x12000,manager=0x14000,layer=0x15000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22288],
    [cell+0x48,door],[door+12,0x226a2],[door+28,door+256],[door+268,0x1cb91],
    [door+48,100],[0xae14f0,manager],[manager+0x1c,1],[manager+0x68,layer],
    [layer+0x18,layer+64],[layer+72,layer+128],[layer+152,0xfae],[layer+132,2]]);
  const read=p=>fields.get(p)??0;
  const events=[],rt={guest:new Uint8Array(0x20000),view:{getUint32:read,getUint16:read,getFloat32:read},receiveInput:e=>events.push(e)};
  const path=Array.from({length:53},(_,i)=>[i===52?275:i+71,0,i*200,0]);
  if (hold) path[1][0]=hold;
  const walk=sanctumWalk(path,true,save);
  const state={x:0,y:0,z:0,yaw:0,pitch:0.15,main:0x19000,cg:hold?50:52,mq:82,menus:[1004]};
  const step=n=>walk.present(rt,n,state);
  for (let i=0;i<=(hold?1:52);i++) {
    state.y=200*i;
    step(102+3*i);
  }
  if (!hold) state.y=0;
  return {step,state,fields,manager,door,cell,player,events,record:walk.record};
}

test('Sanctum requires quest unlock, range, HUD and the actual door under the crosshair',()=>{
  const {step,state,fields,manager,door,player,events,record}=fixture();
  fields.set(manager+0xc8,door);
  step(261);
  state.cg=54;
  fields.set(manager+0xc8,door+64);
  step(264);
  fields.set(manager+0xc8,door).set(manager+0x1c,0);
  step(267);
  fields.set(manager+0x1c,1);
  state.y=-60;
  step(270);
  assert.equal(record.door,undefined);
  state.y=0;
  step(273);
  assert.equal(record.door.down,273);
  fields.set(player+0x40,0);
  state.menus=[1007];
  step(275);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
  assert.equal(record.keys.at(-1)[1],false);
});

test('track return door only in a loaded Sanctum, never use stale source objects',()=>{
  const {step,state,fields,manager,door,cell,record}=fixture();
  state.cg=54;
  fields.set(manager+0xc8,door).set(door+268,0x2485c);
  assert.throws(()=>step(261),/missing Sanctum door/);
  fields.set(door+268,0x1cb91);
  step(264);
  fields.set(cell+12,0x22282).set(door+12,0x22812);
  state.menus=[1007];
  step(270);
  assert.equal(record.trail.at(-1).back,0);
  state.menus=[1004];
  step(280);
  assert.equal(record.trail.at(-1).back,0x1cb91);
});

test('wait before each exposed stretch until every nearby assassin is confirmed dead',()=>{
  for (const [node,ids] of [[135,[0x1774a,0x17734,0x1772e]],[175,[0x1770c,0x17752,0x17754]]]) {
    const {fields,cell,step,record}=fixture(node);
    const base=0x18000;
    assert.deepEqual(record.keys,[[102,true],[105,false]]);
    step(108);
    ids.forEach((id,i)=>{
      const ref=base+i*256;
      fields.set(cell+0x48+i*8,ref).set(cell+0x4c+i*8,i===2?0:cell+0x50+i*8);
      fields.set(ref+12,id).set(ref+0xb0,i===2?1:2);
    });
    step(111);
    assert.equal(record.keys.length,2);
    fields.set(base+512+0xb0,2);
    step(114);
    assert.deepEqual(record.keys.at(-1),[114,true]);
  }
});

test('regroup order releases a paused walk even if the rear pair remain alive',()=>{
  const {state,step,record}=fixture(175);
  step(108);
  assert.equal(record.keys.at(-1)[1],false);
  state.cg=52;
  step(111);
  assert.deepEqual(record.keys.at(-1),[111,true]);
});

test('F5 in the Sanctum requires the correct sign, reverse door and active HUD',()=>{
  for (const mode of ['wrong sign','wrong door','loading','live']) {
    const {fields,manager,door,player,cell,state,events,record,step}=fixture(0,true);
    fields.set(manager+0xc8,door);
    state.cg=54;
    step(261);
    fields.set(cell+12,0x22282).set(door+12,0x22812).set(player+0x644,0x1a000)
      .set(0x1a00c,mode==='wrong sign'?0x1fd90:0x1fd91);
    if (mode==='wrong door') fields.set(door+268,0x2485c);
    Object.assign(state,{x:2812,y:7464,z:-1186,cg:68,menus:mode==='loading'?[1004,1007]:[1004]});
    for (const n of [263,4200,4205,4207,4250,4350]) step(n);
    assert.deepEqual(events.filter(e=>e.code==='F5').map(e=>e.type),
      mode==='live'?['keydown','keyup']:[]);
    if (mode==='live') {
      assert.deepEqual(record.save.samples.map(r=>r.n),[4205,4250,4350]);
      assert.ok(record.save.samples.every(r=>r.sign===0x1fd91 && r.back===0x1cb91 && r.items.length===5));
    }
  }
});
