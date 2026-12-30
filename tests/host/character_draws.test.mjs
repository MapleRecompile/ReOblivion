import test from 'node:test';
import assert from 'node:assert/strict';
import {characterDraws} from '../../web/host/character_draws.mjs';

const renderer=0x10000,list=0x11000,root=0x12000,menu=0x13000,sp=0x14000,item=0x15000;
const method=0x6cdf80,slot=0xa36bf0+0x164,marker=0x400160;
function fixture() {
  const guest=new Uint8Array(0xc00000),view=new DataView(guest.buffer);
  const write=(p,v)=>view.setUint32(p,v,true);
  const get=p=>view.getUint32(p,true);
  const cpu=new Uint32Array(guest.buffer,0,9);
  write(0xabee6c,list);write(0xabee72,36);write(list+140,root);write(root+68,menu);
  write(menu,0xa29ab4);write(menu+4,root);write(menu+32,1036);
  write(0xab3104,1024);write(0xab3108,768);
  write(0xad94e4,1);write(0xae8000,renderer);write(renderer,0xa36bf0);
  write(slot,method);write(slot-4,method);write(0xb4f1a8,item);write(0xb4f174,96);
  write(sp,0x7316b8);write(sp+16,0x8581b8);write(sp+40,0x85a21b);
  const calls=[],observed=[],inputs=[];
  const target={drawProgrammable(p){
    const f=p.constants.vs.F;
    calls.push(f[0]);
    observed.push([f[16],f[256],f[400],f[672],f[4095]]);
    return 0;
  }};
  const rt={guest,view,receiveInput:event=>inputs.push(event)};
  const scene=characterDraws({memory:guest,regs:()=>0},rt,target);
  const stage={result:{reflection:{floatRegionBytes:304,intRegionBytes:16,boolRegionBytes:16}}};
  const bank={F:new Uint8Array(4096),I:new Uint8Array(256),B:new Uint8Array(64)};
  const packet={color:{texture:{},width:1024,height:768,format:113},vertices:{buffer:{}},indices:{buffer:{}},
    images:[],vs:stage,ps:stage,constants:{vs:bank,ps:bank}};
  function draw(obj,value,multi=false) {
    cpu[1]=renderer;cpu[4]=sp;cpu[8]=marker;
    write(sp+4,obj);write(obj,get(obj+0x20c)?0xa3e100:0xa3e830);write(item,obj);
    assert.equal(scene.resume({reason:'unmapped',pc:marker}),true);
    if (cpu[8]===method) {
      assert.equal(cpu[4],sp);
      bank.F[0]=value;
      target.drawProgrammable(packet);
      if (multi) target.drawProgrammable(packet);
      return false;
    }
    assert.equal(cpu[8],get(sp));
    assert.equal(cpu[4],sp+8);
    return true;
  }
  function frame(value,multi=false) {
    scene.present();
    assert.equal(draw(0x16000,value),false);
    return draw(0x17000,value,multi);
  }
  return {scene,get,write,draw,frame,calls,target,packet,observed,inputs,rt};
}
test('only the live RaceSex owner installs the renderer hook, and closing restores it',()=>{
  const {scene,get,write}=fixture();
  write(menu+4,0);
  scene.present();
  assert.equal(get(slot),method);
  write(menu+4,root);
  scene.present();
  assert.equal(get(slot),marker);
  assert.equal(scene.resume({reason:'unmapped',pc:0x400000}),false);
  write(0xae349c,1);
  scene.present();
  assert.equal(get(slot),method);
});

test('reuses only the current camera and drops cached draws before a resource mutation',()=>{
  const {frame,calls,target,packet,write}=fixture();
  for(let i=0;i<3;i++) assert.equal(frame(i),false);
  assert.equal(frame(9),true);
  assert.deepEqual(calls,[0,0,1,1,2,2,9,9]);
  target.beforeMutation({});
  assert.equal(frame(10),true);
  target.beforeMutation(packet.vertices.buffer);
  assert.equal(frame(11),false);
  frame(12);frame(13);
  write(0x17000+0x14c,99);
  assert.equal(frame(14),false);
});

test('a mesh with guest clip planes always uses live state',()=>{
  const {frame,packet}=fixture();
  frame(1);
  packet.clipPlanes=new Float32Array(24);
  for (let i=2;i<7;i++) assert.equal(frame(i),false);
});

test('a mesh producing two draw calls never takes the single draw shortcut',()=>{
  const {frame,calls}=fixture();
  for (let i=0;i<6;i++) assert.equal(frame(i,true),false);
  assert.equal(calls.length,18);
});

test('other resolutions, SDR and changed vtables stay on the original path',()=>{
  const {scene,get,write}=fixture();
  for (const [ptr,value] of [[0xab3104,1280],[0xab3108,720],[0xad94e4,0],[slot-4,0x123456]]) {
    const old=get(ptr);
    write(ptr,value);
    scene.present();
    assert.equal(get(slot),method);
    assert.equal(get(ptr),value);
    write(ptr,old);
  }
});

test('mouse movement preserves the scene, edits invalidate it and inputs reach the game',()=>{
  const {rt,frame,inputs}=fixture();
  for (let i=0;i<3;i++) frame(i);
  const motion={type:'mousemove',dx:10},edit={type:'mousedown',button:0};
  rt.receiveInput(motion);
  assert.equal(frame(4),true);
  rt.receiveInput(edit);
  assert.equal(frame(5),false);
  assert.deepEqual(inputs,[motion,edit]);
});

test('secondary skin pass uses the live palette, eye, camera and matching light',()=>{
  const {write,packet,draw,scene,observed}=fixture();
  const obj=0x16000,lights=0x18000;
  write(sp,0x72c138);
  write(obj+0x20c,0x19000);
  packet.vs.result.reflection.floatRegionBytes=4096;
  write(lights,10);write(lights+4,20);write(lights+8,30);
  for (let i=1;i<=4;i++) {
    scene.present();
    write(0xb4f174,101);write(item+8,3);write(item+12,lights);
    const f=packet.constants.vs.F;
    f[16]=i;f[288]=i+1;f[400]=i+2;f[672]=i+3;f[4095]=i+4;
    assert.equal(draw(obj,1),false);
    f.fill(0);
    write(0xb4f174,294);write(item+8,1);write(item+12,lights+8);
    assert.equal(draw(obj,2),i===4);
  }
  assert.deepEqual(observed.at(-1),[4,5,6,7,8]);
  scene.present();
  assert.equal(draw(obj,2),false);
});

test('streamed meshes require an original draw of the same object in each frame',()=>{
  const {frame,target,packet,scene,draw,write}=fixture();
  for (let i=0;i<3;i++) frame(i);
  assert.equal(frame(4),true);
  target.beforeMutation(packet.vertices.buffer,true);
  assert.equal(frame(5),false);
  for (let i=6;i<=10;i++) {
    scene.present();
    write(0xb4f174,96);
    assert.equal(draw(0x16000,i),false);
    write(0xb4f174,98);
    assert.equal(draw(0x16000,i),i>=9);
  }
});

test('a replaced mesh warms up independently even late in the scene',()=>{
  const {frame,write}=fixture();
  for (let i=0;i<6;i++) frame(i);
  write(0x17000+0x208,0x19000);
  for (let i=6;i<=9;i++) assert.equal(frame(i),i===9);
});
