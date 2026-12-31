import test from 'node:test';
import assert from 'node:assert/strict';
import {characterDraws} from '../../web/host/character_draws.mjs';

const renderer=0x10000,list=0x11000,player=0x12000,cell=0x13000,sp=0x14000;
const a=0x16000,b=0x17000,c=0x18000,light=0x19000;
const slot=0xa36bf0+0x164,method=0x6cdf80,marker=0x400160;
function fixture(retainVertices) {
  const guest=new Uint8Array(0xc00000),view=new DataView(guest.buffer);
  const cpu=new Uint32Array(guest.buffer,0,9);
  const write=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
  write(0xabee6c,list);write(0xabee72,64);write(list+12,0x15000);
  write(0xad51d4,player);write(player+64,cell);
  write(cell,0xa0283c);write(cell+4,0x30);write(cell+0x24,1);write(cell+12,0x1fbb9);
  write(0xab3104,1024);write(0xab3108,768);write(0xad94e4,1);
  write(0xae8000,renderer);write(renderer,0xa36bf0);write(slot,method);write(slot-4,method);
  write(sp+16,0x8581b8);write(sp+40,0x85a21b);write(sp+104,0x85c40f);
  const packets=[],target={retainVertices,drawProgrammable(p){packets.push(p);return 0;}};
  const rt={guest,view,receiveInput(){}};
  const scene=characterDraws({memory:guest,regs:()=>0},rt,target);
  const bank=()=>({F:new Uint8Array(4096),I:new Uint8Array(16),B:new Uint8Array(16)});
  const stage=bytes=>({result:{reflection:{floatRegionBytes:bytes,intRegionBytes:16,boolRegionBytes:16}}});
  const packet={color:{texture:{},width:1024,height:768,format:113},vertices:{buffer:{}},indices:{buffer:{}},
    images:[],vs:stage(416),ps:stage(128),constants:{vs:bank(),ps:bank()}};
  function setup(obj,pass,lights=[]) {
    const item=obj+0x300;
    write(obj,get(obj+0x20c)?0xa3e100:0xa3e830);
    write(item,obj);write(item+4,pass);write(item+8,lights.length);write(item+12,item+20);
    lights.forEach((v,i)=>write(item+20+4*i,v));
    return item;
  }
  function draw(obj,pass,lights=[],multi=false) {
    const item=setup(obj,pass,lights);
    packet.ps.result.reflection.floatRegionBytes=({6:16,7:16,8:16,96:80,98:80,101:80,105:80,232:64,234:64,235:64,236:64,322:288,260:16,263:16,374:112,375:112,399:16})[pass]??128;
    write(0xb4f1a8,item);write(0xb4f174,pass);
    write(sp,get(obj+0x20c)?0x72c138:0x7316b8);write(sp+4,obj);write(sp+108,pass);
    cpu[1]=renderer;cpu[4]=sp;cpu[8]=marker;
    assert.ok(scene.resume({reason:'unmapped',pc:marker}));
    if (cpu[8]===method) {
      assert.equal(cpu[4],sp);
      target.drawProgrammable(packet);
      if (multi) target.drawProgrammable(multi===true?packet:multi);
      return false;
    }
    assert.equal(cpu[8],get(sp));assert.equal(cpu[4],sp+8);
    return true;
  }
  return {cpu,scene,rt,write,get,draw,packets,packet,target,setup};
}

test('the draw hook requires live gameplay with a valid cell and restores both slots',()=>{
  const {scene,write,get}=fixture();
  for (const [p,v] of [[cell+12,0],[list+40,1],[list+140,1],[list+12,0],[0xab3104,800],[0xad94e4,0]]) {
    const old=get(p);
    scene.present();
    assert.equal(get(slot),marker);
    write(p,v);scene.present();
    assert.equal(get(slot),method);assert.equal(get(slot-4),method);
    write(p,old);
  }
});

test('actor hooks keep unknown methods and restore the original slots on leaving the cell',()=>{
  const {scene,write,get,cpu}=fixture();
  const first=0xa2c51c+0x1f0,other=0xa2d9ac+0x1f0;
  write(first,0x5d6850);write(other,0x5d6840);
  scene.present();
  assert.equal(get(other),0x5d6840);
  const pc=get(first);
  assert.equal(pc,0x4001a4);
  cpu[4]=sp;cpu[8]=pc;
  assert.ok(scene.resume({reason:'unmapped',pc}));
  assert.equal(cpu[8],0x5d6850);
  write(cell+12,0);scene.present();
  assert.equal(get(first),0x5d6850);
  assert.equal(get(other),0x5d6840);
});

test('additional lighting follows this frame’s light identity, eye, position and flicker',()=>{
  const {scene,write,draw,packet,packets,target}=fixture();
  const {vs,ps}=packet.constants;
  for (let i=1;i<=5;i++) {
    scene.present();
    vs.F[0]=i;vs.F[400]=i+1;vs.F[288]=i+2;ps.F[64]=i+3;
    assert.equal(draw(a,98,[1,2,light]),false);
    vs.F.fill(0);ps.F.fill(0);
    assert.equal(draw(b,293,[light]),i>=4);
    if (i>=4) {
      const {vs,ps}=packets.at(-1).constants;
      assert.deepEqual([vs.F[0],vs.F[400],vs.F[256],ps.F[32]],[i,i+1,i+2,i+3]);
    }
  }
  scene.present();
  assert.equal(draw(b,293,[light]),false);
  scene.present();draw(a,98,[1,2,light]);
  assert.equal(draw(b,293,[light+4]),false);
  write(b+0x14c,1);
  assert.equal(draw(b,293,[light]),false);
  target.beforeMutation(packet.vertices.buffer);
  scene.present();draw(a,98,[1,2,light]);
  assert.equal(draw(b,293,[light]),false);
});

test('shadow projection, clipping, pixel constants and shadow map advance together',()=>{
  const {scene,draw,packet,packets}=fixture();
  packet.vs.result.reflection.floatRegionBytes=384;
  const {vs,ps}=packet.constants;
  for (let i=1;i<=5;i++) {
    scene.present();
    const texture={};
    packet.images=[{image:{texture}}];
    packet.clipPlanes=new Float32Array(24).fill(i);
    vs.F[128]=i;vs.F[256]=i+1;ps.F[96]=i+2;
    assert.equal(draw(a,374,[light]),false);
    vs.F.fill(0);ps.F.fill(0);
    assert.equal(draw(b,374,[light]),i>=4);
    if (i>=4) {
      const p=packets.at(-1);
      assert.equal(p.images[0].image.texture,texture);
      assert.equal(p.clipPlanes[0],i);
      assert.deepEqual([p.constants.vs.F[128],p.constants.vs.F[256],p.constants.ps.F[96]],[i,i+1,i+2]);
    }
  }
  scene.present();draw(a,374,[light+4]);
  assert.equal(draw(b,374,[light]),false);
});

test('walking and auto-repeat keep warm meshes while material changes and edits invalidate them',()=>{
  const {scene,draw,write,packet,rt}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  function frame() {
    scene.present();draw(a,260);
    return draw(c,260);
  }
  for (let i=0;i<3;i++) assert.equal(frame(),false);
  for (const code of ['KeyW','KeyA','KeyS','KeyD','ShiftLeft','ShiftRight']) {
    for (const event of [{type:'keydown',code},{type:'keydown',code,repeat:true},{type:'keyup',code}]) {
      rt.receiveInput(event);
      assert.equal(frame(),true);
    }
  }
  rt.receiveInput({type:'keydown',code:'KeyF',repeat:true});
  assert.equal(frame(),true);
  write(c+0x210,0x26000);
  assert.equal(frame(),false);
  for (let i=0;i<3;i++) frame();
  rt.receiveInput({type:'mousedown',button:0});
  assert.equal(frame(),false);
});

test('attack and block keep warm draws only in HUD mode with no menu on the stack',()=>{
  const {scene,draw,write,packet,rt}=fixture();
  const manager=0x20000;
  write(0xae14f0,manager);
  write(manager+8,1);
  packet.vs.result.reflection.floatRegionBytes=64;
  function frame() {
    scene.present();draw(a,260);
    return draw(c,260);
  }
  for (let i=0;i<3;i++) assert.equal(frame(),false);
  for (const button of [0,2]) for (const type of ['mousedown','mouseup']) {
    rt.receiveInput({type,button});
    assert.equal(frame(),true);
  }
  write(c+0x210,0x26000);
  rt.receiveInput({type:'mousedown',button:0});
  assert.equal(frame(),false);
  for (const [mode,top,button] of [[2,0,0],[1,1002,0],[1,0,1]]) {
    write(manager+8,mode);write(manager+0xe0,top);
    for (let i=0;i<3;i++) frame();
    assert.equal(frame(),true);
    rt.receiveInput({type:'mouseup',button});
    assert.equal(frame(),false);
  }
});

test('a crowded fight keeps recent meshes and reclaims cold entries at frame boundaries',()=>{
  const {scene,draw,packet,target}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  scene.present();
  for (let i=0;i<8200;i++) draw(0x30000+i*1024,260);
  assert.equal(scene.stats().created,8192);
  const first=0x30000,hot=first+3000*1024;
  for (let i=2;i<=17;i++) {
    scene.present();draw(first,260);
    assert.equal(draw(hot,260),i>=4);
  }
  assert.equal(scene.stats().created,2);
  assert.equal(draw(first+1024,260),false);
  assert.equal(draw(first+8192*1024,260),false);
  assert.equal(scene.stats().created,4);
  target.beforeMutation(packet.indices.buffer,false);
  scene.present();draw(first,260);
  assert.equal(draw(hot,260),false);
});

test('only one-draw packets with live transforms survive an edit or reorder',()=>{
  const {scene,draw,write,packet,rt}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  for (let i=0;i<4;i++) {
    scene.present();draw(a,260);
    assert.equal(draw(b,260,[],true),false);
    assert.equal(draw(c,260),i===3);
  }
  scene.present();draw(b,260,[],true);
  assert.equal(draw(c,260),false);
  scene.present();draw(a,260);
  write(c+0x14c,9);
  assert.equal(draw(c,260),false);
  write(c+0x14c,0);
  rt.receiveInput({type:'keydown',code:'KeyF'});
  scene.present();draw(a,260);
  assert.equal(draw(c,260),false);
});

test('batched list consumption preserves order, pool, counters and first miss',()=>{
  const {scene,draw,write,get,packet,packets,setup}=fixture();
  const acc=0x20000,pass=260,queue=acc+248+pass*16,head=0x30000,next=head+16,miss=next+16;
  const data=0x32000,vt=data+0x100;
  packet.vs.result.reflection.floatRegionBytes=64;
  write(c+0x208,data);write(data,vt);write(vt+92,0x6f8790);write(data+64,42);
  for (let i=0;i<3;i++) {
    scene.present();
    for (const obj of [a,b,c]) {
      packet.start=obj;
      draw(obj,pass);
    }
  }
  write(sp+56,acc);write(sp+88,queue-248);write(sp+112,next);
  write(acc,0xa585e0);write(queue,0xa58594);write(0xa5859c,0x494390);
  write(queue+4,head);write(queue+8,miss);write(queue+12,3);
  write(head,next);write(head+8,setup(b,pass));
  write(next,miss);write(next+4,head);write(next+8,setup(c,pass));
  write(miss+4,next);write(miss+8,setup(0x34000,pass));
  write(0xad7f04,0xffffffff);write(0xad7ef0,0x36000);
  for (const [locked,back] of [[1,next],[0,head],[0,next]]) {
    write(0xad7f08,locked);write(miss+4,back);
    scene.present();packet.start=a;draw(a,pass);
    assert.equal(draw(b,pass),true);
    if (locked || back!==next) {
      assert.equal(get(queue+4),head);
      assert.equal(get(0xad7ef0),0x36000);
    }
  }
  assert.deepEqual(packets.slice(-3).map(p=>p.start),[a,b,c]);
  assert.equal(get(queue+4),next);assert.equal(get(queue+8),miss);assert.equal(get(queue+12),2);
  assert.equal(get(next+4),0);assert.equal(get(sp+112),miss);
  assert.equal(get(0xad7ef0),head);assert.equal(get(head),0x36000);assert.equal(get(head+8),0);
  assert.equal(get(0xb4f50c),1);assert.equal(get(0xb4f504),42);
});

test('a skinned mesh needs its own current pose, even when transforms match',()=>{
  const {scene,draw,packet,packets,write}=fixture();
  packet.vs.result.reflection.floatRegionBytes=4096;
  write(a+0x20c,0x31000);write(b+0x20c,0x32000);
  const {vs,ps}=packet.constants;
  for (let i=1;i<=5;i++) {
    scene.present();
    vs.F[16]=i;vs.F[672]=i+1;vs.F[4095]=i+2;
    vs.F[272]=i+3;ps.F[48]=i+4;
    draw(a,105,[1,light,2]);
    vs.F.fill(0);ps.F.fill(0);
    assert.equal(draw(a,294,[light]),i>=4);
    if (i>=4) {
      const {vs,ps}=packets.at(-1).constants;
      assert.deepEqual([vs.F[16],vs.F[672],vs.F[4095],vs.F[256],ps.F[32]],[i,i+1,i+2,i+3,i+4]);
    }
  }
  scene.present();draw(b,105,[1,light,2]);
  assert.equal(draw(a,294,[light]),false);
});

test('validated projection follows a moving camera and point light across world transforms',()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  const put=(p,data)=>new Float32Array(rt.guest.buffer,p,data.length).set(data);
  const camera=0xb52450,view=renderer+0x980,lamp=0x1a000;
  put(camera,[1,2,3]);
  put(view,[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0]);
  put(b+0x14c,[1,0,0,0,1,0,0,0,1,10,20,30,1]);
  write(light+0x100,lamp);put(lamp+0x170,[15,26,37]);
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,18,0,3,0,54,0,0,4,103,0,0,1,27]);
  v.set([-9,-18,-27],100);
  v.set([5,6,7,100],64);
  for (let i=0;i<3;i++) {
    scene.present();draw(a,293,[light]);
    assert.equal(draw(b,293,[light]),false);
  }
  put(camera,[4,5,6]);put(lamp+0x170,[11,22,33]);
  scene.present();draw(a,293,[light]);
  assert.equal(draw(b,293,[light]),true);
  const values=new Float32Array(packets.at(-1).constants.vs.F.buffer);
  assert.deepEqual([...values.slice(0,16)],[2,0,0,12,0,3,0,45,0,0,4,91,0,0,1,24]);
  assert.deepEqual([...values.slice(100,103)],[-6,-15,-24]);
  assert.deepEqual([...values.slice(64,68)],[1,2,3,100]);
  put(view+27*4,[0]);
  scene.present();draw(a,293,[light]);
  assert.equal(draw(b,293,[light]),false);
});

test('a different shader layout or number of lights stays on the guest path',()=>{
  const {scene,draw,packet}=fixture();
  for (let i=0;i<6;i++) {
    scene.present();draw(a,293,[light]);
    packet.vs.result.reflection.floatRegionBytes=64;
    assert.equal(draw(b,293,[light]),false);
    packet.vs.result.reflection.floatRegionBytes=416;
    assert.equal(draw(c,293,[]),false);
  }
});

test('market specular draws read current fade and sunlight after motion',()=>{
  const {scene,draw,packet,write,rt,packets}=fixture();
  const link=0x1a000,state=0x1b000,shader=0x1c000;
  write(b+0x184,link);write(link+8,shader);
  write(b+0x200,state);write(state+24,shader);
  write(shader,0xa5a3c0);write(0xa5a40c,0x8a6780);write(0xa5a414,0x7a3c10);
  const sun=new Float32Array(packet.constants.ps.F.buffer,32,4);
  sun.set([0.75,0.25,0.5,0.375]);
  write(cell+0x24,0);write(cell+12,0x1bd20);
  const f=new Float32Array(rt.guest.buffer);
  f.set([1,2,3],0xb52450/4);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0],(renderer+0x980)/4);
  f.set([1,0,0,0,1,0,0,0,1,10,20,30,1],(b+0x14c)/4);
  f.set([1,0,0],0xb523a0/4);
  packet.vs.result.reflection.floatRegionBytes=544;
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,18,0,3,0,54,0,0,4,103,0,0,1,27]);
  v.set([-1,0,0],52);
  v.set([1,0,0,10,0,1,0,20,0,0,1,30,0,0,0,1],112);
  v.set([-9,-18,-27],100);
  f[(shader+0x280)/4]=1;
  function render() {
    scene.present();
    draw(a,132,[light]);
    draw(a,284,[light]);
    return draw(b,284,[light]);
  }
  for (let i=0;i<3;i++) assert.equal(render(),false);
  assert.equal(render(),true);
  f[0xb52450/4]++;
  f[(shader+0x280)/4]=0.25;
  sun.set([0.125,0.75,1,0.625]);
  assert.equal(render(),true);
  const {vs,ps}=packets.at(-1).constants;
  assert.equal(new Float32Array(vs.F.buffer)[100],-8);
  assert.deepEqual([...new Float32Array(ps.F.buffer,32,4)],[0.03125,0.1875,0.25,0.625]);
  write(0xa5a414,0);
  assert.equal(render(),false);
  write(0xa5a414,0x7a3c10);
  // The real draw supplied an unscaled color, so the new prediction
  // cannot be used even though the shader table looks familiar again.
  assert.equal(render(),false);
});

test('market canopy draws follow the current sun, camera, fog and shadow offsets',()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  write(cell+0x24,0);write(cell+12,0x1bd20);
  const f=new Float32Array(rt.guest.buffer);
  f.set([1,2,3],0xb52450/4);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0],(renderer+0x980)/4);
  f.set([1,0,0,0,1,0,0,0,1,10,20,30,1],(b+0x14c)/4);
  f.set([1,0,0],0xb523a0/4);
  packet.vs.result.reflection.floatRegionBytes=544;
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,18,0,3,0,54,0,0,4,103,0,0,1,27]);
  v.set([-1,0,0],52);
  v.set([1,0,0,10,0,1,0,20,0,0,1,30,0,0,0,1],112);
  for (let i=0;i<3;i++) {
    scene.present();draw(a,132,[light]);
    assert.equal(draw(b,132,[light]),false);
  }
  f.set([0,-3,-4],0xb523a0/4);
  f.set([4,5,6],0xb52450/4);
  v[92]=900;v[132]=7;packet.constants.ps.F[16]=41;packet.constants.ps.F[32]=55;
  scene.present();draw(a,132,[light]);
  assert.equal(draw(b,132,[light]),true);
  const {vs,ps}=packets.at(-1).constants;
  const out=new Float32Array(vs.F.buffer);
  assert.deepEqual([out[3],out[7],out[53],out[54],out[92],out[132],ps.F[16],ps.F[32]],
    [12,45,Math.fround(0.6),Math.fround(0.8),900,7,41,55]);
  scene.present();
  assert.equal(draw(b,132,[light]),false); // No current pass to supply fog and colors.
});

test('market fog overlay requires a current source and follows the live fog range and color',()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  write(cell+0x24,0);write(cell+12,0x1bd20);
  const f=new Float32Array(rt.guest.buffer);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0],(renderer+0x980)/4);
  f.set([1,0,0,0,1,0,0,0,1,10,20,30,1],(b+0x14c)/4);
  packet.vs.result.reflection.floatRegionBytes=400;
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,20,0,3,0,60,0,0,4,115,0,0,1,30]);
  for (let i=0;i<3;i++) {
    scene.present();draw(a,399);
    assert.equal(draw(b,399),false);
  }
  v.set([100,40,0,0,0.5,0.25,0.75,0],92);
  scene.present();draw(a,399);
  assert.equal(draw(b,399),true);
  const out=new Float32Array(packets.at(-1).constants.vs.F.buffer);
  assert.deepEqual(out.slice(92,100),v.slice(92,100));
  scene.present();
  assert.equal(draw(b,399),false);
});

test('the market restores the landscape renderer and rejects unrelated callers',()=>{
  const {scene,write,get,cpu}=fixture();
  const landscape=0xa36bf0+0x16c,original=0x6ce2a0;
  write(0x9fb0bc,0x494220);
  write(landscape,original);
  scene.present();
  assert.equal(get(0x9fb0bc),0x494220);
  assert.equal(get(landscape),original);
  write(cell+0x24,0);write(cell+12,0x1bd20);
  scene.present();
  assert.equal(get(0x9fb0bc),0x4001c8);
  const hook=get(landscape);
  assert.notEqual(hook,original);
  cpu[8]=hook;cpu[4]=sp;cpu[1]=renderer;
  write(sp,0x7316f8);write(sp+16,0x8bab86);
  assert.equal(scene.resume({reason:'unmapped',pc:hook}),true);
  assert.equal(cpu[8],original);
  assert.equal(cpu[4],sp);
  write(list+24,1);
  scene.present();
  assert.equal(get(0x9fb0bc),0x494220);
  assert.equal(get(landscape),original);
});

test('reflection clips against the water plane and keeps terrain layers separate',()=>{
  const {scene,setup,write,get,cpu,rt,packet,target,packets}=fixture();
  write(cell+0x24,0);write(cell+12,0x1bd20);
  write(0xa36bf0+0x16c,0x6ce2a0);
  const f=new Float32Array(rt.guest.buffer);
  f.set([1,2,3],0xb52450/4);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,2,0,0,0,4,1,0,0,-5,0],(renderer+0x980)/4);
  f.set([1,0,0],0xb523a0/4);
  f.set([1,0,0,0,1,0,0,0,1,10,20,30,1],(b+0x14c)/4);
  packet.color={texture:{},width:256,height:256,format:21};
  packet.vs.result.reflection.floatRegionBytes=224;
  packet.ps.result.reflection.floatRegionBytes=48;
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,20,0,3,0,60,0,2,4,155,0,0,1,30]);
  v.set([-1,0,0],52);
  write(0xa5859c,0x494390);write(b+0x208,0x28000);
  const first=setup(a,73,[light]),layer=setup(b,73,[light]);
  write(sp,0x7316f8);write(sp+16,0x8b9cb8);write(0xb4f174,72);
  function render(obj,item) {
    write(sp+4,obj);write(0xb4f1a8,item);
    cpu[1]=renderer;cpu[4]=sp;cpu[8]=get(0xa36bf0+0x16c);
    assert.ok(scene.resume({reason:'unmapped',pc:cpu[8]}));
    if (cpu[8]===0x6ce2a0) {target.drawProgrammable(packet);return false;}
    return true;
  }
  for (let i=0;i<3;i++) {
    scene.present();render(a,first);
    assert.equal(render(b,layer),false);
  }
  f[(renderer+0x980)/4+22]=3;
  scene.present();render(a,first);
  // The list still contains the last rendered tile. On a hit, advance
  // the saved iterator and recycle its predecessor exactly once.
  const queue=0x30000,head=0x31000,node=head+12,tail=node+12;
  write(0xad7f04,0xffffffff);
  write(queue,0xa58594);write(queue+4,head);write(queue+8,tail);write(queue+12,4);
  write(head,node);write(head+8,first);
  write(node,tail);write(node+4,head);write(node+8,layer);write(tail+4,node);
  write(0x9eb06c,0xc00160);write(0x9eb074,0xc00180);write(0x9eb0d0,0xc002f0);
  const detached=head-12;
  write(sp,0x8b9f75);write(sp+4,detached);write(sp+56,node);
  cpu[1]=queue;cpu[4]=sp;cpu[8]=get(0xa5859c);
  assert.ok(scene.resume({reason:'unmapped',pc:cpu[8]}));
  assert.deepEqual([get(queue+4),get(queue+12),get(sp+56),get(node+4),get(0xad7ef0)],[node,3,tail,0,head]);
  assert.equal(get(head),detached);
  assert.equal(new Float32Array(packets.at(-1).constants.vs.F.buffer)[11],175);
  write(sp,0x7316f8);
  const other=layer+64;
  rt.guest.copyWithin(other,layer,layer+16);
  rt.guest[other+9]=1;
  assert.equal(render(b,other),false);
});

test('Imperial City cells, the inn and the opening cell warm independently and release hooks during loading',()=>{
  const {scene,draw,packet,write,get,target}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  for (const id of [0x1fbb9,0x2c171,0x1bd20,0x1bd1f,0x1bd20,0x1bdbb,0x1bd70,0x1c29b,
      0x1bcf5,0x1bd93,0x1bd47,0x1bfe5,0x1bffc,0x5f4b,0x2c171,0x1fbb9,0x1bd20]) {
    write(cell+12,id);
    write(cell+0x24,Number(id===0x1fbb9 || id===0x2c171));
    for (let i=0;i<4;i++) {
      scene.present();
      assert.equal(scene.active(),true);
      assert.equal(scene.openingCell(),id===0x1fbb9);
      draw(a,260);
      assert.equal(draw(b,260),i===3);
    }
  }
  write(list+24,1); // Loading menu (1007)
  scene.present();
  assert.equal(scene.active(),false);
  assert.equal(get(slot),method);
  assert.equal(target.beforeMutation,undefined);
  write(list+24,0);write(cell+12,0);
  scene.present();
  assert.equal(scene.active(),false);
  assert.equal(scene.openingCell(),false);
});

test('exterior hooks follow the live CELL flags across worlds and require the supported display and HUD',()=>{
  const {scene,write,get,target}=fixture();
  const landscape=0xa36bf0+0x16c;
  write(landscape,0x6ce2a0);
  write(0x9fb0bc,0x494220);
  function check(id,enabled) {
    write(cell+12,id);
    scene.present();
    assert.equal(scene.active(),enabled,id.toString(16));
    assert.equal(get(landscape)!==0x6ce2a0,enabled);
    assert.equal(get(0x9fb0bc)!==0x494220,enabled);
    assert.equal(!!target.beforeMutation,enabled);
  }
  write(cell+0x24,0);
  for (const id of [0x2864f,0x28635,0x2864b,0x5e1f,0x101bd1f]) check(id,true);
  write(cell+0x24,1);
  scene.present();
  assert.equal(scene.active(),true);
  assert.equal(get(landscape),0x6ce2a0);
  assert.equal(get(0x9fb0bc),0x494220);
  write(cell+0x24,0);
  check(0x101bd1f,true);
  for (const [address,invalid,original] of [[cell,0xa02840,0xa0283c],[cell+4,0x31,0x30],[0xab3104,1920,1024],[0xab3108,1080,768],
      [0xad94e4,0,1],[list+24,1,0],[list+12,0,0x15000]]) {
    check(0x1bd1f,true);
    write(address,invalid);
    check(0x1bd1f,false);
    write(address,original);
  }
});

test('reloading a cell at a new address discards retained draws even with the same form ID',()=>{
  const {scene,draw,packet,write,rt}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  write(cell+12,0x22ff6);
  for (let i=0;i<4;i++) {
    scene.present();
    draw(a,260);
    assert.equal(draw(b,260),i===3);
  }
  rt.guest.copyWithin(cell+256,cell,cell+64);
  write(player+64,cell+256);
  scene.present();
  assert.equal(scene.active(),true);
  draw(a,260);
  assert.equal(draw(b,260),false);
});

test('switching out of the cell drops old bindings even if the same addresses return',()=>{
  const {scene,draw,packet,write,get,target}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  for (let i=0;i<4;i++) {
    scene.present();draw(a,260);
    assert.equal(draw(b,260),i===3);
  }
  write(cell+12,0x1fbba);scene.present();
  assert.equal(get(slot),marker);
  assert.equal(typeof target.beforeMutation,'function');
  draw(a,260);
  assert.equal(draw(b,260),false);
  write(cell+12,0x1fbb9);scene.present();
  draw(a,260);
  assert.equal(draw(b,260),false);
});

test('skip empty passes only in the two known loops with the shader already initialized',()=>{
  const {scene,cpu,write,get}=fixture();
  const parent=0x20000,slot=0xa585e0+0x60;
  write(parent,0xa585e0);write(slot,0x859af0);
  scene.present();
  const pc=get(slot);
  assert.notEqual(pc,0x859af0);
  function run(ret,index,want) {
    cpu[1]=cpu[6]=parent;cpu[4]=sp;cpu[7]=index;cpu[8]=pc;
    write(sp,ret);write(sp+4,index);
    assert.ok(scene.resume({reason:'unmapped',pc}));
    assert.deepEqual([cpu[8],cpu[4],cpu[7],get(sp+4)],[0x859af0,sp,want,want]);
  }
  run(0x85c40f,4,4);
  write(0xb4f1b4,0x24000);
  write(parent+0x104+16*96,1);
  run(0x85c40f,4,96);
  run(0x85c40f,96,96);
  run(0x85c40f,97,378);
  run(0x85c48d,379,406);
  run(0x85c48d,378,378);
  run(0x85c40e,4,4);
  write(list+40,1);scene.present();
  assert.equal(get(slot),0x859af0);
});

test('opaque pass insertion preserves queue order and stops before fog or a locked pool',()=>{
  const {scene,cpu,write,get,rt}=fixture();
  const parent=0x20000,slot=0xa58598,q=parent+248+16*98;
  const first=0x30000,second=first+12,next=second+12,link=0x31000,base=sp+16;
  write(slot,0x4f1fe0);write(parent,0xa585e0);write(q,0xa58594);
  rt.guest[parent+0x1b38]=1;
  write(first,second);write(second,next);write(0xad7ef0,first);
  write(sp,0x856308);write(sp+4,98);write(sp+8,0x85d806);write(sp+12,base+0x18);
  write(base+0x18,a);write(base+0x14,link);
  write(link+8,b);write(link,link+12);write(link+20,c);
  for (const item of [a,b,c]) {
    write(item,0x34000);write(item+4,item===c?399:98);
  }
  cpu[1]=cpu[6]=q;cpu[3]=parent;cpu[4]=sp;
  scene.present();
  const pc=get(slot);
  for (const locked of [true,false]) {
    write(0xad7f04,locked?0:0xffffffff);
    cpu[8]=pc;
    assert.ok(scene.resume({reason:'unmapped',pc}));
    if (locked) assert.deepEqual([cpu[4],cpu[8],get(q+12),get(0xad7ef0)],[sp,0x4f1fe0,0,first]);
  }
  assert.deepEqual([cpu[4],cpu[8],cpu[0],cpu[5]],[base,0x85d806,second,b]);
  assert.deepEqual([get(q+4),get(q+8),get(q+12)],[first,second,2]);
  assert.deepEqual([get(first),get(first+8),get(second+4),get(second+8)],[second,a,first,b]);
  assert.deepEqual([get(base+0x14),get(base+0x18),get(0xad7ef0),get(0xb4f500)],[link+12,b,next,16]);
});

test('skinned shadows share only a matching live projection and retain their own bones',()=>{
  const {scene,draw,packet,packets,write}=fixture();
  packet.vs.result.reflection.floatRegionBytes=4096;
  write(a+0x20c,0x31000);write(b+0x20c,0x32000);
  const {vs}=packet.constants;
  for (let i=1;i<=5;i++) {
    scene.present();
    packet.clipPlanes=undefined;
    vs.F[16]=i;vs.F[672]=i;
    draw(a,105,[1,light,2]);
    vs.F[672]=i+1;
    if (i===5) vs.F[16]++;
    draw(b,105,[1,light,2]);
    packet.images=[{image:{texture:{}}}];
    packet.clipPlanes=new Float32Array(24).fill(i);
    vs.F[16]=i;vs.F[128]=i+2;vs.F[672]=i;
    assert.equal(draw(a,375,[light]),false);
    assert.equal(draw(b,375,[light]),i===4);
    if (i===4) {
      const p=packets.at(-1);
      assert.deepEqual([p.constants.vs.F[128],p.constants.vs.F[672],p.clipPlanes[0]],[i+2,i+1,i]);
    }
  }
});

test('streamed face passes follow the current vertex range and reject changed data or a color input',()=>{
  for (const mode of ['same','color','uv','indices','retained','full','range']) {
    const saved={buffer:{},offset:144},copies=[];
    const {scene,write,draw,packet,packets,target}=fixture(mode==='same'?undefined:bytes=>{
      copies.push(bytes.slice());
      if (mode!=='full') return saved;
    });
    const data=0x25000;
    write(a+0x208,data);write(data,0xa3e8d8);write(data+8,4);write(data+44,0x80000001);
    const {vertices,indices,vs}=packet;
    Object.assign(packet,{stride:72,offset:0,start:0,indexSize:2,primitives:2,strip:true,
      elements:[[0,0,2,0,0,0],[0,24,3,0,10,0],[0,40,1,0,5,0]]});
    vs.result.reflection.inputs=[{usage:0,usageIndex:0},{usage:mode==='color'?10:5,usageIndex:0}];
    function upload(base,later) {
      packet.base=base;
      const vb=new Uint8Array(4*72),ib=new Uint8Array(8);
      vb[0]=Math.floor(base/4)%10;
      if (mode==='range' && vb[0]===5) ib[0]=4;
      if (later) {
        vb[24]=1;
        if (mode==='uv') vb[40]=1;
        if (mode==='indices') ib[0]=1;
      }
      target.beforeMutation(vertices.buffer,true,base*72,vb);
      target.beforeMutation(indices.buffer,true,0,ib);
    }
    for (let i=1;i<=6;i++) {
      scene.present();
      const extra=mode==='retained' || mode==='full';
      vs.result.reflection.floatRegionBytes=extra?400:304;
      upload(i*4,false);
      assert.equal(extra?draw(a,146,[1,2]):draw(a,96,[1,2,3]),false);
      if (i===5) target.beforeMutation(vertices.buffer,true,i*4*72+4,new Uint8Array(4));
      if (i===6) target.beforeMutation(indices.buffer,true,0,new Uint8Array(8).fill(1));
      vs.result.reflection.floatRegionBytes=64;
      upload(i*4+40,true);
      const hit=draw(a,260);
      const retained=i===5 && mode==='retained';
      assert.equal(hit,retained || (i===4 && (extra || mode==='same' || mode==='range')),mode+' frame '+i);
      if (hit) {
        const q=packets.at(-1);
        assert.equal(q.base,retained?0:i*4);
        assert.equal(q.offset,retained?144:0);
        assert.equal(q.vertices,retained?saved:vertices);
      }
      if (mode==='range') assert.equal(copies.length,0);
      if (i===6 && extra) assert.deepEqual(copies.map(b=>b[0]),[5]);
    }
  }
});

test('a rebuilt face and its later pass share the current retained vertices only for one frame',()=>{
  const copies=[];
  const {scene,write,get,draw,packet,packets,target,rt}=fixture(bytes=>{
    const range={offset:288*copies.length,buffer:{},bytes:bytes.slice()};
    copies.push(range);
    return range;
  });
  const data=0x25000,pos=0x26000,extra=0x27000,manager=0x28000,scratch=0x29000;
  const words=new Uint32Array(rt.guest.buffer);
  write(renderer+0x8b0,manager);write(manager,0xa3824c);
  write(manager+64,scratch);write(manager+68,4096);
  write(a+0x208,data);write(data,0xa3e8d8);write(data+8,4);
  words.set([pos,pos+64,0,pos+128,0x80000001,0,extra],data/4+7);
  words.set([2,1,0,pos+192],data/4+16);
  words.set([0xa01d6c,1,0,4,2,extra+64,0,0,extra+128,0x20002],extra/4);
  for (let i=0;i<2;i++) {
    const block=extra+256+64*i;
    words.set([2,3,12,48,12,i,0],extra/4+16+7*i);
    write(extra+128+4*i,block);
    words.set([0xa3f898,48,block+12],block/4);
  }
  const {vs,vertices,indices}=packet;
  Object.assign(packet,{stride:72,offset:0,start:0,base:0,indexSize:2,primitives:2,strip:true,
    elements:[[0,0,2,0,0,0],[0,12,2,0,3,0],[0,24,3,0,10,0],
      [0,40,1,0,5,0],[0,48,2,0,6,0],[0,60,2,0,7,0]]});
  vs.result.reflection.inputs=[{usage:0,usageIndex:0}];
  for (let i=1;i<=5;i++) {
    scene.present();
    vs.result.reflection.floatRegionBytes=304;
    assert.equal(draw(b,96,[1,2,3]),false);
    write(pos,i);
    if (i<=3) {
      const vb=new Uint8Array(288);
      vb[0]=i;
      target.beforeMutation(vertices.buffer,true,0,vb);
      target.beforeMutation(indices.buffer,true,0,new Uint8Array(8));
    } else write(data+44,0x80010001);
    assert.equal(draw(a,96,[1,2,3]),i>3);
    vs.result.reflection.floatRegionBytes=64;
    assert.equal(draw(a,260),i>3);
    if (i>3) {
      assert.equal(get(data+44),0x80000001);
      assert.equal(get(scratch),i);
      assert.equal(copies.at(-1).bytes[0],i);
      for (const p of packets.slice(-2)) {
        assert.equal(p.vertices,copies.at(-1));
        assert.equal(p.offset,288*(i-4));
      }
    }
  }
  assert.equal(copies.length,2);
  assert.equal(scene.stats().faceLights,2);
});

function shaderFixture() {
  const {scene,cpu,write,get,rt}=fixture();
  const shader=0x20000,pass=0x21000,slots=0x22000,states=0x23000,node=0x24000;
  const nodes=0x25000,lists=0x26000,slot=0xa374b0;
  write(slot,0x6df840);write(sp,0x6d1f9b);
  write(shader,0xa37430);write(shader+56,1);write(shader+60,pass);
  write(shader+68,slots);write(slots,pass);write(shader+72,0x10008);
  write(0xae6f20,1);write(pass,0xa3607c);write(pass+96,2);
  rt.guest[pass+0x5d]=1;
  write(pass+48,states);write(states,1);write(states+12,1);write(states+16,node);
  write(0xae714c,nodes);write(0xae7148,lists);
  for (const pool of [nodes,lists]) {
    write(pool,pool+16);write(pool+4,2);write(pool+8,1);
  }
  scene.present();
  return {cpu,scene,write,get,rt,shader,pass,slots,states,node,nodes,lists,slot};
}

test('single-node shader cleanup checks both pools before returning either object',()=>{
  const {cpu,scene,write,get,shader,pass,slots,states,node,nodes,lists,slot}=shaderFixture();
  function run() {
    const pc=get(slot),refs=get(pass+96);
    cpu[1]=shader;cpu[4]=sp;cpu[8]=pc;
    assert.ok(scene.resume({reason:'unmapped',pc}));
    assert.deepEqual([cpu[8],cpu[4],get(pass+96)],[0x6df840,sp,refs]);
  }
  for (const [ptr,value] of [[node+8,node],[pass+96,3],[lists+8,2],[lists+16,states],[pass+68,b],[slots,b]]) {
    const saved=get(ptr);
    write(ptr,value);run();write(ptr,saved);
    assert.deepEqual([get(nodes+8),get(lists+8),get(pass+48),get(states+16)],[1,1,states,node]);
  }
  run();
  assert.deepEqual([get(nodes+8),get(lists+8),get(nodes+20),get(lists+20)],[2,2,node,states]);
  assert.deepEqual([get(pass+48),get(states+12),get(states+16)],[0,0,0]);
});

test('unrecognized methods and changed slots survive scene install and removal',()=>{
  const {scene,cpu,write,get}=fixture();
  const node=0xa3af90+0x74,shape=0xa3e100+0x78,strip=0xa3e830+0x78;
  const checks=[[node,0x706ab0,0x7008e0],[shape,0x741880,0x6fd3b5],
    [0xa48530,0x808880,0x831efd],[0xa4f158,0x808880,0x831efd],[0x9fef58,0x4a8d60,0x868170]];
  for (const [slot,method] of checks) write(slot,method);
  write(strip,0x400168);
  scene.present();
  for (const [slot,method,ret] of checks) {
    const pc=get(slot);
    assert.notEqual(pc,method);
    cpu[4]=sp;cpu[8]=pc;cpu[1]=3;
    write(sp,ret);
    assert.ok(scene.resume({reason:'unmapped',pc}));
    assert.deepEqual([cpu[8],cpu[4],get(sp)],[method,sp,ret]);
  }
  write(node,0x700000);write(list+40,1);scene.present();
  assert.deepEqual([get(node),get(strip)],[0x700000,0x400168]);
  for (const [slot,method] of checks.slice(1)) assert.equal(get(slot),method);
});

test('two skinned partitions retain their own live palettes and require both base draws',()=>{
  const {scene,write,draw,packet,packets,target}=fixture();
  write(a+0x20c,0x31000);
  packet.vs.result.reflection.floatRegionBytes=4096;
  const second={...packet,vertices:{buffer:{}},indices:{buffer:{}},constants:structuredClone(packet.constants)};
  for (let i=1;i<=5;i++) {
    scene.present();
    for (const [j,p] of [packet,second].entries()) {
      const {vs,ps}=p.constants;
      vs.F[272]=i;ps.F[48]=i+1;
      vs.F[672]=i+2+j;vs.F[4095]=i+4+j;
    }
    assert.equal(draw(a,105,[1,light,2],second),false);
    for (const p of [packet,second]) {
      p.constants.vs.F.fill(0);
      p.constants.ps.F.fill(0);
    }
    assert.equal(draw(a,294,[light],second),i>=4);
    if (i>=4) for (const [j,p] of [packet,second].entries()) {
      const q=packets.at(j-2),{vs,ps}=q.constants;
      assert.equal(q.vertices.buffer,p.vertices.buffer);
      assert.equal(q.indices.buffer,p.indices.buffer);
      assert.deepEqual([vs.F[256],ps.F[32],vs.F[672],vs.F[4095]],[i,i+1,i+2+j,i+4+j]);
    }
  }
  scene.present();
  draw(a,105,[1,light,2]);
  assert.equal(draw(a,294,[light],second),false);
  target.beforeMutation(second.indices.buffer);
  scene.present();
  draw(a,105,[1,light,2],second);
  assert.equal(draw(a,294,[light],second),false);
});

test('two skinned draws with different material constants cannot seed a replay',()=>{
  const {scene,write,draw,packet}=fixture();
  write(a+0x20c,0x31000);
  packet.vs.result.reflection.floatRegionBytes=4096;
  const second={...packet,vertices:{buffer:{}},indices:{buffer:{}},constants:structuredClone(packet.constants)};
  for (let i=1;i<=5;i++) {
    scene.present();
    second.constants.ps.F[16]=0;
    draw(a,105,[1,light,2],second);
    second.constants.ps.F[16]=1;
    assert.equal(draw(a,294,[light],second),false);
  }
});

test('geometry continuations respect bound overrides and restore owned prison methods',()=>{
  const {scene,write,get,cpu}=fixture();
  const slots=[[0xa3b670,0x7088c0,0x400188],[0xa38798,0x6dff70,0x40018c],
    [0xa59734,0x870df0,0x400198]];
  for (const vt of [0xa58594,0xa5a69c,0xa58d98]) {
    slots.push([vt+4,0x4f1fe0,0x40016c],[vt+8,0x494390,0x400194]);
  }
  for (const vt of [0xa3e100,0xa3e830]) {
    slots.push([vt+0x74,0x706ab0,0x400170],[vt+0x78,0x741880,0x400168]);
  }
  for (const [p,method] of slots) write(p,method);
  assert.equal(scene.active(),false);
  scene.present();
  assert.ok(scene.active());
  for (const [p,,pc] of slots) assert.equal(get(p),pc);
  write(a+0x208,b);
  write(a+0x118,0x3f800000);
  for (const [vt,ret,next] of [[0xa3e100,0x6fd3ae,0x6fd3b5],[0xa3e830,0x6fd3f5,0x6fd3fc]]) {
    write(a,vt);
    function resume(from) {
      write(sp,from);
      cpu[1]=cpu[6]=a;cpu[4]=sp;cpu[8]=0x400170;
      assert.ok(scene.resume({reason:'unmapped',pc:cpu[8]}));
      return [cpu[4],cpu[8]];
    }
    assert.deepEqual(resume(0x7008e0),[sp,0x706ab0]);
    assert.deepEqual(resume(ret),[sp+4,next]);
    assert.equal(get(a+0x14c),0x3f800000);
    write(vt+0x78,0x741881);
    assert.deepEqual(resume(ret),[sp+4,ret]);
  }
  write(cell+12,0);scene.present();
  assert.equal(scene.active(),false);
  for (const [p,method] of slots) assert.equal(get(p),method===0x741880?0x741881:method);
});

test('a pooled pass releases one stage only with a safe texture reference and two free slots',()=>{
  const pass=0x21000,table=0x27000,stage=0x28000,desc=0x29000,texture=0x2a000,stages=0x2b000,passes=0x2c000;
  for (const [bad,value] of [[0,0],[texture+4,1],[stage+20,a],[stage+92,2],[pass+56,b],
                             [0x9eb07c,1],[stages+8,2],[passes+16,pass]]) {
    const {cpu,scene,write,get,rt,shader,slots,slot}=shaderFixture();
    write(shader+76,0x10001);write(pass+32,0xa36078);
    write(pass+36,table);write(pass+40,0x10008);write(pass+44,0x10001);
    write(table,stage);write(stage+12,desc);write(stage+4,texture);write(texture+4,3);
    write(0x9eb07c,0xc001a0);write(stage+92,1);rt.guest[stage+91]=1;
    rt.guest.fill(1,desc,desc+184);
    write(0xae70fc,stages);write(0xae69dc,passes);
    for (const pool of [stages,passes]) {
      write(pool,pool+16);write(pool+4,2);write(pool+8,1);
    }
    if (bad) write(bad,value);
    const refs=get(texture+4),pc=get(slot);
    cpu[1]=shader;cpu[4]=sp;cpu[8]=pc;
    assert.ok(scene.resume({reason:'unmapped',pc}));
    if (bad) {
      assert.deepEqual([cpu[8],cpu[4],get(pass+96),get(texture+4),get(slots)],[0x6df840,sp,2,refs,pass]);
      assert.deepEqual([get(stages+20),get(passes+20),get(table),get(desc+44)],[0,0,stage,0x1010101]);
      continue;
    }
    assert.deepEqual([cpu[8],cpu[4],get(pass+96),get(texture+4),get(slots)],[0x6d1f9b,sp+4,0,2,0]);
    assert.deepEqual([get(stages+20),get(passes+20),get(table),get(desc+44)],[stage,pass,0,0]);
    assert.deepEqual([get(stage+92),get(stage+4),get(pass+40),get(pass+44),get(shader+76)],[0,0,8,65536,65536]);
    assert.deepEqual([rt.guest[stage+91],rt.guest[desc+180],rt.guest[desc+181],rt.guest[pass+93]],[1,0,1,1]);
  }
});

test('constant sorting hooks restore only the prison slots they own',()=>{
  const {scene,write,get,cpu}=fixture();
  const slot=0xa5d748,method=0x9343f0;
  write(slot,method);write(0xa5d818,method);write(0xa5e1a8,0x410000);
  scene.present();
  assert.equal(get(slot),0x400190);
  assert.equal(get(0xa5e1a8),0x410000);
  cpu[1]=a;cpu[4]=sp;cpu[8]=get(slot);
  assert.ok(scene.resume({reason:'unmapped',pc:cpu[8]}));
  assert.deepEqual([cpu[4],cpu[8]],[sp,method]);
  write(0xa5d818,0x420000);write(cell+12,0);
  scene.present();
  assert.equal(get(slot),method);
  assert.equal(get(0xa5d818),0x420000);
});

test('interleaved NPC shadows reuse only this frame’s projection for the matching light',()=>{
  const {scene,draw,packet,packets}=fixture();
  packet.vs.result.reflection.floatRegionBytes=384;
  const lights=[light,light+4,light+8];
  for (let frame=1;frame<=5;frame++) {
    scene.present();
    const maps=lights.map(()=>({}));
    for (const [i,l] of lights.entries()) {
      packet.clipPlanes=new Float32Array(24).fill(frame+i);
      packet.images=[{image:{texture:maps[i]}}];
      packet.constants.vs.F[128]=frame+i;
      packet.constants.ps.F[96]=frame+10+i;
      assert.equal(draw(a,374,[l]),false);
    }
    for (const i of [1,0,2]) {
      assert.equal(draw(b,374,[lights[i]]),frame>=4);
      if (frame<4) continue;
      const p=packets.at(-1);
      assert.equal(p.images[0].image.texture,maps[i]);
      assert.deepEqual([p.clipPlanes[0],p.constants.vs.F[128],p.constants.ps.F[96]],
        [frame+i,frame+i,frame+10+i]);
    }
  }
  scene.present();
  draw(a,374,[light]);
  assert.equal(draw(b,374,[light+4]),false);
});

for (const scale of [1,0.5]) test(`rigid shadow receivers follow a moving light at scale ${scale}`,()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  const put=(p,data)=>new Float32Array(rt.guest.buffer,p,data.length).set(data);
  const identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],lamp=0x1a000;
  put(renderer+0x980,[...identity,2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0]);
  put(b+0x14c,[1,0,0,0,1,0,0,0,1,10,20,30,scale]);
  put(light+16,identity);
  write(light+0x100,lamp);put(lamp+0x170,[15,26,37]);
  packet.vs.result.reflection.floatRegionBytes=384;
  packet.clipPlanes=new Float32Array(24);
  packet.images=[{image:{texture:{}}}];
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2*scale,0,0,20,0,3*scale,0,60,0,0,4*scale,115,0,0,scale,30]);
  v.set([scale,0,0,10,0,scale,0,20,0,0,scale,30,0,0,0,1],32);
  v.set([5,6,7,100],64);
  for (let i=0;i<3;i++) {
    scene.present();draw(a,374,[light]);
    assert.equal(draw(b,374,[light]),false);
  }
  put(lamp+0x170,[11,22,33]);put(light+16+48,[2,3,4]);
  v[67]=101;
  scene.present();draw(a,374,[light]);
  assert.equal(draw(b,374,[light]),true);
  const values=new Float32Array(packets.at(-1).constants.vs.F.buffer);
  assert.deepEqual([...values.slice(32,48)],[scale,0,0,12,0,scale,0,23,0,0,scale,34,0,0,0,1]);
  assert.deepEqual([...values.slice(64,68)],[1,2,3,101]);
  put(b+0x17c,[scale*0.5]);
  scene.present();draw(a,374,[light]);
  assert.equal(draw(b,374,[light]),false);
  put(b+0x17c,[scale]);
  rt.guest[light+0xf5]=1;
  scene.present();draw(a,374,[light]);
  assert.equal(draw(b,374,[light]),false);
});

for (const pass of [101,127,152,178,204]) test(`unequal skin partitions on pass ${pass} keep draw counts and current shadow bindings`,()=>{
  const lights=pass===101?[1,light,2]:pass===127 || pass===178?[1]:[1,light];
  const {scene,write,draw,packet,packets}=fixture();
  write(a+0x20c,0x31000);write(b+0x20c,0x32000);
  packet.vs.result.reflection.floatRegionBytes=4096;
  packet.primitives=9;
  const second={...packet,primitives:5,vertices:{buffer:{}},indices:{buffer:{}},
    constants:structuredClone(packet.constants)};
  for (let i=1;i<=5;i++) {
    scene.present();
    packet.clipPlanes=second.clipPlanes=undefined;
    packet.images=second.images=[];
    packet.constants.vs.F[672]=i;
    second.constants.vs.F[672]=i+10;
    second.primitives=i===5?6:5;
    draw(b,pass,lights,second);
    second.primitives=5;
    assert.equal(draw(b,263,[],second),i===4);
    packet.images=second.images=[{image:{texture:{}}}];
    packet.clipPlanes=second.clipPlanes=new Float32Array(24).fill(i);
    draw(a,375,[light]);
    assert.equal(draw(b,375,[light],second),i===4);
    if (i===4) {
      const pair=packets.slice(-2);
      assert.deepEqual(pair.map(p=>[p.primitives,p.constants.vs.F[672]]),[[9,i],[5,i+10]]);
      for (const p of pair) {
        assert.equal(p.images,packet.images);
        assert.equal(p.clipPlanes,packet.clipPlanes);
      }
    }
  }
});

for (const source of [374,375]) test(`skinned receivers keep the current wrapped face and pose with shadow source ${source}`,()=>{
  const retained={buffer:{},offset:352},copies=[];
  const {scene,write,draw,packet,packets,target,rt}=fixture(bytes=>{
    copies.push(bytes.slice());
    return retained;
  });
  const data=0x25000,instance=0x31000,info=0x32000,root=0x33000,node=0x34000;
  const f=new Float32Array(rt.guest.buffer);
  const identity=[1,0,0,0,1,0,0,0,1,0,0,0,1];
  const matrix=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
  if (source===375) write(a+0x20c,0x30000);
  write(b+0x20c,instance);write(b+0x208,data);
  write(data,0xa3f038);write(data+8,4);write(data+44,0x80000001);
  write(instance,0xa2499c);write(instance+8,info);write(instance+16,root);
  write(instance+36,3);write(instance+40,0x35000);
  write(light+0x100,node);
  for (const p of [info+12,root+332,b+332]) f.set(identity,p/4);
  f.set(matrix,light/4+4);
  const {vertices,indices,vs}=packet,values=new Float32Array(packet.constants.vs.F.buffer);
  Object.assign(packet,{stride:88,base:0,offset:0,start:0,indexSize:2,primitives:2,strip:true,
    elements:[[0,0,2,0,0,0],[0,24,4,0,2,0],[0,56,1,0,5,0]]});
  vs.result.reflection.floatRegionBytes=4096;
  vs.result.reflection.inputs=[0,2,5].map(usage=>({usage,usageIndex:0}));
  for (let i=1;i<=5;i++) {
    scene.present();
    f[b/4+92]=i;
    f[node/4+92]=20;
    const vb=new Uint8Array(4*88),ib=new Uint8Array(8);
    vb[0]=i;
    target.beforeMutation(vertices.buffer,true,0,vb);
    target.beforeMutation(indices.buffer,true,0,ib);
    packet.clipPlanes=undefined;
    values[168]=100+i;
    assert.equal(draw(b,105,[1,light,2]),false);
    target.beforeMutation(vertices.buffer,true,0,new Uint8Array(4));
    packet.images=[{s:{index:6},image:{texture:{},layout:{format:114}}}];
    packet.clipPlanes=new Float32Array(24).fill(i);
    values.fill(0);
    vs.result.reflection.floatRegionBytes=source===374?384:4096;
    assert.equal(draw(a,source,[light]),false);
    vs.result.reflection.floatRegionBytes=4096;
    if (i<=3) {
      vb[40]=99;
      target.beforeMutation(vertices.buffer,true,0,vb);
      values.set(matrix,32);values[35]=i;values[64]=20-i;
    }
    if (i===5) write(instance+40,0);
    assert.equal(draw(b,375,[light]),i===4);
    if (i===4) {
      const q=packets.at(-1),v=new Float32Array(q.constants.vs.F.buffer);
      assert.equal(q.vertices,retained);
      assert.equal(q.images[0].image,packet.images[0].image);
      assert.deepEqual([q.offset,v[35],v[64],v[168],q.clipPlanes[0]],[352,4,16,104,4]);
    }
  }
  assert.deepEqual(copies.map(bytes=>bytes[0]),[4]);
});

test('first skin lighting shares flicker only for matching roots and keeps the mesh palette',()=>{
  const {scene,write,draw,packet,packets,rt}=fixture();
  const data=0x23000,info=0x24000,parts=0x25000,root=0x26000,bones=0x27000;
  const part=0x28000,order=0x29000,records=0x30000,bone=0x31000;
  const f=new Float32Array(rt.guest.buffer),values=new Float32Array(packet.constants.vs.F.buffer);
  const pose=[1,0,0,0,1,0,0,0,1,0,0,0,1];
  for (const [obj,instance] of [[a,0x21000],[b,0x22000]]) {
    write(obj+0x208,data);write(obj+0x20c,instance);
    write(instance,0xa2499c);write(instance+8,info);write(instance+12,parts);
    write(instance+16,root);write(instance+20,bones);write(instance+28,1);
    write(instance+36,3);write(instance+40,0x35000);
  }
  write(data,0xa3f038);write(data+44,0x40000001);
  write(info+64,1);write(info+68,records);
  write(parts,0xa417e8);write(parts+8,1);write(parts+12,part);
  write(part,0xa417e4);write(part+4,order);write(part+32,1);write(bones,bone);
  for (const p of [info+12,records,root+332,bone+332]) f.set(pose,p/4);
  packet.vs.result.reflection.floatRegionBytes=4096;
  const lights=[1,light,light+4];
  for (let i=1;i<=5;i++) {
    scene.present();
    f[bone/4+92]=i;
    values.set([1,0,0,i,0,1,0,0,0,0,1,0],168);
    values[80]=i+10;
    packet.constants.ps.F[48]=i+20;
    assert.equal(draw(a,101,lights),false);
    if (i===5) write(0x22000+16,root+4);
    assert.equal(draw(b,101,lights),i===4);
    if (i===4) {
      const {vs,ps}=packets.at(-1).constants,v=new Float32Array(vs.F.buffer);
      assert.deepEqual([v[171],v[80],ps.F[48]],[4,14,24]);
    }
  }
});

test('shadow generation requires the depth pass call site and a live target for each light',()=>{
  const {scene,write,draw,packet,packets,rt}=fixture();
  const data=0x23000,f=new Float32Array(rt.guest.buffer);
  write(data+44,1);
  write(sp+104,0x85be69);
  const matrix=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
  f.set([...matrix,...matrix],(renderer+0x980)/4);
  for (const obj of [a,b]) {
    write(obj+0x208,data);
    f.set([1,0,0,0,1,0,0,0,1,0,0,0,1],obj/4+83);
  }
  packet.vs.result.reflection.floatRegionBytes=272;
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([...matrix,...matrix.slice(0,12)]);
  for (let i=1;i<=6;i++) {
    scene.present();
    packet.color={texture:{},width:1024,height:1024,format:114};
    packet.constants.ps.F[8]=i;
    if (i===6) write(sp+104,0x85c40f);
    assert.equal(draw(a,6,[i===5?light+4:light]),false);
    assert.equal(draw(b,6,[light]),i===4);
    if (i===4) {
      assert.equal(packets.at(-1).color,packet.color);
      assert.equal(packets.at(-1).constants.ps.F[8],i);
    }
  }
});

for (const pass of [101,139,141,204]) test(`independent skin roots recompute camera, point lights and bones on pass ${pass}`,()=>{
  const {scene,write,draw,packet,packets,rt}=fixture();
  const outside=pass===139 || pass===141;
  if (outside) {
    write(cell+12,0x2864f);
    write(cell+0x24,0);
  }
  const data=0x23000,info=0x24000,parts=0x25000,root=0x26000,bones=0x27000;
  const part=0x28000,order=0x29000,records=0x30000,bone=0x31000,other=0x32000;
  const f=new Float32Array(rt.guest.buffer),values=new Float32Array(packet.constants.vs.F.buffer);
  const pose=[1,0,0,0,1,0,0,0,1,0,0,0,1];
  for (const [obj,instance,parent] of [[a,0x21000,root],[b,0x22000,other]]) {
    write(obj+0x208,data);write(obj+0x20c,instance);
    write(instance,0xa2499c);write(instance+8,info);write(instance+12,parts);
    write(instance+16,parent);write(instance+20,bones);write(instance+28,1);
    write(instance+36,3);write(instance+40,0x35000);
  }
  write(data,0xa3f038);write(data+44,0x40000001);
  write(info+64,1);write(info+68,records);
  write(parts,0xa417e8);write(parts+8,1);write(parts+12,part);
  write(part,0xa417e4);write(part+4,order);write(part+32,1);write(bones,bone);
  for (const p of [info+12,records,a+332,b+332,root+332,other+332,bone+332]) f.set(pose,p/4);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,
         1,0,0,0,0,1,0,0,0,0,1,1,0,0,0,0],(renderer+0x980)/4);
  f[0xb523a0/4]=1;
  write(light+256,0x33000);write(light+260,0x34000);
  f[0x33000/4+92]=20;f[0x34000/4+92]=30;
  packet.vs.result.reflection.floatRegionBytes=4096;
  const lights=outside?[1]:pass===101?[1,light,light+4]:[1,light];
  for (let i=1;i<=6;i++) {
    scene.present();
    f[b/4+92]=i;f[bone/4+92]=i;
    values.fill(0);
    values[80]=i+10;
    packet.constants.ps.F[48]=i+20;
    assert.equal(draw(a,pass,lights),false);
    values.set([1,0,0,i,0,1,0,0,0,0,1,0,0,0,1,0],4);
    values[52]=-1;values[68]=20-i;values[72]=pass===101?30-i:0;values[100]=-i;
    values.set([1,0,0,i,0,1,0,0,0,0,1,0],168);
    if (outside && i===4) f.set([0,3,-4],0xb523a0/4);
    if (i===5) f.fill(0,0xb523a0/4,0xb523a0/4+3);
    if (i===6) {
      f[0xb523a0/4]=1;
      write(0x22000+16,0);
    }
    assert.equal(draw(b,pass,lights),i===4);
    if (i===4) {
      const {vs,ps}=packets.at(-1).constants,v=new Float32Array(vs.F.buffer);
      if (outside) {
        assert.deepEqual([...v.slice(52,55)],[0,Math.fround(-0.6),Math.fround(0.8)]);
        assert.deepEqual([v[7],v[100],v[171]],[4,-4,4]);
      } else assert.deepEqual([v[7],v[52],v[68],v[72],v[80],v[100],v[171],ps.F[48]],[4,-1,16,pass===101?26:0,14,-4,4,24]);
    }
  }
});

test('scaled equipment uses the current inverse scale for lights and eye and rejects a scale change',()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  const put=(p,data)=>new Float32Array(rt.guest.buffer,p,data.length).set(data);
  const lamp=0x1a000;
  put(renderer+0x980,[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0]);
  put(b+0x14c,[1,0,0,0,1,0,0,0,1,10,20,30,0.5]);
  write(light+0x100,lamp);put(lamp+0x170,[15,26,37]);
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([1,0,0,20,0,1.5,0,60,0,0,2,115,0,0,0.5,30]);
  v.set([-20,-40,-60],100);
  v.set([10,12,14,200],64);
  for (let i=0;i<3;i++) {
    scene.present();draw(a,291,[light]);
    assert.equal(draw(b,291,[light]),false);
  }
  put(0xb52450,[4,5,6]);put(lamp+0x170,[11,22,33]);
  scene.present();draw(a,291,[light]);
  assert.equal(draw(b,291,[light]),true);
  const values=new Float32Array(packets.at(-1).constants.vs.F.buffer);
  assert.deepEqual([...values.slice(100,103)],[-12,-30,-48]);
  assert.deepEqual([...values.slice(64,68)],[2,4,6,200]);
  put(b+0x17c,[0.75]);
  scene.present();draw(a,291,[light]);
  assert.equal(draw(b,291,[light]),false);
});

test('masked receivers preserve their diffuse image and use the live shadow texture and clip planes',()=>{
  const {scene,draw,packet,packets,write,rt,target}=fixture();
  const data=0x25000,lamp=0x1a000;
  const put=(p,data)=>new Float32Array(rt.guest.buffer,p,data.length).set(data);
  const identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
  put(renderer+0x980,[...identity,2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0]);
  put(b+0x14c,[1,0,0,0,1,0,0,0,1,10,20,30,1]);
  put(light+16,identity);
  write(light+0x100,lamp);put(lamp+0x170,[15,26,37]);
  write(b+0x208,data);write(data,0xa3e8d8);write(data+8,4);write(data+44,0x80000001);
  const {vertices,indices,vs,ps}=packet;
  const diffuse={image:{texture:{}},s:{index:0}},masked={result:{reflection:{}}};
  const v=new Float32Array(packet.constants.vs.F.buffer);
  v.set([2,0,0,20,0,3,0,60,0,0,4,115,0,0,1,30]);
  v.set([1,0,0,10,0,1,0,20,0,0,1,30,0,0,0,1],32);
  v.set([5,6,7,100],64);
  Object.assign(packet,{stride:72,offset:0,start:0,indexSize:2,primitives:2,strip:true,
    elements:[[0,0,2,0,0,0],[0,40,1,0,5,0]]});
  vs.result.reflection.inputs=[{usage:0,usageIndex:0},{usage:5,usageIndex:0}];
  const upload=(base=0)=>{
    packet.base=base;
    target.beforeMutation(vertices.buffer,true,base*72,new Uint8Array(4*72));
    target.beforeMutation(indices.buffer,true,0,new Uint8Array(8));
  };
  for (let i=0;i<5;i++) {
    scene.present();
    packet.base=0;packet.clipPlanes=undefined;packet.ps=ps;packet.images=[];
    vs.result.reflection.floatRegionBytes=304;
    upload();draw(b,96,[1,2,3]);
    const map={s:{index:6},image:{texture:{},layout:{format:i===4?113:114}}};
    packet.clipPlanes=new Float32Array(24).fill(i);
    packet.images=[map];
    vs.result.reflection.floatRegionBytes=384;
    packet.vertices={buffer:{}};packet.indices={buffer:{}};
    assert.equal(draw(a,374,[light]),false);
    Object.assign(packet,{vertices,indices,ps:masked,images:[diffuse,map]});
    if (i<3) upload(4);
    assert.equal(draw(b,374,[light]),i===3);
    if (i===3) {
      const q=packets.at(-1);
      assert.equal(q.images[0],diffuse);
      assert.equal(q.images[1],map);
      assert.equal(q.clipPlanes[0],i);
    }
  }
});

for (const pass of [232,234]) test(`pass ${pass} transforms a live empty second slot only after validating its color`,()=>{
  for (const black of [true,false]) {
    const {scene,draw,packet,packets,write,rt}=fixture();
    const put=(p,data)=>new Float32Array(rt.guest.buffer,p,data.length).set(data);
    const lamp=0x1a000;
    put(renderer+0x980,[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 2,0,0,0,0,3,0,0,0,0,4,1,0,0,-5,0]);
    put(b+0x14c,[1,0,0,0,1,0,0,0,1,10,20,30,1]);
    write(light+0x100,lamp);put(lamp+0x170,[15,26,37]);
    put(0xb52330,[11,22,33]);
    const v=new Float32Array(packet.constants.vs.F.buffer);
    v.set([2,0,0,20,0,3,0,60,0,0,4,115,0,0,1,30]);
    v.set([-10,-20,-30],100);
    v.set([5,6,7,200,1,2,3,0.001],64);
    new Float32Array(packet.constants.ps.F.buffer).set([black?0:1,0,0,1],12);
    for (let i=0;i<4;i++) {
      scene.present();
      packet.vs.result.reflection.floatRegionBytes=416;
      draw(a,291,[light]);
      packet.vs.result.reflection.floatRegionBytes=pass===232?288:416;
      if (i===3) put(0xb52330,[19,28,37]);
      assert.equal(draw(b,pass,[light,0]),black && i===3);
    }
    if (black) {
      const actual=new Float32Array(packets.at(-1).constants.vs.F.buffer);
      assert.deepEqual([...actual.slice(68,72)],[9,8,7,Math.fround(0.001)]);
    }
  }
});

test('extra skin lights follow both moving lamps and publish current colors to later passes',()=>{
  for (const pass of [235,236]) {
    const {scene,rt,write,draw,packet,packets}=fixture();
    const instance=0x31000,info=0x32000,root=0x33000,lamp=0x34000,other=light+1024;
    const f=new Float32Array(rt.guest.buffer);
    write(b+0x20c,instance);
    write(instance,0xa2499c);write(instance+8,info);write(instance+16,root);
    write(instance+36,3);write(instance+40,0x35000);
    for (const p of [info+12,root+332,b+332]) f.set([1,0,0,0,1,0,0,0,1,0,0,0,1],p/4);
    for (const j of [0,1]) {
      write(light+1024*j+0x100,lamp+1024*j);write(lamp+1024*j,0x9fef54);
    }
    const second=pass===236 && {...packet,vertices:{buffer:{}},indices:{buffer:{}},constants:structuredClone(packet.constants)};
    const parts=second?[packet,second]:[packet];
    for (let i=1;i<=6;i++) {
      scene.present();
      packet.vs.result.reflection.floatRegionBytes=304;
      const ps=packet.constants.ps.F;
      ps.fill(0);ps[48]=i;ps[64]=i+1;
      if (i!==6) draw(a,96,[1,light,other]);
      packet.vs.result.reflection.floatRegionBytes=4096;
      for (const [j,p] of parts.entries()) {
        p.constants.vs.F.fill(0);p.constants.vs.F[672]=i+10+j;
        p.constants.ps.F.fill(0);
      }
      draw(b,105,[1,2,3],second);
      for (const j of [0,1]) {
        const k=lamp/4+j*256;
        f[k+92]=i+j;f[k+167]=20+i+j;
        for (const p of parts) {
          const values=new Float32Array(p.constants.vs.F.buffer);
          p.constants.vs.F[672]=0;
          if (i<=3) {
            values[64+j*4]=i+j;values[67+j*4]=20+i+j;
            p.constants.ps.F[32+j*16]=i+j;
          }
        }
      }
      const hit=i>=4 && i<6;
      assert.equal(draw(b,pass,[light,other],second),hit);
      if (!hit && i===6) break;
      if (hit) for (const [j,p] of packets.slice(-parts.length).entries()) {
        const v=new Float32Array(p.constants.vs.F.buffer);
        assert.deepEqual([v[64],v[67],v[68],v[71],p.constants.vs.F[672]],[i,20+i,i+1,21+i,10+i+j]);
        assert.deepEqual([p.constants.ps.F[32],p.constants.ps.F[48]],[i,i+1]);
      }
      assert.equal(draw(b,294,[light],second),hit);
      if (hit) assert.equal(packets.at(-1).constants.ps.F[32],i);
    }
    assert.equal(scene.stats().extraLights,2);
  }
});

test('transform buckets still distinguish scales and find an earlier match after a collision',()=>{
  const {scene,write,draw,packet,packets}=fixture();
  write(c+0x14c+48,0x40000000);
  for (let i=1;i<=5;i++) {
    scene.present();
    packet.constants.vs.F[0]=i;
    draw(a,98,[1,2,light]);
    packet.constants.vs.F[0]=50;
    draw(c,98,[1,3,4]);
    packet.constants.vs.F[0]=0;
    assert.equal(draw(b,293,[light]),i>=4);
    if (i>=4) assert.equal(packets.at(-1).constants.vs.F[0],i);
  }
});

test('city unload calls both original frees and the live reference import on their guest stacks',()=>{
  for (const caller of [0x896333,0x8964c3]) for (const deleting of [0,1])
    for (const [ptr,size] of [[0,3],[b,0],[b,3],[b,0x8000]]) {
      const {scene,write,get,cpu}=fixture();
      write(0x9eb07c,0xc001a0);
      write(a,0xa5ba44);
      write(a+8,ptr);write(a+12,size);
      write(sp,caller);write(sp+4,deleting);
      cpu[1]=a;cpu[6]=c;cpu[4]=sp;
      function resume(pc) {
        cpu[8]=pc;
        assert.ok(scene.resume({reason:'unmapped',pc}));
      }
      function returned(target,arg,ret,pop) {
        assert.equal(cpu[8],target);
        assert.equal(cpu[6],a);
        assert.equal(get(cpu[4]),ret);
        assert.equal(get(cpu[4]+4),arg);
        cpu[4]+=4+pop;
        resume(ret);
      }
      resume(0x8961b0);
      if (ptr && size) returned(0x401ec0,b,0x89612d,0);
      assert.equal(get(a),0x9fba10);
      returned(0xc001a0,0xb493c8,0x896141,4);
      if (deleting) returned(0x401ec0,a,0x8961c5,0);
      assert.equal(cpu[8],caller);
      assert.equal(cpu[6],c);
      assert.equal(cpu[0],a);
      assert.equal(cpu[4],sp+8);
    }
});

test('city foliage shares live wind and recomputes the twice-normalized pixel light for each mesh',()=>{
  const {scene,draw,packet,packets,write,rt}=fixture();
  write(cell+0x24,0);write(cell+12,0x1bd1f);
  const f=new Float32Array(rt.guest.buffer);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 1,0,0,0,0,1,0,0,0,0,1,1,0,0,0,0],(renderer+0x980)/4);
  const r=Math.fround(-0.8205587863922119),s=Math.fround(-0.5715621709823608),scale=Math.fround(1.1);
  f.set([1,0,0,0,1,0,0,0,1,0,0,0,1],(a+0x14c)/4);
  f.set([r,s,0,-s,r,0,0,0,1,0,0,0,scale],(b+0x14c)/4);
  const v=new Float32Array(packet.constants.vs.F.buffer),p=new Float32Array(packet.constants.ps.F.buffer);
  packet.primitives=83;
  packet.alphaTest={func:5,reference:100};
  packet.images=Array.from({length:4},()=>({image:{texture:{}}}));
  function setupFrame(dir) {
    scene.present();
    f.set(dir,0xb523a0/4);
    packet.vs.result.reflection.floatRegionBytes=544;
    draw(c,132,[light]);
    packet.vs.result.reflection.floatRegionBytes=432;
    f.set([0.001,0,0],0xb523a0/4);
    v.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0]);
    let d=dir.map(x=>-x);
    for (let i=0;i<2;i++) {
      const inv=1/Math.sqrt(d[0]**2+d[1]**2+d[2]**2);
      d=d.map(x=>Math.fround(x*inv));
    }
    p.set(d,40);
    draw(a,322,[light]);
  }
  for (let i=0;i<3;i++) {
    setupFrame([0,0,1]);
    v.set([r*scale,s*scale,0,0,-s*scale,r*scale,0,0,0,0,scale,0,0,0,scale,0]);
    assert.equal(draw(b,322,[light]),false);
  }
  v[104]=0.375;
  const dir=[-0.9492724537849426,0.07626649737358093,-0.30506598949432373];
  setupFrame(dir);
  assert.equal(draw(b,322,[light]),true);
  const {vs,ps}=packets.at(-1).constants;
  assert.equal(new Float32Array(vs.F.buffer)[104],0.375);
  assert.deepEqual([...new Float32Array(ps.F.buffer).slice(40,43)],
    [-0.8225248456001282,-0.47998708486557007,0.30506595969200134]);
  scene.present();
  assert.equal(draw(b,322,[light]),false);
});

test('city point specular uses unattenuated c3 and the current object fade, never preceding c2',()=>{
  const {scene,draw,packet,write,rt,packets}=fixture();
  const link=0x1a000,state=0x1b000,shader=0x1c000,point=0x1d000;
  write(cell+0x24,0);write(cell+12,0x1bd1f);
  write(b+0x184,link);write(link+8,shader);
  write(b+0x200,state);write(state+24,shader);
  write(shader,0xa5a3c0);write(0xa5a40c,0x8a6780);write(0xa5a414,0x7a3c10);
  const f=new Float32Array(rt.guest.buffer),v=new Float32Array(packet.constants.vs.F.buffer);
  const ps=new Float32Array(packet.constants.ps.F.buffer);
  f.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1, 1,0,0,0,0,1,0,0,0,0,1,1,0,0,0,0],(renderer+0x980)/4);
  for (const obj of [a,b]) f.set([1,0,0,0,1,0,0,0,1,0,0,0,1],(obj+0x14c)/4);
  v.set([1,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0]);
  function render(fade,source=true) {
    scene.present();
    f[(shader+0x280)/4]=fade;
    packet.vs.result.reflection.floatRegionBytes=544;
    ps.set([1,0.5,0.125,0.75],12);
    if (source) draw(a,159,[light,point]);
    packet.vs.result.reflection.floatRegionBytes=416;
    ps.set([0.125,0.0625,0.015625,0.75],8);
    draw(a,291,[point]);
    ps.set([fade,fade*0.5,fade*0.125,0.75],8);
    return draw(b,291,[point]);
  }
  for (let i=0;i<3;i++) assert.equal(render(1),false);
  assert.equal(render(0.5),true);
  assert.deepEqual([...new Float32Array(packets.at(-1).constants.ps.F.buffer,32,4)],[0.5,0.25,0.0625,0.75]);
  assert.equal(render(0.5,false),false);
});
