import test from 'node:test';
import assert from 'node:assert/strict';
import {guardChest} from '../../tools/chest_guard.mjs';

function fixture() {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,x)=>view.setUint32(p,x,true),coord=(p,x)=>view.setFloat32(p,x,true);
  const player=0x2000,main=0x3000,a=0x4000,b=0x5000;
  put(0xad51d4,player);
  put(player+0x5f4,main);
  put(main+12,0x1e723);
  put(main+0x40,0x7100);
  put(main+0x44,0x7200);
  put(0x7200,0x7300);
  guest.set([82,1],0x7100);
  guest.set([72,0],0x7300);
  put(a+12,0x3b518);
  put(b+12,0x3b51a);
  put(b+0xb0,2);
  coord(a+48,100);
  const state={x:0,y:0,z:0,yaw:0,pitch:0.18,cg:30,mq:82,menus:[1004],main,cursor:[320,298]};
  const input=[],record={},rt={guest,view,receiveInput:e=>input.push(e)};
  const movement=[];
  return {step:(n,approach=false)=>guardChest(rt,n,state,record,[a,b],down=>movement.push(down),approach),movement,record,state,input,put,coord,guest,a};
}

test('only a nearby living survivor is attacked and the mouse is always released',()=>{
  const {step,input,record,put,a,coord}=fixture();
  coord(a+48,250);
  step(1620);
  coord(a+48,100);
  for (let n=1621;n<1642;n++) step(n);
  put(a+0xb0,1);
  for (let n=1642;n<1668;n++) step(n);
  assert.deepEqual(record.guard.attacks.map(r=>[r.n,r.id,r.range]),[[1623,0x3b518,100],[1641,0x3b518,100]]);
  assert.deepEqual(input.map(e=>e.type),['mousedown','mouseup','mousedown','mouseup']);
  assert.deepEqual(record.guard.changes.at(-1).dead,[1,2]);
});

test('guard dismisses only a newly earned resource tutorial with a verified callback',()=>{
  for (const variant of ['late','approach','unrelated','callback']) {
    const {step,input,record,put,a,guest,state}=fixture();
    put(a+0xb0,2);
    put(0xabee6c,0x8000);
    put(0x8000+40,0x8100);
    put(0x8100+0x44,0x8200);
    put(0x8200,0xa28384);
    put(0x8204,0x8100);
    put(0x8220,1011);
    if (variant==='callback') put(0x8228,1234);
    const approach=variant==='approach';
    step(1900,approach);
    if (variant!=='unrelated') guest[0x7301]=1;
    state.menus=[1004,1011];
    for (let n=1901;n<1928;n++) step(n,approach);
    if (!approach && variant!=='late') {
      assert.deepEqual(input,[]);
      continue;
    }
    state.menus=[1004];
    put(0xae29dc,1);
    step(1928,approach);
    assert.deepEqual(input.filter(e=>e.button===0).map(e=>e.type),['mousedown','mouseup']);
    if (approach) {
      assert.equal(record.guard,undefined);
      assert.deepEqual(record.approach.attacks,[]);
    }
    const [notice]=record[approach?'approach':'guard'].notices;
    assert.equal(notice.stage,72);
    assert.equal(notice.closed,1928);
    assert.ok(notice.payloadMatches);
  }
});

test('guard can close on the ranged survivor and return before sampling without attacking the corpse',()=>{
  const {coord,step,a,put,input,movement,state,record}=fixture();
  coord(a+48,369);
  step(1440);
  assert.equal(movement.at(-1),true);
  assert.equal(input.length,0);
  state.y=270;
  step(1500);
  assert.equal(movement.at(-1),false);
  assert.equal(input.at(-1).type,'mousedown');
  put(a+0xb0,1);
  step(1504);
  assert.equal(input.at(-1).type,'mouseup');
  put(a+0xb0,2);
  state.yaw=Math.PI;
  step(1506);
  assert.equal(movement.at(-1),true);
  state.y=6;
  step(1590);
  assert.equal(movement.at(-1),false);
  assert.equal(record.guard.attacks.length,1);
});

test('guard refuses an off-shelf pursuit and releases forward input at the sample boundary',()=>{
  const {coord,step,a,movement}=fixture();
  coord(a+48,500);
  step(1500);
  assert.equal(movement.at(-1),false);
  coord(a+48,300);
  coord(a+52,-120);
  step(1503);
  assert.equal(movement.at(-1),false);
  coord(a+52,0);
  step(1506);
  assert.equal(movement.at(-1),true);
  step(2090);
  assert.equal(movement.at(-1),false);
});
