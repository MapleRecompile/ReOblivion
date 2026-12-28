import test from 'node:test';
import assert from 'node:assert/strict';
import {cavernWalk} from '../../tools/cavern_input.mjs';

const path=Array.from({length:59},(_,i)=>[i===58?319:145+i,0,100*i,-400]);
function scene(save=false,continuous=false) {
  const player=0x10000,cell=0x11000,door=0x12000,manager=0x13000,tile=0x14000;
  const fields=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x22ff6],
    [0xae14f0,manager],[manager+0x1c,1],[manager+0x68,tile],
    [tile+0x18,tile+64],[tile+72,tile+128],[tile+152,0xfae],[tile+132,2]]);
  const refs=[0x381b8,0x159838,0x38174,0x159832];
  if (continuous) refs.push(0x38172,0x38173,0x38171,0x38175,0x38176,0x38818);
  refs.forEach((id,i)=>{
    const p=door+i*0x200,link=cell+0x48+8*i;
    fields.set(link,p).set(link+4,i===refs.length-1?0:link+8).set(p+12,id).set(p+28,p+256)
      .set(p+268,i?0x2509b:0x2485c).set(p+48,5900).set(p+52,-400).set(p+0xb0,2);
  });
  const read=p=>fields.get(p)??0;
  const route=cavernWalk(path,save,continuous),events=[];
  const guest=new Uint8Array(0x20000);
  guest.set([76,1],0x19000);
  const rt={guest,view:{getUint32:read,getFloat32:read,getUint16:read},receiveInput:e=>events.push(e)};
  const state={main:0x16000,menus:[1004],cg:30,mq:52,x:0,y:0,z:-400,yaw:0,pitch:0.12};
  const step=n=>route.present(rt,n,state);
  return {step,state,record:route.record,fields,events,player,cell,door,manager};
}

test('cavern door requires all grid nodes, a close target and the correct base',()=>{
  assert.throws(()=>cavernWalk(path.slice(1)),/wrong cavern/);
  const {step,state,record,fields,events,door,cell,player,manager}=scene();
  fields.set(manager+0xc8,door);
  step(111);
  for(let i=1;i<58;i++) {
    state.y=i*100;
    step(111+i*3);
  }
  assert.equal(record.reached.length,57);
  assert.equal(record.down,undefined);
  fields.set(manager+0xc8,0);
  state.y=5800;
  step(285);
  assert.equal(record.down,undefined);
  fields.set(manager+0xc8,door).set(door+268,1);
  assert.throws(()=>step(288),/missing cavern door/);
  fields.set(door+268,0x2485c);
  step(291);
  fields.set(player+0x40,0);
  state.menus=[1007];
  step(293);
  assert.deepEqual(events.filter(e=>e.code==='Space').map(e=>e.type),['keydown','keyup']);
  fields.set(player+0x40,cell).set(cell+12,0x380bd).set(door+12,0x3816d);
  state.menus=[1004];
  step(310);
  assert.equal(record.trail.at(-1).back,0x2485c);
  assert.deepEqual(record.keys.at(-1),[291,false]);
});

test('avoid chasing other floors and release inputs during load',()=>{
  const {step,state,record,fields,events,door}=scene();
  const first=door+512;
  fields.set(first+0xb0,0).set(first+48,90).set(first+52,-280);
  step(111);
  assert.equal(record.attacks.length,0);
  fields.set(first+52,-400);
  step(114);
  state.menus=[1007];
  step(118);
  assert.deepEqual(events.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup']);
  assert.deepEqual(record.keys,[[111,true],[114,false]]);
});

test('hotkey tutorial follows the active stage and releases even if the cell unloads',()=>{
  const {step,state,record,fields,events,player}=scene();
  const root=0x17000,menu=0x18000,stage=0x19000;
  fields.set(0xabee6c,0x15000).set(0x15000+40,root).set(root+0x44,menu)
    .set(menu,0xa28384).set(menu+4,root).set(menu+32,1011)
    .set(player+0x5f4,state.main).set(state.main+12,0x1e723).set(state.main+0x40,stage);
  state.mq=76;
  state.cursor=[320,240];
  state.menus.push(1011);
  step(2904);
  step(2919);
  state.cursor=[320,298];
  step(2924);
  assert.deepEqual(record.hotkeys.clicks,[[2924,320,298]]);
  state.menus.pop();
  fields.set(0xae29dc,1);
  step(2926);
  fields.set(player+0x40,0);
  step(2928);
  assert.equal(record.hotkeys.closed,2926);
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousedown','mouseup']);
});

test('fifth F5 requires a safe destination, releases after two polls and samples the settled HUD',()=>{
  const {step,record,state,fields,cell,door,events}=scene(true);
  record.down=3900;
  assert.throws(()=>step(4505),/wrong dungeon cell/);
  fields.set(cell+12,0x380bd).set(door+12,0x3816d);
  state.menus.push(1011);
  assert.throws(()=>step(4505),/unsafe cavern/);
  assert.equal(events.length,0);
  state.menus.pop();
  state.mq=76;
  step(4505);
  step(4507);
  step(4550);
  step(4650);
  assert.deepEqual(events,[{type:'keydown',code:'F5'},{type:'keyup',code:'F5'}]);
  assert.deepEqual(record.save.samples.map(r=>r.n),[4505,4550,4650]);
});

test('an approaching hall survivor remains a target after the corridor handoff',()=>{
  const {step,fields,record,door}=scene(false,true);
  const rat=door+9*512;
  fields.set(rat+0xb0,0).set(rat+48,95);
  step(111);
  assert.deepEqual(record.changes[0].dead,[2,2,2,2,2,2,2,2,0]);
  assert.equal(record.attacks[0].id,0x38818);
  fields.set(rat+0xb0,2);
  step(132);
  assert.equal(record.attacks.length,1);
});
