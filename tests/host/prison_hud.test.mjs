import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonHud} from '../../web/host/prison_hud.mjs';

test('only stable HUD tiles with live resources and current camera can replay',()=>{
  const mem=new Uint32Array(0x20000/4),write=(p,v)=>mem[p/4]=v;
  const sp=0x10000,a=0x11000,b=0x12000,data=0x13000,props=0x14000,mat=0x15000;
  const tex=0x16000,maps=0x17000,uv=0x18000,vertices=0x19000,indices=0x1a000;
  const draws=[],hud=prisonHud({mem,get:p=>mem[p/4],valid:(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength,
    draw:p=>{draws.push(p);return 0;}});
  write(sp,0x72c138);write(sp+16,0x85a476);write(sp+52,0x85c7db);
  for (const obj of [a,b]) {
    write(obj,0xa3e100);write(obj+0x208,data);write(obj+0x200,props);
  }
  write(data,0xa3f038);write(data+8,4);write(data+28,vertices);write(data+40,uv);
  write(data+44,0x80000001);write(data+68,6);write(data+72,indices);
  write(props,0xa4204c);write(props+16,mat);write(props+32,tex);
  write(mat,0xa3ae20);write(tex,0xa3a690);write(tex+264,maps);write(maps,maps+8);
  const p={vertices:{buffer:{}},indices:{buffer:{}},image:{texture:{}},depth:true,primitives:2,
    indexSize:2,base:4,blend:{src:5,dst:6},cull:2,compare:4,mask:7,
    viewport:[0,0,1024,768],world:[1],diffuse:[1],view:[1],projection:[1]};
  function frame(hit) {
    hud.present();
    assert.equal(hud.prepare(sp,a),false);
    hud.record({...p,base:0});
    assert.equal(hud.prepare(sp,b),hit);
    if (!hit) hud.record(p);
  }
  frame(false);
  p.view=[2];p.projection=[3];
  frame(true);
  assert.deepEqual([draws[0].view,draws[0].projection],[[2],[3]]);
  assert.equal(hud.mutate(p.vertices.buffer,160,new Uint8Array(4)),false);
  frame(true);
  assert.equal(hud.mutate(p.vertices.buffer,156,new Uint8Array(4)),true);
  frame(false);
  for (const ptr of [b+0x14c,mat+308,maps+12,vertices+4,uv,indices]) {
    write(ptr,1);frame(false);frame(true);
  }
  hud.mutate(p.image.texture);
  frame(false);
  hud.clear();frame(false);
  write(sp+52,0);frame(false);
});
