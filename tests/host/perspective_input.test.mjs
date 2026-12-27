import {test} from 'node:test';
import assert from 'node:assert/strict';
import {perspectiveRoute} from '../../tools/perspective_input.mjs';

function run({keyboard=true,mouse=true,fixed=false,free=false,hide=false,restore=true,wrong=false}={}) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const player=0x10000,arms=0x12000,body=0x13000,graph=0x14000,camera=0x15000;
  put(0xad51d4,player);
  put(player+0x5d0,arms);
  put(player+0x3c,body);
  put(0xad52dc,graph);
  put(graph+0x280,camera);
  put(camera,wrong?0:0xa3b528);
  const esp=0x16000,dst=esp+128,events=[],route=perspectiveRoute();
  put(esp+12,dst);
  const rt={guest,view,receiveInput(e) {
    events.push(e);
    if (e.type==='wheel') view.setInt32(dst+8,e.wheel,true);
    else guest[dst+0x13]=e.type==='keydown'?128:0;
  }};
  const call={handled:true,eax:0,esp,symbol:'device.GetDeviceState'};
  for (let n=72;n<=route.end;n++) {
    const third=+(n>=77 && n<117 || n>=151 && n<191);
    guest[player+0x588]=third;
    guest[arms+0x100]=third;
    guest[body+0x100]=hide?1:1-third;
    guest[0xae475d]=+free;
    // Player moves in world X. Only camera movement relative to the player counts.
    const x=1000-n;
    view.setFloat32(camera+0x170,x-(third && !fixed?75:0),true);
    view.setFloat32(camera+0x174,200,true);
    view.setFloat32(camera+0x178,!restore && n===route.end?50:100,true);
    route.present(rt,n,{x,y:200,z:0,yaw:Math.PI/2});
    put(esp+8,256);
    route.observe(rt,{...call,eax:1});
    route.observe(rt,{...call,handled:keyboard});
    put(esp+8,20);
    route.observe(rt,{...call,handled:mouse});
    put(dst+8,0);
  }
  return {events,summary:route.summary()};
}

test('R and mouse zoom both require camera displacement, model swap and restoration',()=>{
  const {events,summary}=run();
  assert.deepEqual(events,[...Array(2).fill([{type:'keydown',code:'KeyR'},{type:'keyup',code:'KeyR'}]).flat(),
    {type:'wheel',wheel:-120},{type:'wheel',wheel:1200}]);
  assert.deepEqual(summary.states.map(s=>s.third),[0,1,0,1,0]);
  for (const option of [{keyboard:false},{mouse:false},{fixed:true},{free:true},{hide:true},{restore:false}])
    assert.throws(()=>run(option),/incomplete perspective/);
  assert.throws(()=>run({wrong:true}),/world camera/);
});
