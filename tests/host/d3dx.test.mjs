import {test} from 'node:test';
import assert from 'node:assert/strict';
import {d3dx,ddsInfo} from '../../web/host/d3dx.mjs';

const format=0x31545844,src=0x10001,out=0x24000;
function fixture() {
  const guest=new Uint8Array(0x30000),view=new DataView(guest.buffer);
  const put=(p,v)=>view.setUint32(src+p,v,true);
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x21007],[12,256],[16,256],[28,9],
      [76,32],[80,4],[84,format],[108,0x401008]]) put(p,v);
  return {guest,put,bytes:guest.subarray(src,src+43832)};
}
test('DDS metadata and all nine BC1 levels include two complete tail blocks',()=>{
  const {guest,bytes}=fixture();
  const info=ddsInfo(bytes);
  assert.deepEqual(info.levels.map(l=>l.size),[32768,8192,2048,512,128,32,8,8,8]);
  assert.equal(info.levels.at(-1).offset,43824);
  const api=d3dx(guest),name='D3DXGetImageInfoFromFileInMemory';
  assert.equal(api.words(name),3);
  assert.equal(api.call(name,[src,bytes.length,out]),0);
  assert.deepEqual([...new Uint32Array(guest.buffer,out,7)],[256,256,1,9,format,3,4]);
});
test('truncated payload, volume, cubemap and malformed headers never publish image info',()=>{
  for (const [p,value] of [[0,0],[4,128],[12,0],[16,0xffffffff],[24,8],[28,10],[76,16],
                            [80,0],[84,0],[108,0],[112,0x200]]) {
    const {bytes,put}=fixture();
    put(p,value);
    assert.equal(ddsInfo(bytes),undefined);
  }
  const {guest,bytes}=fixture();
  const query=(p,n=bytes.length)=>d3dx(guest).call('D3DXGetImageInfoFromFileInMemory',
    [src,n,p],1,{start:out+32,end:out+48});
  assert.ok(query(out,bytes.length-1).pending);
  for (const p of [src,out+8,guest.length-16]) assert.equal(query(p),0x8876086c);
  assert.ok(guest.subarray(out).every(x=>!x));
});

test('256x256 L8 metadata accepts the exact 87509-byte chain and checks channel masks and pitch',()=>{
  const {guest,put}=fixture();
  put(80,0x20000);
  put(84,0);
  put(88,8);
  put(92,255);
  const api=d3dx(guest),name='D3DXGetImageInfoFromFileInMemory';
  const dest=0x28000;
  const bytes=guest.subarray(src,src+87509);
  assert.equal(api.call(name,[src,bytes.length,dest]),0);
  assert.deepEqual([...new Uint32Array(guest.buffer,dest,7)],[256,256,1,9,50,3,4]);
  assert.deepEqual(ddsInfo(bytes).levels.map(l=>l.pitch),[256,128,64,32,16,8,4,2,1]);
  assert.equal(ddsInfo(bytes.subarray(0,-1)),undefined);
  for (const p of [80,84,88,92,96,100,104]) {
    guest[src+p]^=1;
    assert.equal(ddsInfo(bytes),undefined);
    guest[src+p]^=1;
  }
  put(8,0x2100f);
  put(20,260);
  assert.equal(ddsInfo(bytes),undefined);
  put(20,256);
  assert.equal(ddsInfo(bytes).levels.at(-1).offset,87508);
});

test('whole surface copy reads only the selected mip, expands BC tails and publishes managed uploads',async()=>{
  const {textureFactory}=await import('../../web/host/d3d_texture.mjs');
  const {guest}=fixture();
  const mem=new DataView(guest.buffer),get=p=>mem.getUint32(p,true),put=(p,v)=>mem.setUint32(p,v,true);
  const objects=new Map(),uploads=[];
  let ptr=0x18000,id=100;
  const com={guest,get,put,span:()=>true,retain(){},drop(){},ancestor(){},define(){},
    make(name,call,close){ objects.set(++id,{call,close});return id; }};
  const target={lost:()=>false,createTexture:()=>({
    upload(i,rect,data){ uploads.push([i,...data]); },destroy(){}
  })};
  const factory=textureFactory(com,n=>{const start=ptr;ptr+=n;return {ptr:start,dispose(){}};},{bc:true});
  const api=d3dx(guest,factory,true),name='D3DXLoadSurfaceFromSurface';
  assert.equal(api.words(name),8);
  const call=(p,op,...args)=>objects.get(p).call(op,args);
  function view(fmt,level,pool=2) {
    assert.equal(factory.create(1,target,[4,4,3,0,fmt,pool,out,0]),0);
    assert.equal(call(get(out),'GetSurfaceLevel',level,out+4),0);
    return get(out+4);
  }
  function lock(handle) {
    assert.equal(call(handle,'LockRect',out+16,0,0),0);
    return get(out+20);
  }
  const unlock=p=>assert.equal(call(p,'UnlockRect'),0);
  const dst=view(21,2,1),raw=view(21,2);
  const copy=(dst,src,filter=0xffffffff)=>api.call(name,[dst,0,0,src,0,0,filter,0]);
  const pixel=lock(dst);
  guest.fill(0xcd,pixel-4,pixel+4);
  unlock(dst);
  uploads.length=0;
  for (const fmt of [0x31545844,0x33545844,0x35545844]) {
    const src=view(fmt,2),p=lock(src);
    const bc1=fmt===0x31545844;
    if (!bc1) guest.fill(0xff,p,p+8);
    put(p+(bc1?0:8),0xf800);
    assert.equal(copy(dst,src),0x8876086c);
    unlock(src);
    assert.ok(copy(dst,src,2).pending);
    assert.equal(copy(dst,src),0);
    assert.deepEqual(uploads.pop(),[2,0,0,255,255]);
    assert.equal(get(pixel-4),0xcdcdcdcd);
    assert.equal(copy(raw,dst),0);
    assert.equal(get(lock(raw)),0xffff0000);
    unlock(raw);
    if (fmt===0x35545844) {
      put(lock(raw),0x8100ff00);
      unlock(raw);
      assert.equal(copy(src,raw),0);
      assert.equal(copy(dst,src),0);
      assert.deepEqual(uploads.pop(),[2,0,255,0,129]);
    }
    objects.get(src).close();
    assert.ok(copy(dst,src).pending);
  }
  assert.ok(copy(dst,view(21,1)).pending);
  assert.equal(uploads.length,0);
});

test('BC3 block rows, all alpha selectors, clipped tails and guard bytes round-trip',async()=>{
  const {encodeBC3}=await import('../../web/host/bc3.mjs');
  const {expandBC}=await import('../../web/host/d3dx.mjs');
  for (const [w,h] of [[1,1],[2,2],[8,4],[4,8],[8,8]]) {
    const pixels={w,h,pitch:w*4,offset:0},pitch=Math.ceil(w/4)*16;
    const bc={w,h,pitch,offset:0};
    const guard=new Uint8Array(pitch*Math.ceil(h/4)+8).fill(0xab);
    const packed=guard.subarray(4,-4);
    const raw=new Uint8Array(w*h*4);
    for (let y=0;y<h;y++) for (let x=0;x<w;x++) {
      const i=y*w+x;
      const row=[0,255,36,72,109,145,182,218];
      const red=(x+y)%2===0;
      raw.set([x>=4?255:0,y>=4?255:red?0:255,red?255:0,row[(4*y+x)%8]],i*4);
    }
    const result=new Uint8Array(raw.length);
    encodeBC3(raw,pixels,packed,bc);
    expandBC(packed,{format:0x35545844,levels:[bc]},result,{levels:[pixels]});
    assert.deepEqual(result,raw);
    assert.deepEqual([...guard.slice(0,4),...guard.slice(-4)],Array(8).fill(0xab));
  }
});
