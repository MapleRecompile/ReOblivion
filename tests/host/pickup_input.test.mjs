import {test} from 'node:test';
import assert from 'node:assert/strict';
import {pickupRoute} from '../../tools/pickup_input.mjs';

function fixture(itemForm=0x1f1dc) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,v)=>view.setUint32(p,v,true),f=(p,v)=>view.setFloat32(p,v,true);
  const player=0x10000,base=0x11000,cell=0x12000,cup=0x13000,item=0x14000;
  const manager=0x15000,layer=0x16000,cam=0x17000,graph=0x18000;
  put(0xad51d4,player);
  put(player+0x40,cell);
  put(player+0x1c,base);
  guest[base+4]=0x23;
  put(cell+12,0x1fbb9);
  put(cell+0x48,cup);
  put(cup+12,0x1fc19);
  put(cup+0x40,cell);
  put(cup+0x1c,item);
  put(cup+0x3c,0x19000);
  put(item+12,itemForm);
  f(cup+44,100);
  f(cup+52,-100);
  put(0xad52dc,graph);
  put(graph+0x280,cam);
  put(cam,0xa3b528);
  put(0xae14f0,manager);
  put(manager+0x1c,1);
  put(manager+0x68,layer);
  put(layer+24,layer+128);
  put(layer+136,layer+160);
  put(layer+184,0xfae);
  f(layer+164,2);
  const events=[],esp=0x20000,dst=esp+64;
  put(esp+8,256);
  put(esp+12,dst);
  const rt={guest,view,receiveInput(e) {
    events.push(e);
    if (e.code==='Space') guest[dst+57]=e.type==='keydown'?128:0;
  }};
  function run({aim=cup,count=1,hide=true,keyboard=true,form}={}) {
    const action=pickupRoute({form});
    for (let n=72;n<=action.end;n++) {
      if (n===80) put(manager+0xc8,aim);
      if (n===109) {
        put(manager+0xc8,0);
        if (hide) put(cup+0x3c,0);
        put(base+0x4c,0x1a000);
        put(0x1a000,count);
        put(0x1a004,item);
      }
      action.present(rt,n,{yaw:0,pitch:0});
      action.observe(rt,{handled:keyboard,eax:0,esp,symbol:'keyboard.GetDeviceState'});
    }
    return action.summary();
  }
  return {events,run};
}

test('aim with physical mouse deltas and activate only the matched cup',()=>{
  const {run,events}=fixture();
  const result=run();
  assert.deepEqual(result.states.map(s=>s.count),[0,0,1]);
  assert.deepEqual(events[0],{type:'mousemove',dx:785,dy:393});
  assert.deepEqual(events.slice(-2),[{type:'keydown',code:'Space'},{type:'keyup',code:'Space'}]);
  const missed=fixture();
  assert.throws(()=>missed.run({aim:0}),/not targeted/);
  assert.ok(!missed.events.some(e=>e.code==='Space'));
});

test('model removal alone, wrong count and unobserved Space cannot pass',()=>{
  for (const bad of [{count:0},{count:2},{hide:false},{keyboard:false}])
    assert.throws(()=>fixture().run(bad),/did not transfer/);
});

test('a different master slot requires an explicit expected form before activation',()=>{
  const missed=fixture(0x02000800);
  assert.throws(()=>missed.run(),/missing prison cup/);
  assert.throws(()=>missed.run({form:0x01000800}),/missing prison cup/);
  assert.equal(missed.events.length,0);
  const matched=fixture(0x02000800).run({form:0x02000800});
  assert.equal(matched.form,0x02000800);
  assert.equal(matched.reference,0x1fc19);
  assert.equal(matched.states.at(-1).count,1);
});
