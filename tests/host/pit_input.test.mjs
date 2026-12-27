import assert from 'node:assert/strict';
import {test} from 'node:test';
import {pitCombat} from '../../tools/pit_input.mjs';

function setup() {
  const values=new Map([[0xabee6c,1000],[1040,2000],[2000+0x44,3000],[3000,0xa28384],
    [3004,2000],[3032,1011],[3040,0x651db0],[3052,7000],[0xae29d8,7000],[0xae29dc,1]]);
  const events=[],combat=pitCombat();
  const rt={view:{getUint32:addr=>values.get(addr)??0},receiveInput:e=>events.push(e)};
  const state={cg:29,mq:28,menus:[1004,1011],x:0,y:0,z:-834,yaw:0,cursor:[200,210]};
  const party={rats:[[5,130,-837],[4,400,-837]]};
  function run(start,end) {
    for (let n=start;n<=end;n++) combat.present(rt,n,state,party);
  }
  return {state,values,events,party,record:combat.record,run};
}

test('pit route only handles a recognized quest update with a rendered cursor',()=>{
  for (const fail of [ctx=>ctx.state.mq=24,ctx=>ctx.state.cursor=null,
                      ctx=>ctx.values.set(3040,1),ctx=>ctx.values.set(3000,0)]) {
    const ctx=setup();
    fail(ctx);
    ctx.run(1000,1090);
    assert.deepEqual(ctx.events,[]);
  }
});

test('a confirmed update precedes ready and a close, aimed attack, with paired releases',()=>{
  const {state,values,record,run,events,party}=setup();
  run(1000,1024);
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousemove','mousedown','mouseup']);
  assert.deepEqual(events[0],{type:'mousemove',dx:120,dy:102});
  state.menus=[1004];
  party.rats[0]=[5,600,-837];
  run(1025,1090);
  assert.equal(record.payloadMatches,true);
  assert.equal(record.attacks.length,0);
  assert.deepEqual(events.filter(e=>e.code),[{type:'keydown',code:'KeyF'},{type:'keyup',code:'KeyF'}]);
  party.rats[0]=[100,10,-837];
  run(1091,1095);
  assert.equal(record.attacks.length,0);
  party.rats[0]=[4,100,-837];
  run(1096,1101);
  state.menus.push(1011);
  values.set(3052,8000);
  run(1102,1130);
  assert.deepEqual(record.attacks,[1100]);
  assert.deepEqual(events.slice(-2),[{type:'mousedown',button:0},{type:'mouseup',button:0}]);
});

test('an unrelated quest response cannot draw a weapon',()=>{
  const {state,values,record,run,events}=setup();
  run(1000,1024);
  values.set(0xae29d8,8000);
  state.menus=[1004];
  run(1025,1150);
  assert.equal(record.payloadMatches,false);
  assert.equal(events.length,4);
});

test('an active MQ01 update permits a null reply only after the rat combat stage',()=>{
  const {state,values,run,record}=setup();
  values.set(3040,0);
  values.set(3052,0);
  values.set(0xad51d4,4000);
  values.set(4000+0x5f4,6000);
  values.set(6012,0x1e723);
  run(900,920);
  assert.equal(record.opened,undefined);
  state.mq=24;
  run(921,930);
  state.mq=28;
  run(931,960);
  assert.equal(record.update,true);
  assert.equal(record.clicked,951);
  values.set(0xae29d8,0);
  state.menus=[1004];
  run(961,980);
  assert.equal(record.payloadMatches,true);
  assert.equal(record.ready,969);
});
