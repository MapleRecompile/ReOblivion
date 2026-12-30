import test from 'node:test';
import assert from 'node:assert/strict';
import {characterDraws} from '../../web/host/character_draws.mjs';

const renderer=0x10000,list=0x11000,player=0x12000,cell=0x13000,sp=0x14000;
const a=0x16000,b=0x17000,c=0x18000,light=0x19000;
const slot=0xa36bf0+0x164,method=0x6cdf80,marker=0x400160;
function fixture() {
  const guest=new Uint8Array(0xc00000),view=new DataView(guest.buffer);
  const cpu=new Uint32Array(guest.buffer,0,9);
  const write=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
  write(0xabee6c,list);write(0xabee72,64);write(list+12,0x15000);
  write(0xad51d4,player);write(player+64,cell);write(cell+12,0x1fbb9);
  write(0xab3104,1024);write(0xab3108,768);write(0xad94e4,1);
  write(0xae8000,renderer);write(renderer,0xa36bf0);write(slot,method);write(slot-4,method);
  write(sp+16,0x8581b8);write(sp+40,0x85a21b);write(sp+104,0x85c40f);
  const packets=[],target={drawProgrammable(p){packets.push(p);return 0;}};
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
    packet.ps.result.reflection.floatRegionBytes=({98:80,105:80,260:16,374:112})[pass]??128;
    write(0xb4f1a8,item);write(0xb4f174,pass);
    write(sp,get(obj+0x20c)?0x72c138:0x7316b8);write(sp+4,obj);write(sp+108,pass);
    cpu[1]=renderer;cpu[4]=sp;cpu[8]=marker;
    assert.ok(scene.resume({reason:'unmapped',pc:marker}));
    if (cpu[8]===method) {
      assert.equal(cpu[4],sp);
      target.drawProgrammable(packet);
      if (multi) target.drawProgrammable(packet);
      return false;
    }
    assert.equal(cpu[8],get(sp));assert.equal(cpu[4],sp+8);
    return true;
  }
  return {scene,rt,write,get,draw,packets,packet,target,setup};
}

test('the prison hook requires live gameplay in the opening cell and restores both slots',()=>{
  const {scene,write,get}=fixture();
  for (const [p,v] of [[cell+12,1],[list+40,1],[list+140,1],[list+12,0],[0xab3104,800],[0xad94e4,0]]) {
    const old=get(p);
    scene.present();
    assert.equal(get(slot),marker);
    write(p,v);scene.present();
    assert.equal(get(slot),method);assert.equal(get(slot-4),method);
    write(p,old);
  }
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
  rt.receiveInput({type:'keydown',code:'KeyW'});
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

test('switching out of the cell drops old bindings even if the same addresses return',()=>{
  const {scene,draw,packet,write,get,target}=fixture();
  packet.vs.result.reflection.floatRegionBytes=64;
  for (let i=0;i<4;i++) {
    scene.present();draw(a,260);
    assert.equal(draw(b,260),i===3);
  }
  write(cell+12,0x1fbba);scene.present();
  assert.equal(get(slot),method);
  assert.equal(target.beforeMutation,undefined);
  write(cell+12,0x1fbb9);scene.present();
  draw(a,260);
  assert.equal(draw(b,260),false);
});
