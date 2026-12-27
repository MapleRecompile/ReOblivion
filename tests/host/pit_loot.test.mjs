import {test} from 'node:test';
import assert from 'node:assert/strict';
import {pitLoot} from '../../tools/pit_loot.mjs';

function fixture() {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const events=[],loot=pitLoot(),combat={closed:10};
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
  return {state,put,events,run,record:loot.record,combat};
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
