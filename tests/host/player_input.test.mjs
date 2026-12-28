import {test} from 'node:test';
import assert from 'node:assert/strict';
import {playerRoute,playerSummary} from '../../tools/player_input.mjs';

function fixture(options) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,n)=>view.setUint32(p,n,true);
  const player=0x10000,events=[];
  put(0xad51d4,player);
  for (const [offset,value] of [[0,0xa302ac],[12,0x14],[24,0xa302a4],[92,0xa3025c],[104,0xa30228]])
    put(player+offset,value);
  put(0xabee6c,0x20000);
  view.setUint16(0xabee72,60,true);
  put(0x2000c,0x30000);
  const rt={guest,view,receiveInput:event=>events.push(event)};
  return {rt,put,events,route:playerRoute(options)};
}

test('observe player form and transform without modifying guest memory',()=>{
  const {rt,events,put,route}=fixture();
  rt.view.setFloat32(0x1002c,120.5,true);
  const clone=rt.guest.slice();
  for (let n=1;n<=120;n++) route.present(rt,n);
  assert.equal(route.samples.at(-1).x,120.5);
  assert.deepEqual(route.samples.at(-1).menus,[1004]);
  assert.deepEqual(events,[]);
  assert.deepEqual(rt.guest,clone);
  put(0x1000c,0x15);
  assert.throws(()=>route.present(rt,121),/PlayerCharacter/);
  put(0x1000c,0x14);
  put(0x1005c,0);
  assert.throws(()=>route.present(rt,121),/PlayerCharacter/);
});

test('relative mouse and DIK_W observations count successful DirectInput reads only',()=>{
  const {rt,put,route}=fixture();
  route.present(rt,90);
  const call={handled:true,eax:0,esp:0x40000,symbol:'@com!IDirectInputDevice8A#9.GetDeviceState'};
  put(call.esp+8,20);
  put(call.esp+12,0x50000);
  put(0x50000,64);
  put(0x50004,-16);
  route.observe(rt,{...call,eax:1});
  route.observe(rt,call);
  put(call.esp+8,256);
  rt.guest[0x50000+17]=128;
  route.observe(rt,call);
  assert.deepEqual(route.polls,{keys:1,mouse:1,down:1,motion:[[90,64,-16]]});
});

test('click only the verified quest notification, then turn and walk after it closes',()=>{
  const {rt,events,put,route}=fixture();
  put(0x20028,0x31000);
  put(0x31044,0x32000);
  put(0x32000,0xa28384);
  put(0x32004,0x31000);
  put(0x32020,1011);
  put(0x32034,0x70000);
  put(0x32028,0x651db0);
  const world=new Float32Array(16);
  world[14]=-48;
  route.draw({world,image:{layout:{width:32,height:32}}});
  for (let i=90;i<120;i++) route.present(rt,i);
  assert.deepEqual(events.slice(-2),[{type:'mousedown',button:0},{type:'mouseup',button:0}]);
  assert.deepEqual(events[0],{type:'mousemove',dx:0,dy:48});
  put(0x20028,0);
  put(0xae29dc,1);
  put(0xae29d8,0x70000);
  put(0x105f4,0x70000);
  for (let i=120;i<180;i++) route.present(rt,i);
  assert.equal(route.quest.selected,true);
  assert.equal(route.quest.payloadMatches,true);
  assert.deepEqual(events.slice(-4).map(e=>e.type),['mousemove','mousemove','keydown','keyup']);
  put(0x20028,0x31000);
  put(0x32028,0x651d90);
  assert.throws(()=>playerRoute().present(rt,90),/quest menu/);
});

test('movement needs a quest reply, two mouse samples, a return turn and a stable stop',()=>{
  const quest={closed:100,controlsAt:100,payloadMatches:true,selected:true,button:1};
  const polls={down:15,motion:[[120,64,16],[130,-64,-16]]};
  const samples=[20,29,39,62,72].map(n=>({frame:100+n,yaw:n===29?0.128:0,pitch:n===29?0.032:0,
    x:0,y:n>40?42:0,z:1,menus:[1004]}));
  const check=()=>playerSummary({samples,polls,quest});
  assert.equal(check().forward,42);
  for (const [row,key,bad] of [[quest,'selected',false],[quest,'button',2],[polls,'down',0],
      [polls,'motion',[[120,64,16]]],[samples[1],'yaw',0],[samples[2],'yaw',0.2],
      [samples[3],'y',0],[samples[4],'y',55],[samples[4],'menus',[1004,1011]]]) {
    const good=row[key];
    row[key]=bad;
    assert.throws(check);
    row[key]=good;
  }
});

test('only Continue can start movement from HUD without a quest notification',()=>{
  const {rt,put,events}=fixture();
  const fresh=playerRoute(),loaded=playerRoute({resume:true});
  for (let i=86;i<120;i++) loaded.present(rt,i);
  assert.equal(loaded.quest.controlsAt,undefined);
  put(0x20000,0x40000);
  loaded.present(rt,120);
  assert.equal(loaded.quest.controlsAt,undefined);
  put(0x20000,0);
  for (let i=121;i<=193;i++) {
    fresh.present(rt,i);
    loaded.present(rt,i);
  }
  assert.equal(fresh.quest.controlsAt,undefined);
  assert.equal(loaded.quest.controlsAt,121);
  assert.equal(loaded.quest.resumedHUD,true);
  assert.equal(loaded.quest.closed,undefined);
  assert.equal(loaded.quest.activeForm,null);
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousemove','keydown','keyup']);
  assert.throws(()=>playerSummary(loaded),/player input mismatch/);
});

test('F5 is sent after the stop sample and never repeated on Continue',()=>{
  for (const resume of [false,true]) {
    const {route,events,rt,put}=fixture({resume,quick:true});
    route.quest.controlsAt=120;
    if (resume) route.quest.resumedHUD=true;
    else Object.assign(route.quest,{closed:120,payloadMatches:true,selected:true,button:1});
    put(0x105f4,0x70000);
    put(0x7000c,124707);
    const call={handled:true,eax:0,esp:0x40000,symbol:'keyboard.GetDeviceState'};
    put(call.esp+8,256);
    put(call.esp+12,0x50000);
    for (let n=120;n<=route.stopFrame();n++) {
      rt.view.setFloat32(0x10028,n===149?0.12:0,true);
      rt.view.setFloat32(0x10020,n===149?0.03:0,true);
      rt.view.setFloat32(0x10030,n<170?0:n===194?40.5:40,true);
      route.present(rt,n);
      rt.guest[0x50000+17]=n>=160 && n<175?128:0;
      rt.guest[0x50000+63]=events.at(-1)?.code==='F5' && events.at(-1).type==='keydown'?128:0;
      route.observe(rt,call);
    }
    route.polls.motion=[[140,64,16],[150,-64,-16]];
    const result=playerSummary(route);
    assert.equal(route.stopFrame(),resume?192:225);
    assert.deepEqual(result.atSave,resume?undefined:[0,40.5,0]);
    assert.deepEqual(events.filter(e=>e.code==='F5').map(e=>e.type),resume?[]:['keydown','keyup']);
    route.polls.f5=1;
    assert.throws(()=>playerSummary(route),/F5/);
  }
});

test('only a route that tracks its own movement can add W after the initial walk',()=>{
  for (const tracksMovement of [false,true]) {
    const observed=[];
    const action={tracksMovement,end:245,present(){},observe(){observed.push(1);}};
    const {rt,put,route}=fixture({action});
    route.quest.controlsAt=120;
    const event={handled:true,eax:0,esp:0x40000,symbol:'keyboard.GetDeviceState'};
    put(event.esp+8,256);
    put(event.esp+12,0x50000);
    rt.guest[0x50000+17]=128;
    for (const frame of [160,195]) {
      route.present(rt,frame);
      route.observe(rt,event);
    }
    assert.equal(route.polls.down,tracksMovement?1:2);
    assert.equal(observed.length,2);
    assert.equal(route.stopFrame(),365);
  }
});

test('passive Continue observes the restored HUD before any synthetic turn or walk',()=>{
  const action={name:'gate',passive:true,present(){},summary:()=>({stage:19}),end:1100};
  const {events,route,rt}=fixture({resume:true,action});
  for (let i=86;i<=1220;i++) route.present(rt,i);
  assert.equal(route.stopFrame(),1220);
  assert.deepEqual(events,[]);
  assert.equal(playerSummary(route).gate.stage,19);
  route.polls.down++;
  assert.throws(()=>playerSummary(route),/unexpected movement/);
});

for (const extent of [undefined,{width:1280,height:720},{width:1920,height:1080}])
test('only verified outdoor Continue can acknowledge MQ02 before controls at '+(extent?.width??640),async()=>{
  const {escapeWalk}=await import('../../tools/escape_input.mjs');
  const {gateRoute}=await import('../../tools/gate_input.mjs');
  const detour=escapeWalk(null,false,false,undefined,true,undefined,extent);
  const action=gateRoute(null,{detour});
  const {rt,events,put,route}=fixture({resume:true,action});
  for (const [k,v] of [[0x20028,0x31000],[0x31044,0x32000],[0x32000,0xa28384],[0x32004,0x31000],
    [0x32020,1011],[0x105f4,0x70000],[0x7000c,0x1e724],[0x10040,0x50000],[0x5000c,0x5e3d]]) put(k,v);
  rt.guest[0x7005c]=20;
  for (const [offset,bad] of [[0x32034,1],[0x32028,0x651db0],[0x5000c,0x272f2],[0x7000c,0x1e723]]) {
    const old=rt.view.getUint32(offset,true);
    put(offset,bad);
    assert.throws(()=>route.present(rt,86),/unexpected exterior notification/);
    put(offset,old);
  }
  assert.deepEqual(events,[]);
  assert.throws(()=>playerRoute({resume:true}).present(rt,86),/introductory quest/);
  const world=new Float32Array(16);
  for (let frame=86;frame<=109;frame++) {
    if (extent) {
      put(0xae14f0,0x40000);
      rt.view.setFloat32(0x40000+44,extent.width/2,true);
      rt.view.setFloat32(0x40000+52,frame>=102?Math.round(326*extent.height/480):extent.height/2,true);
    } else if (frame===102) world[14]=-172;
    if (frame===107) {
      put(0x20028,0);
      put(0xae29dc,1);
    }
    route.draw({world,image:{layout:{width:32,height:32}}});
    route.present(rt,frame);
  }
  assert.deepEqual(events.map(e=>e.type),['mousemove','mousemove','mousedown','mouseup']);
  assert.equal(detour.record.notice.closed,107);
  assert.equal(events[0].dy,Math.round(86*(extent?.height??480)/480));
  assert.equal(events[1].dy,0);
  assert.equal(route.quest.controlsAt,undefined);
  assert.throws(()=>gateRoute(null,{detour,passage:true}),/incompatible/);
});
