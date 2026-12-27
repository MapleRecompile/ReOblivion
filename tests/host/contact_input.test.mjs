import {test} from 'node:test';
import assert from 'node:assert/strict';
import {contactRoute,playerContacts} from '../../tools/contact_input.mjs';

function fixture() {
  const guest=new Uint8Array(0xb00000),view=new DataView(guest.buffer);
  const put=(p,x)=>view.setUint32(p,x,true);
  const f=(p,x)=>view.setFloat32(p,x,true);
  put(0xad51d4,0x10000);
  put(0x10058,0x11000);
  put(0x11118,0x12000);
  put(0x12000,0xa3d120);
  put(0x121f0,0xa3d0fc);
  put(0x12008,0x13000);
  put(0x13000,0xa41cc8);
  put(0x130b0,0x12000);
  put(0x13074,0x14000);
  put(0x13078,2);
  put(0x1307c,0x80000002);
  for (const base of [0x14000,0x14030]) {
    put(base+0x28,0x15000);
    f(base+28,0.5);
  }
  put(0x1501c,0x81);
  f(0x14018,1);
  f(0x14044,-1);
  return {rt:{guest,view},put,f};
}

test('read only the player controller contacts and reject mismatched or corrupt records',()=>{
  const {rt,put,f}=fixture();
  assert.deepEqual(playerContacts(rt),[
    {layer:1,normal:[0,0,1],distance:0.5},{layer:1,normal:[0,-1,0],distance:0.5}]);
  put(0x130b0,0x16000);
  assert.throws(()=>playerContacts(rt),/proxy/);
  put(0x130b0,0x12000);
  put(0x13078,3);
  assert.throws(()=>playerContacts(rt),/array/);
  put(0x13078,2);
  for (const bad of [0,NaN,Infinity]) {
    f(0x14044,bad);
    assert.throws(()=>playerContacts(rt),/record/);
  }
});

test('contact requires sustained input, an opposing surface, limited travel into it and release',()=>{
  const {rt,put}=fixture(),action=contactRoute();
  const esp=0x16000,dst=0x17000;
  put(esp+8,256);
  put(esp+12,dst);
  rt.receiveInput=e=>{rt.guest[dst+(e.code==='KeyW'?17:31)]=e.type==='keydown'?128:0;};
  for (let n=72;n<=action.end;n++) {
    put(0x13078,n>=150 && n<=210?2:1);
    action.present(rt,n,{x:n,y:n<150?0:n<=210?40:5,z:1,yaw:0});
    action.observe(rt,{esp,handled:true,eax:0,symbol:'keyboard.GetDeviceState'});
  }
  const summary=action.summary();
  assert.deepEqual([summary.firstContact,summary.approach,summary.spread,summary.retreat],[150,40,0,35]);
  const at=n=>action.states.find(s=>s.n===n);
  for (const [row,k,v] of [[at(185),'wall',null],[at(175),'y',20],[at(245),'y',40],[at(245),'wall',at(175).wall]]) {
    const previous=row[k];
    row[k]=v;
    assert.throws(()=>action.summary(),/contact sequence|collision response/);
    row[k]=previous;
  }
  action.keys.forward.shift();
  assert.throws(()=>action.summary(),/missing contact input/);
});
