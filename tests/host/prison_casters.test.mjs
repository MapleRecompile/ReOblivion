import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonCasters} from '../../web/host/prison_casters.mjs';
import {prisonSkin} from '../../web/host/prison_skin.mjs';

const identity=[1,0,0,0,1,0,0,0,1,0,0,0,1];
const matrix=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
const origin=0xae8004/4,renderer=0x10000,data=0x12000,pos=0x13000,uv=0x14000,index=0x15000;
function fixture() {
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const get=p=>mem[p/4],valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const put=(p,v)=>{mem[p/4]=v;};
  const skin=prisonSkin({get,valid,mem});
  put(0xae8000,renderer);
  f.set([...matrix,...matrix],(renderer+0x980)/4);
  const packets=[];
  const casters=prisonCasters({get,valid,mem,skin,
    retain:bytes=>({buffer:bytes.slice(),offset:144}),draw:p=>{packets.push(p);return 0;}});
  function row(pass) {
    const values=new Float32Array(1024);
    values.set([...matrix,...matrix.slice(0,12)],pass===8?4:0);
    const packet={vertices:{buffer:{}},indices:{buffer:{}},strip:true,indexSize:2,
      primitives:2,base:0,offset:0,stride:72,start:0,color:{},constants:{ps:{F:new Uint8Array(16)}},
      vs:{result:{reflection:{inputs:[{usage:0,usageIndex:0},{usage:5,usageIndex:0}]}}},
      elements:[[0,0,2,0,0,0],[0,40,1,0,5,0]]};
    return {values,packet,pass,draws:1,skinned:pass===8,data,lights:[1],
      group:{transform:Float32Array.from(identity)}};
  }
  return {mem,f,put,packets,casters,skin,row};
}

test('skin light direction preserves signed zeros through the normal transform',()=>{
  const {skin,f}=fixture(),out=new Float32Array(3);
  assert.ok(skin.prepare(identity));
  f.set([1,0,0],0xb523a0/4);
  assert.ok(skin.sun(out,0));
  assert.deepEqual([...out],[-1,-0,-0]);
  f.set([1,-0,-0],0xb523a0/4);
  assert.ok(skin.sun(out,0));
  assert.deepEqual([...out],[-1,0,0]);
  f.set([0,3,-4],0xb523a0/4);
  assert.ok(skin.sun(out,0));
  assert.deepEqual([...out],[0,Math.fround(-0.6),Math.fround(0.8)]);
  f.fill(0,0xb523a0/4,0xb523a0/4+3);
  assert.equal(skin.sun(out,0),false);
});

test('shadow strips read live positions, UVs, camera, target and fade, and reject changed indices',()=>{
  const {mem,f,put,packets,casters,row}=fixture();
  put(data,0xa3e8d8);put(data+8,4);put(data+28,pos);put(data+40,uv);put(data+44,0x80000001);
  put(data+64,2);put(data+68,1);put(data+76,index);
  const indices=new Uint16Array(mem.buffer,index,4);
  indices.set([0,1,2,3]);
  const face=row(7),source=row(6),p=face.packet;
  face.dynamic=true;
  const bytes=new Uint8Array(indices.buffer,index,8).slice();
  const uploads=new Map([[p.vertices.buffer,{offset:0,bytes:new Uint8Array(4*72)}],
    [p.indices.buffer,{offset:0,bytes}]]);
  casters.record(face,p,uploads);
  casters.reset();
  assert.equal(casters.replay(face),false);
  source.packet.constants.ps.F[8]=17;
  casters.record(source,source.packet,uploads);
  put(data+44,0x80010001);
  f[origin]=3;f[pos/4]=8;f[uv/4+3]=0.5;
  source.lights[0]=2;
  assert.equal(casters.replay(face),false);
  source.lights[0]=1;
  indices[1]=4;
  assert.equal(casters.replay(face),false);
  indices[1]=1;
  casters.mutate(p.indices.buffer,0,bytes.slice());
  assert.equal(casters.replay(face),true);
  const q=packets[0],v=new Float32Array(q.vertices.buffer.buffer);
  assert.equal(q.color,source.packet.color);
  assert.deepEqual([q.offset,q.base,v[0],v[9],face.values[3],face.values[19],q.constants.ps.F[8]],
    [144,0,8,0.5,-3,-3,17]);
  assert.equal(mem[data/4+11],0x80000001);
  put(data+44,0x80010001);
  casters.mutate(p.indices.buffer,0,new Uint8Array(8));
  assert.equal(casters.replay(face),false);
  assert.equal(mem[data/4+11],0x80010001);
  assert.equal(packets.length,1);
});

test('a caster uses partition order and each bone’s current camera-relative transform',()=>{
  const {mem,f,put,casters,skin,row}=fixture();
  const instance=0x20000,info=0x21000,parts=0x22000,root=0x23000,bones=0x24000;
  const part=0x25000,order=0x26000,records=0x27000,left=0x28000,right=0x29000;
  mem.set([0xa2499c,1,info,parts,root,bones,0,2,0,3,0x30000],instance/4);
  put(data,0xa3f038);put(data+44,0x40000001);
  put(info+64,2);put(info+68,records);
  put(parts,0xa417e8);put(parts+8,1);put(parts+12,part);
  put(part,0xa417e4);put(part+4,order);put(part+32,2);put(order,1);
  mem.set([left,right],bones/4);
  for (const at of [info+12,records,records+76,root+332,left+332,right+332]) f.set(identity,at/4);
  f[right/4+92]=8;
  const mesh=row(8),source=row(6);
  mesh.skin=instance;
  assert.equal(skin.fill(mesh,true),false);
  mesh.values.set([...matrix.slice(0,12),...matrix.slice(0,12)],168);
  mesh.values[171]=8;
  assert.equal(skin.fill(mesh,true),true);
  casters.record(mesh,mesh.packet);
  casters.reset();
  casters.record(source,source.packet);
  f[origin]=1;f[left/4+92]=5;f[right/4+92]=3;
  assert.equal(casters.replay(mesh),true);
  assert.deepEqual([mesh.values[171],mesh.values[183]],[2,4]);
  put(order,2);
  assert.equal(casters.replay(mesh),false);
  put(order,1);put(parts+8,2);
  assert.equal(casters.replay(mesh),false);
});

test('padded and split palettes follow the live remap and reject topology changes',()=>{
  const {mem,f,put,skin,row}=fixture();
  const instance=0x20000,info=0x21000,parts=0x22000,root=0x23000,bones=0x24000;
  const part=0x25000,order=0x26000,records=0x27000;
  mem.set([0xa2499c,1,info,parts,root,bones,0,1,0,3,0x30000],instance/4);
  put(data,0xa3f038);put(data+44,0x40000001);
  put(info+64,1);put(info+68,records);
  put(parts,0xa417e8);put(parts+8,1);put(parts+12,part);
  for (let i=0;i<36;i++) {
    const bone=0x30000+512*i;
    put(bones+4*i,bone);
    f.set(identity,records/4+19*i);
    f.set(identity,bone/4+83);
    f[bone/4+92]=i;
  }
  put(part,0xa417e4);put(part+4,order);put(part+32,4);
  const mesh=row(8);
  mesh.skin=instance;
  const fill=(v,i,x)=>{
    v.set(matrix.slice(0,12),168+12*i);
    v[171+12*i]=x;
  };
  for (let i=0;i<4;i++) fill(mesh.values,i,0);
  assert.ok(skin.fill(mesh,true));
  f[origin]=4;
  assert.ok(skin.fill(mesh,false));
  assert.equal(mesh.values[207],-4);
  put(part+32,1);
  assert.equal(skin.fill(mesh,false),false);
  f[origin]=0;
  put(instance+28,36);put(info+64,36);put(parts+8,2);
  put(part+32,18);put(part+44,0xa417e4);put(part+48,order+36);put(part+76,18);
  const map=new Uint16Array(mem.buffer,order,36);
  mesh.secondValues=new Float32Array(1024);
  for (let i=0;i<18;i++) {
    fill(mesh.values,i,map[i]=i);
    fill(mesh.secondValues,i,map[i+18]=35-i);
  }
  assert.ok(skin.fill(mesh,true));
  assert.ok(skin.fill(mesh,true,true));
  assert.equal(skin.fill(mesh,false),false);
  mesh.second={};
  f[origin]=5;
  assert.ok(skin.fill(mesh,false));
  assert.ok(skin.fill(mesh,false,true));
  assert.deepEqual([mesh.values[171],mesh.secondValues[171]],[-5,30]);
  map[18]=36;
  assert.equal(skin.fill(mesh,false,true),false);
});

test('skinned depth uploads remap live positions but keep partition weights and bone bytes in order',()=>{
  const {mem,f,put,casters,packets,row}=fixture();
  const instance=0x20000,info=0x21000,parts=0x22000,root=0x23000,bones=0x24000;
  const part=0x25000,order=0x26000,records=0x27000,bone=0x28000;
  const weights=0x29000,map=0x2a000,packed=0x2b000;
  mem.set([0xa2499c,1,info,parts,root,bones,0,1,0,3,0x30000],instance/4);
  put(data,0xa3f038);put(data+8,4);put(data+28,pos);put(data+44,0x80010001);
  put(info+64,1);put(info+68,records);
  mem.set([0xa417e8,0,1,part],parts/4);
  mem.set([0xa417e4,order,weights,map,packed,index,0,2<<16|4,1<<16|1,4],part/4);
  put(bones,bone);
  for (const at of [info+12,records,root+332,bone+332]) f.set(identity,at/4);
  const mesh=row(8),source=row(6),p=mesh.packet;
  mesh.skin=instance;mesh.dynamic=true;
  mesh.values.set(matrix.slice(0,12),168);
  p.stride=88;
  p.elements=[[0,0,2,0,0,0],[0,12,2,0,1,0],[0,24,4,0,2,0]];
  p.vs.result.reflection.inputs=[0,1,2].map(usage=>({usage,usageIndex:0}));
  const indices=new Uint16Array(mem.buffer,index,4);
  indices.set([0,1,2,3]);
  new Uint16Array(mem.buffer,map,4).set([3,1,0,2]);
  const vb=new Uint32Array(4*22);
  vb[0]=mem[pos/4+9]=42;
  vb[3]=mem[weights/4]=12;
  vb[6]=mem[packed/4]=0x03020100;
  const uploads=new Map([[p.vertices.buffer,{offset:0,bytes:new Uint8Array(vb.buffer)}],
    [p.indices.buffer,{offset:0,bytes:new Uint8Array(mem.buffer,index,8).slice()}]]);
  casters.record(mesh,p,uploads);
  casters.record(source,source.packet);
  put(pos+36,55);put(weights+16,17);put(packed+4,0x02010003);
  put(map,4);
  assert.equal(casters.replay(mesh),false);
  assert.equal(mem[data/4+11],0x80010001);
  put(map,1<<16|3);
  assert.equal(casters.replay(mesh),true);
  const q=packets[0],v=new Uint32Array(q.vertices.buffer.buffer);
  assert.deepEqual([q.stride,v.length,v[0],v[10],v[13]],[28,28,55,17,0x02010003]);
  assert.equal(mem[data/4+11],0x80000001);
  indices[0]=1;
  assert.equal(casters.replay(mesh),false);
  indices[0]=0;
  p.vs.result.reflection.inputs.push({usage:10,usageIndex:0});
  casters.record(mesh,p,uploads);
  assert.equal(mesh.ready,false);
});
