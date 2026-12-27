import test from 'node:test';
import assert from 'node:assert/strict';
import {sewerReturns} from '../../tools/exterior_return.mjs';

function fixture() {
  const view=new DataView(new ArrayBuffer(0xb00000)),events=[];
  const put=(p,x)=>view.setUint32(p,x,true);
  const rt={view,receiveInput:e=>events.push(e),stats:()=>({heap:{used:1},virtual:{reserved:2},
    readFiles:{handles:3},com:[],buffers:{live:4,bytes:5},textures:{live:6,cpuBytes:7,targetBytes:8},shaders:{live:9}})};
  put(0xae14f0,0x10000);
  put(0x1001c,1);
  put(0x10068,0x20000);
  put(0x20018,0x21000);
  put(0x21008,0x22000);
  view.setUint16(0x22018,0xfae,true);
  view.setFloat32(0x22004,2,true);
  function aim(id,base) {
    put(0x100c8,0x30000);
    put(0x3000c,id);
    put(0x3001c,0x40000);
    put(0x4000c,base);
  }
  const out={id:0x5e3d,x:47073,y:82958,z:294,pitch:0,yaw:0.78,cg:88,mq:100,amulet:{count:1},
    menus:[1004],stages:[88,90,100],playerState:0};
  const inside={...out,id:0x272f2,x:3840,y:2044,z:6895};
  const {record,present}=sewerReturns(1);
  const tick=(n,state)=>present(rt,n,state,153);
  return {tick,aim,events,record,out,inside};
}

test('sewer returns steer first, activate only the intended door and wait for the load and HUD',()=>{
  const {tick,aim,events,record,out,inside}=fixture();
  tick(154,out);
  tick(193,out);
  aim(0x66686,0x35a51);
  tick(201,out);
  assert.deepEqual(events.map(e=>e.type),['mousemove']);
  aim(0xa395,0x35a51);
  tick(204,out);
  tick(206,inside);
  assert.equal(record.doors[0].hud,undefined);
  tick(207,{...inside,menus:[1007]});
  tick(247,inside);
  tick(287,inside);
  aim(0x4bed7,0x4bed6);
  tick(295,inside);
  tick(297,out);
  tick(298,{...out,menus:[1007]});
  tick(420,out);
  tick(460,out);
  assert.equal(record.end,480);
  assert.deepEqual(record.doors.map(d=>[d.down,d.up,d.arrival.n,d.loading,d.hud]),
    [[204,206,206,207,247],[295,297,297,298,420]]);
  assert.deepEqual(record.samples.map(s=>s.id),[0x5e3d,0x272f2,0x5e3d]);
  assert.deepEqual(events.slice(1).map(e=>[e.code,e.type]),Array(2).fill([['Space','keydown'],['Space','keyup']]).flat());
});

test('refuse invalid counts, wrong base objects, death, and missing transition',()=>{
  for (const count of [0,1.5,11,NaN]) assert.throws(()=>sewerReturns(count),RangeError);
  const {tick,aim,out}=fixture();
  assert.throws(()=>tick(154,{...out,playerState:1}),/interrupted/);
  aim(0xa395,1);
  assert.throws(()=>tick(201,out),/base/);
  aim(0xa395,0x35a51);
  tick(204,out);
  assert.throws(()=>tick(805,out),/stalled/);
});

test('the outside gate remains selectable from the slope only with a live target',()=>{
  const {tick,aim,out,record}=fixture();
  const slope={...out,x:47141,y:83028};
  tick(201,slope);
  assert.equal(record.doors.length,0);
  aim(0xa395,0x35a51);
  tick(204,slope);
  assert.ok(record.doors[0].range>155 && record.doors[0].range<156);
});

test('a cached cell without a load screen still needs a confirmed arrival and live HUD',()=>{
  const {tick,aim,record,out,inside}=fixture();
  tick(154,out);
  aim(0xa395,0x35a51);
  tick(201,out);
  for (let n=203;n<=205;n++) tick(n,inside);
  assert.equal(record.doors[0].hud,undefined);
  tick(206,inside);
  assert.equal(record.doors[0].hud,206);
  assert.equal(record.doors[0].loading,undefined);
});
