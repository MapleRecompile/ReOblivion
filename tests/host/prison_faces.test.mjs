import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonFaces} from '../../web/host/prison_faces.mjs';

const data=0x10000,pos=0x11000,normal=0x12000,uv=0x13000,extra=0x14000;
const desc=0x15000,table=0x16000,ib=0x17000,manager=0x18000,scratch=0x19000;
const tangent=0x20000,bitangent=0x22000;

function fixture() {
  const mem=new Uint32Array(0xc00000/4);
  const get=p=>mem[p>>>2],put=(p,x)=>{mem[p/4]=x;};
  const valid=(p,n)=>p>=65536 && !(p&3) && p<=mem.byteLength-n;
  const faces=prisonFaces({get,valid,mem,retain:bytes=>({buffer:bytes.slice(),offset:72})});
  put(0xae8000,0x23000);put(0x238b0,manager);put(manager,0xa3824c);
  put(manager+64,scratch);put(manager+68,4096);
  put(data,0xa3e8d8);put(data+8,4);
  mem.set([pos,normal,0,uv,0x80000001,0,extra],data/4+7);
  mem.set([2,1,0,ib],data/4+16);
  mem.set([0xa01d6c,1,0,4,2,desc,0,0,table,0x20002],extra/4);
  for (const [i,p] of [tangent,bitangent].entries()) {
    mem.set([2,3,12,48,12,i,0],desc/4+i*7);
    put(table+4*i,p-12);
    mem.set([0xa3f898,48,p],p/4-3);
  }
  new Uint16Array(mem.buffer,ib,4).set([0,1,2,3]);
  const actual=new Uint32Array(72);
  for (let i=0;i<4;i++) {
    for (const [p,k,n] of [[pos,0,3],[normal,3,3],[uv,10,2],[tangent,12,3],[bitangent,15,3]]) {
      for (let j=0;j<n;j++) actual[18*i+k+j]=mem[p/4+i*n+j]=p+i*n+j;
    }
    actual.fill(0x7fa01234,18*i+6,18*i+10);
  }
  mem.set(actual,scratch/4);
  const packet={offset:0,stride:72,start:0,strip:true,indexSize:2,primitives:2,indices:{buffer:{}},
    elements:[[0,0,2,0,0,0],[0,12,2,0,3,0],[0,24,3,0,10,0],
      [0,40,1,0,5,0],[0,48,2,0,6,0],[0,60,2,0,7,0]]};
  const row={data,packet,bytes:new Uint8Array(actual.buffer),index:new Uint8Array(mem.buffer,ib,8).slice()};
  return {get,put,row,faces};
}

test('rigid faces rebuild every attribute and preserve the current staging color bits',()=>{
  const {get,put,row,faces}=fixture();
  assert.ok(faces.verify(row));
  put(data+44,0x80010001);
  put(pos,9);put(normal,10);put(uv,11);put(tangent,12);put(bitangent,13);
  put(scratch+24,0xffa12345);
  const vertices=faces.prepare(row);
  const v=new Uint32Array(vertices.buffer.buffer);
  assert.deepEqual([v[0],v[3],v[6],v[10],v[12],v[15]],[9,10,0xffa12345,11,12,13]);
  assert.equal(get(scratch),pos);
  assert.equal(get(data+44),0x80010001);
  faces.commit(row,vertices);
  assert.equal(get(scratch),9);
  assert.equal(get(data+44),0x80000001);
  assert.equal(row.retained,vertices);
  assert.equal(row.wrapped,true);
});

test('face replay rejects stale uploads, invalid channels, locked or undersized staging and changed strips',()=>{
  const {get,put,row,faces}=fixture();
  row.bytes[60]^=1;
  assert.equal(faces.verify(row),false);
  row.bytes[60]^=1;
  assert.ok(faces.verify(row));
  for (const [p,value] of [[ib,4],[data+44,0x80020001],[data+36,pos],[desc+28+16,16],
      [extra+36,0],[bitangent-4,0],[manager+68,284],[manager+72,1],[manager+252,1]]) {
    const old=get(p);put(p,value);
    assert.equal(faces.prepare(row),undefined,p.toString(16));
    put(p,old);
  }
  const buffer=row.packet.indices.buffer;
  faces.mutate(buffer,0,row.index.slice());
  assert.ok(faces.prepare(row));
  faces.mutate(buffer,0,row.index.slice().fill(0));
  assert.equal(faces.prepare(row),undefined);
  assert.ok(faces.verify(row));
  faces.mutate(buffer,4,row.index.slice());
  assert.equal(faces.prepare(row),undefined);
});

test('a single skin partition remaps geometry but keeps its own weights and bone indices',()=>{
  const {row,faces,put}=fixture();
  const skin=0x25000,parts=0x26000,part=0x27000,weights=0x28000,map=0x29000,bones=0x2a000;
  put(data,0xa3f038);put(skin+12,parts);put(parts+8,1);put(parts+12,part);
  put(part+8,weights);put(part+12,map);put(part+16,bones);put(part+20,ib);
  put(part+28,0x20004);put(part+32,0x10004);put(part+36,4);
  put(map,0x00020003);put(map+4,0x00000001);
  row.skinned=true;row.skin=skin;
  row.packet.stride=88;
  row.packet.elements=[[0,0,2,0,0,0],[0,12,2,0,1,0],[0,24,4,0,2,0],[0,28,2,0,3,0],
    [0,40,3,0,10,0],[0,56,1,0,5,0],[0,64,2,0,6,0],[0,76,2,0,7,0]];
  const original=new Uint32Array(row.bytes.buffer),out=new Uint32Array(4*22);
  for (let i=0;i<4;i++) {
    const a=(3-i)*18,d=i*22;
    out.set(original.subarray(a,a+3),d);
    out.set(original.subarray(a+3,a+18),d+7);
    for (let j=0;j<3;j++) put(weights+16*i+4*j,out[d+3+j]=10*i+j);
    put(bones+4*i,out[d+6]=0x03020100+i);
    for (let j=10;j<14;j++) put(scratch+4*(d+j),out[d+j]);
  }
  row.bytes=new Uint8Array(out.buffer);
  assert.equal(faces.verify(row),true);
  put(normal+36,7);put(bitangent+36,8);put(weights,9);put(bones,10);
  const v=new Uint32Array(faces.prepare(row).buffer.buffer);
  assert.deepEqual([v[0],v[3],v[6],v[7],v[19]],[pos+9,9,10,7,8]);
  put(map,0x00020004);
  assert.equal(faces.prepare(row),undefined);
  put(map,0x00020003);put(parts+8,2);
  assert.equal(faces.prepare(row),undefined);
});
