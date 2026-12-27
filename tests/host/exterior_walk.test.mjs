import {test} from 'node:test';
import assert from 'node:assert/strict';
import {crossWater} from '../../tools/exterior_walk.mjs';
import {mockDisplay} from '../../tools/display_fixture.mjs';

const start={id:0x5e3d,x:47170,y:83060,z:250,pitch:0,yaw:0,menus:[1004],
  playerState:0,mq:100,stages:[88,90,100],amulet:{count:1}};

test('continue past the first walk with a separate key hold, steering and release',()=>{
  const {record,present}=crossWater();
  const events=[],rt={receiveInput:e=>events.push(e)};
  const rest=153;
  present(rt,rest+1,start,rest);
  assert.equal(events.length,0);
  present(rt,rest+8,start,rest);
  assert.deepEqual(events[0],{type:'keydown',code:'KeyW'});
  assert.ok(events[1].dx>0);
  present(rt,rest+320,{...start,z:-20},rest);
  assert.ok(events.at(-1).dy<0);
  const shore={...start,x:49320,y:85500,id:0x5e3e};
  present(rt,rest+520,shore,rest);
  const ruin={...shore,y:86180,id:0x5e1f};
  present(rt,rest+680,ruin,rest);
  assert.equal(record.end,rest+704);
  assert.deepEqual(events.at(-1),{type:'keyup',code:'KeyW'});
  present(rt,record.end,ruin,rest);
  assert.equal(record.rest.n,record.end);
  assert.deepEqual(record.cells.map(c=>c.id),[0x5e3d,0x5e3e,0x5e1f]);
  assert.equal(events.filter(e=>e.code==='KeyW').length,2);
});

test('do not steer through interruptions or a missing amulet',()=>{
  for (const bad of [{playerState:1},{mq:88},{amulet:{count:0}},{menus:[1004,1007]}]) {
    assert.throws(()=>crossWater().present({},161,{...start,...bad},153),/interrupted/);
  }
});

test('only the crossing can clear the two adjacent outdoor cells with sky colors',()=>{
  let cell=0x5e3e;
  const options={world:true,fromSewer:true,currentCell:()=>cell,leavingSewer:()=>true};
  const ordinary=mockDisplay(options).target;
  const crossing=mockDisplay({...options,cross:true}).target;
  for (cell of [0x5e3e,0x5e1f]) {
    assert.throws(()=>ordinary.clear(1,0x607599,1,0),/unexpected frame/);
    assert.equal(crossing.clear(1,0x607599,1,0),0);
  }
  cell=0x5e20;
  assert.throws(()=>crossing.clear(1,0x607599,1,0),/unexpected frame/);
});
