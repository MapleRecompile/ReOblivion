import {test} from 'node:test';
import assert from 'node:assert/strict';
import {trackDisplayMemory,textureBytes} from './scene_memory.mjs';

test('D3D GPU estimates use post-conversion storage and full blocks on small mips',()=>{
  const levels=[{w:4,h:4},{w:2,h:2},{w:1,h:1}];
  for (const [gpuFormat,bytes] of [['bc1-rgba-unorm',24],['bc3-rgba-unorm',48],['rgba32float',336],
    ['rgba16float',168],['r8unorm',21],['bgra8unorm',84]]) {
    assert.equal(textureBytes({gpuFormat,levels,cube:true}),bytes*6);
  }
});

test('pending or rejected allocations do not affect live estimates, release subtracts once',()=>{
  let releases=0;
  const create=()=>({destroy(){releases++;}});
  const target={createTexture:create,createDepthSurface:create,createRenderTexture:()=>null,
    createBuffer:(_,n)=>n?create():{pending:'io'}};
  const read=trackDisplayMemory(target);
  assert.equal(target.createBuffer(false,0).pending,'io');
  assert.equal(target.createRenderTexture({}),null);
  const a=target.createBuffer(false,144),b=target.createDepthSurface(2,4);
  const c=target.createTexture({gpuFormat:'rgba8unorm',levels:[{w:4,h:2}]});
  const before=read();
  a.destroy();b.destroy();c.destroy();
  assert.throws(()=>c.destroy(),/twice/);
  assert.equal(releases,3);
  assert.deepEqual(before,{images:32,depth:32,buffers:144,total:208});
  assert.equal(read().total,0);
});
