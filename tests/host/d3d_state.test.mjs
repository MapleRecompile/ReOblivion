import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createRequire} from 'node:module';
import {existsSync} from 'node:fs';
import {deviceState,defaults} from '../../web/host/d3d_state.mjs';

const reference=new URL('../../../Battlefield2_Recompile/web/gpu/d9wg_state.js',import.meta.url);
test('all 454 D3D9 defaults in the pixel sampler profile match ReBF2',
  {skip:!existsSync(reference)},()=>{
    const bf=createRequire(import.meta.url)(reference.pathname),d=defaults();
    assert.deepEqual(d.render,bf.renderDefaults(9,true,1));
    assert.deepEqual(d.stage,bf.textureDefaults(9));
    assert.deepEqual(d.sampler,new Map([...bf.samplerDefaults()].filter(([k])=>k<16*64)));
  });

test('state writes are isolated from prior snapshots and keyed without stage aliasing',()=>{
  const state=deviceState(), set=state.call;
  const before=state.snapshot();
  assert.equal(set('SetRenderState',7,1),0);
  assert.equal(set('SetRenderState',7,0),0);
  assert.equal(set('SetTextureStageState',0,1,2),0);
  assert.equal(set('SetTextureStageState',0,65,2),0x8876086c);
  assert.equal(set('SetSamplerState',16,1,3),0x8876086c);
  assert.equal(set('SetSamplerState',15,8,0xbe800000),0);
  assert.equal(set('GetRenderState',7,0),0x8876086c);
  assert.equal(set('SetRenderState',165,0),0);
  assert.equal(set('SetRenderState',165,42),0);
  assert.equal(before.render.get(7),1);
  assert.equal(state.snapshot().render.get(7),0);
  assert.equal(state.snapshot().stage.get(65),1);
  assert.equal(state.snapshot().sampler.get(15*64+8),0xbe800000);
  assert.deepEqual(state.stats(),{writes:4,changes:3,debugTokens:2,debugMonitor:true});
  assert.equal(set('SetRenderState',165,1),0);
  assert.equal(state.stats().debugMonitor,false);
  assert.deepEqual(before,defaults());
});
