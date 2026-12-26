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
