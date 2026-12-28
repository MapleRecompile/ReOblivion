import {strict as assert} from 'node:assert';
import {test} from 'node:test';
import {checkerboard,textureExperiment} from '../../tools/mod_texture_probe.mjs';
import {ddsInfo} from '../../web/host/d3dx.mjs';

test('checkerboard is an independent 64 by 16 BGRA texture with a complete source level',()=>{
  const image=checkerboard();
  assert.deepEqual(ddsInfo(image),{width:64,height:16,format:21,
    levels:[{w:64,h:16,pitch:256,offset:128,size:4096}]});
  assert.equal(image.length,4224);
  assert.equal(image.readUint32LE(128),0xff000000);
  assert.equal(image.readUint32LE(128+4*4),0xffffff00);
  assert.equal(image.readUint32LE(128+4*256+4*4),0xff000000);
});

test('texture probe counts only draws using a resource with matching uploaded bytes',async()=>{
  const observed=await textureExperiment({mode:'dds-base',
    baseMount:{stat:()=>({fatTime:876510229})},selection:{paths:[],archives:[]}});
  const target={createTexture:()=>({texture:{},upload(){}})};
  observed.attach(target);
  const layout={width:64,height:16,format:21};
  const a=target.createTexture(layout),b=target.createTexture(layout);
  const rect={start:0,rowBytes:256,rows:16};
  const draw=resource=>observed.draw({primitives:2,image:resource,world:{12:-371}});
  draw(a);
  a.upload(0,rect,checkerboard().subarray(128));
  draw(b);
  assert.deepEqual(observed.snapshot().drawX,[]);
  draw(a);
  assert.deepEqual(observed.snapshot().drawX,[-371]);
  assert.equal(observed.snapshot().uploads,1);
  observed.clear();
  a.upload(0,rect,new Uint8Array(4096));
  draw(a);
  assert.deepEqual(observed.snapshot().drawX,[]);
});
