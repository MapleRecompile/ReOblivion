import {test} from 'node:test';
import assert from 'node:assert/strict';
import {menuFrame} from './menu_frame.mjs';

async function exercise(t,fault) {
  const memory=new WebAssembly.Memory({initial:9});
  const guest=new Uint8Array(memory.buffer);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},
    heap:{startVA:0x10000,endVA:0x20000}}};
  const w={memory,guest:()=>0,capacity:()=>guest.length};
  const owner=0x14000,root=0x11000,mem=new Uint32Array(memory.buffer);
  const put=(p,v)=>{mem[p/4]=v;};
  put(root,0xa273ac);
  put(root+0x44,owner);
  put(owner,0xa291a4);
  put(owner+4,root);
  put(owner+32,1044);
  for (const i of [0,2,3,4,5,6,7]) {
    const tile=0x12000+32*i;
    put(owner+40+4*i,tile);
    put(tile+16,root);
  }
  for (const name of ['GPUBufferUsage','GPUMapMode']) {
    if (globalThis[name]) continue;
    globalThis[name]={COPY_DST:1,MAP_READ:2,READ:1};
    t.after(()=>{delete globalThis[name];});
  }
  const n=640*480,pixels=new Uint32Array(n*2);
  const canvas={getContext:()=>({getCurrentTexture:()=>'front'})};
  let swaps=0,retries=0,copies=0,submits=0,destroyed=false;
  const device={createBuffer({size}) {
    assert.equal(size,pixels.byteLength);
    return {async mapAsync() {
      pixels.fill(0);
      if (fault!=='flat' || swaps!==4) {
        pixels.fill(0x333333,0,3000);
        pixels.copyWithin(n,0,n);
      }
      if (fault==='swap' && swaps===4) pixels[n+80]=0;
    },getMappedRange:()=>pixels.buffer,unmap(){},destroy(){destroyed=true;}};
  },createCommandEncoder:()=>({
    copyTextureToBuffer({texture},{offset}) {
      assert.equal(texture,copies%2?'front':'back');
      assert.equal(offset,copies%2*n*4);
      copies++;
    },finish(){}
  }),queue:{submit(){submits++;}}};
  const present=()=>{swaps++;return 0;};
  const target={present,colorTexture:()=>'back',clear:()=>0,drawIndexed:()=>0};
  const probe=menuFrame(w,layout,device,canvas,target,()=>{},{},120,null);
  let retry=false;
  const rt={guest,run(){
    if (retry) {
      assert.equal(target.present(),0);
      retries++;
    }
    if (fault==='owner' && swaps===3) put(root+0x44,0);
    target.clear(7);
    target.drawIndexed({scissor:true});
    const status=target.present();
    retry=status.pending==='io';
    return {reason:status.pending,ready:status.ready};
  }};
  try {
    await probe.run(rt);
    assert.deepEqual([swaps,retries,copies,submits],[120,119,240,120]);
    const {frames,first,totalDraws,checkedTotal,minBins,minVisible}=probe.result;
    assert.deepEqual([frames,first,totalDraws,checkedTotal,minBins,minVisible],[120,1,120,120*n,2,3000]);
  } finally {
    assert.equal(destroyed,true);
    assert.equal(target.present,present);
  }
}

test('menu readback resumes the same swap without double counting',t=>exercise(t));
test('a middle frame cannot lose its menu or present a wrong or flat image',async t=>{
  await assert.rejects(exercise(t,'owner'),/interrupted main menu at 4/);
  await assert.rejects(exercise(t,'swap'),/menu swap mismatch 80/);
  await assert.rejects(exercise(t,'flat'),/blank menu 4/);
});
