import assert from 'node:assert/strict';
import {test} from 'node:test';
import {inventoryRoute} from '../../tools/inventory_input.mjs';

function run({hidden=false,close=true,keyboard=true}={}) {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,x)=>view.setUint32(p,x,true);
  const manager=0x10000,layer=0x11000,root=0x12000,menu=0x13000,registry=0x14000;
  put(0xae14f0,manager);
  put(0xabee6c,registry);
  view.setUint16(0xabee72,51,true);
  put(manager+0x1c,1);
  put(manager+0x68,layer);
  put(registry+4,root);
  put(root,0xa273ac);
  put(root+0x44,menu);
  put(menu,0xa28794);
  put(menu+4,root);
  put(menu+32,1002);
  for (let i=0;i<5;i++) {
    const tile=menu+256+i*64;
    put(menu+40+i*4,tile);
    put(tile+16,root);
  }
  function trait(tile,id,value) {
    put(tile+24,tile+128);
    put(tile+136,tile+160);
    view.setUint16(tile+184,id,true);
    view.setFloat32(tile+164,value,true);
  }
  trait(layer,0xfae,2);
  const route=inventoryRoute(),events=[];
  const rt={guest,view,receiveInput({type,code}) {
    events.push([type,code]);
    guest[0x20000+(code==='Tab'?15:60)]=type==='keydown'?128:0;
  }};
  const esp=0x21000;
  put(esp+8,256);
  put(esp+12,0x20000);
  for (let n=72;n<=162;n++) {
    const opened=n>75 && (!close || n<=135);
    guest[manager+8]=opened?2:1;
    put(manager+0xe0,opened?1:0);
    trait(root,0xfa1,opened && !hidden && n>95?2:1);
    route.present(rt,n);
    route.observe(rt,{esp,handled:keyboard,eax:0,symbol:'keyboard.GetDeviceState'});
  }
  return {events,route};
}

test('Tab, F2, Tab requires active inventory, DirectInput polls and return to HUD',()=>{
  const {route,events}=run();
  assert.deepEqual(events,['Tab','F2','Tab'].flatMap(k=>[['keydown',k],['keyup',k]]));
  assert.deepEqual(route.summary().states.map(s=>s.active),[false,false,true,false]);
  for (const bad of [{hidden:true},{close:false},{keyboard:false}])
    assert.throws(()=>run(bad).route.summary(),/incomplete inventory/);
});
