import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createRequire} from 'node:module';
import {existsSync} from 'node:fs';
import {indexedDraw} from '../../web/host/d3d_draw.mjs';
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
  const state=deviceState(undefined,640,480), set=state.call;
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
  assert.deepEqual(state.stats(),{writes:4,changes:3,debugTokens:2,debugMonitor:true,
    transforms:[],viewport:[0,0,640,480,0,0x3f800000]});
  assert.equal(set('SetRenderState',165,1),0);
  assert.equal(state.stats().debugMonitor,false);
  assert.deepEqual(before,defaults());
});

test('valid render and stage writes resolve each state key once',()=>{
  const state=deviceState({},640,480);
  const {render,stage}=state.drawState();
  let reads=0;
  for (const map of [render,stage]) {
    for (const name of ['has','get']) map[name]=function(key) {
      reads++;
      return Map.prototype[name].call(this,key);
    };
  }
  for (const value of [0,0,0xffffffff,0xffffffff]) {
    assert.equal(state.call('SetRenderState',7,value),0);
    assert.equal(state.call('SetTextureStageState',0,1,value),0);
  }
  assert.equal(reads,8);
  assert.equal(state.call('SetRenderState',0,0),0x8876086c);
  assert.equal(state.call('SetTextureStageState',0,0,0),0x8876086c);
  assert.equal(state.stats().writes,8);
  assert.equal(state.stats().changes,4);
});

test('draw and clear read the scissor enable DWORD without probing the state map',()=>{
  const state=deviceState({},640,480);
  const {render}=state.drawState();
  let reads=0;
  render.get=function(key) { reads++; return Map.prototype.get.call(this,key); };
  for (const enabled of [0,1,0x80000000,0xffffffff,0]) {
    assert.equal(state.call('SetRenderState',174,enabled),0);
    const before=reads;
    assert.deepEqual(state.drawScissor(),enabled?[0,0,640,480]:null);
    assert.equal(state.clearCoverage(0,0),'full');
    assert.equal(reads,before);
  }
});

test('sampler filters accept exactly point and linear DWORDs after each change',()=>{
  const state=deviceState({},640,480);
  for (const key of [5,6]) {
    for (const value of [0,1,3,0xffffffff,2]) {
      assert.equal(state.call('SetSamplerState',0,key,value),0);
      assert.equal(!!state.drawSampler(0),value===1 || value===2);
    }
  }
});

test('unaligned transform inputs are snapshots and MultiplyTransform uses new times previous',()=>{
  const view=new DataView(new ArrayBuffer(128));
  const state=deviceState({view,span:(p,n)=>p>0 && p+n<=128},640,480);
  const input=new Float32Array(state.transform(2));
  const load=()=>input.forEach((v,i)=>view.setFloat32(1+i*4,v,true));
  input[0]=2;
  load();
  assert.equal(state.call('SetTransform',2,1),0);
  input[0]=1;
  input[12]=5;
  load();
  assert.equal(state.call('MultiplyTransform',2,1),0);
  assert.equal(state.transform(2)[12],10);
  assert.equal(state.transform(3)[12],0);
  assert.equal(state.call('SetTransform',24,1),0x8876086c);
  assert.equal(state.call('SetTransform',2,100),0x8876086c);
  state.transform(2).fill(0);
  assert.equal(state.transform(2)[0],2);
});

test('material snapshot keeps the 68-byte SDK layout at an unaligned guest offset',()=>{
  const view=new DataView(new ArrayBuffer(114),17,90);
  const state=deviceState({view,span:(p,n)=>p>0 && p+n<=90},640,480);
  const original=state.snapshot().material;
  const values=Float32Array.from({length:17},(_,i)=>(i-3)*0.125);
  for (let i=0;i<17;i++) view.setFloat32(3+i*4,values[i],true);
  assert.equal(state.call('SetMaterial',3),0);
  new Uint8Array(view.buffer).fill(0);
  assert.deepEqual(original,new Float32Array(17));
  assert.deepEqual(state.snapshot().material,values);
  state.snapshot().material.fill(0);
  assert.equal(state.call('SetMaterial',23),0x8876086c);
  assert.equal(state.call('GetMaterial',3),0x8876086c);
  assert.deepEqual(state.snapshot().material,values);
});

test('sparse lights retain enable state when replaced and default to +Z on first enable',()=>{
  const view=new DataView(new ArrayBuffer(136),8,120);
  const state=deviceState({view,get:p=>view.getUint32(p,true),span:(p,n)=>p>0 && p+n<=120},640,480);
  const index=0xffffffff;
  assert.equal(state.call('LightEnable',index,2),0);
  const before=state.snapshot().lights.get(index);
  assert.equal(before.enabled,true);
  assert.equal(before.type,3);
  assert.deepEqual([...before.values.slice(0,4)],[1,1,1,0]);
  assert.deepEqual([...before.values.slice(15,18)],[0,0,1]);
  view.setUint32(3,2,true);
  for (let i=0;i<25;i++) view.setFloat32(7+4*i,i+0.5,true);
  assert.equal(state.call('SetLight',index,3),0);
  assert.equal(state.call('SetLight',0,3),0);
  view.setUint32(3,4,true);
  view.setFloat32(7,8,true);
  assert.equal(state.call('SetLight',index,3),0x8876086c);
  assert.equal(state.call('SetLight',index,17),0x8876086c);
  const now=state.snapshot().lights;
  assert.equal(now.size,2);
  assert.equal(now.get(index).type,2);
  assert.equal(now.get(index).enabled,true);
  assert.equal(now.get(0).enabled,false);
  assert.equal(now.get(index).values[0],0.5);
  assert.equal(now.get(index).values[24],24.5);
  assert.equal(before.values[0],1);
  assert.equal(state.call('GetLight',0,3),0x8876086c);
  assert.equal(state.call('GetLightEnable',0,3),0x8876086c);
});

test('viewport depth snapshots preserve numeric bounds and raw guest readback independently',()=>{
  const view=new DataView(new ArrayBuffer(128));
  const put=(p,x)=>view.setUint32(p,x,true),get=p=>view.getUint32(p,true);
  const state=deviceState({view,put,get,span:(p,n)=>p>0 && p+n<=128},640,480);
  const src=1,dst=41;
  const words=[7,13,300,210,0x80000000,0x3f400000];
  words.forEach((word,i)=>put(src+i*4,word));
  assert.equal(state.call('SetViewport',src),0);
  const first=state.drawViewport();
  assert.deepEqual(first,[7,13,300,210,-0,0.75]);
  state.drawViewport().fill(42);
  for (const [lo,hi] of [[0x3f700000,0x3f400000],[0x7fc00001,0x3f800000],[0,0x7f800000]]) {
    put(src+16,lo);
    put(src+20,hi);
    assert.equal(state.call('SetViewport',src),0x8876086c);
    assert.deepEqual(state.drawViewport(),first);
    assert.equal(state.call('GetViewport',dst),0);
    assert.deepEqual(words.map((_,i)=>get(dst+i*4)),words);
    assert.deepEqual(state.stats().viewport,words);
  }
  put(src+16,0x3e800000);
  put(src+20,0x3f000000);
  assert.equal(state.call('SetViewport',src),0);
  const second=state.drawViewport();
  assert.deepEqual(second,[7,13,300,210,0.25,0.5]);
  state.resetViewport(320,200);
  assert.deepEqual(state.drawViewport(),[0,0,320,200,0,1]);
  assert.deepEqual(state.stats().viewport,[0,0,320,200,0,0x3f800000]);
  assert.deepEqual(first,[7,13,300,210,-0,0.75]);
  assert.deepEqual(second,[7,13,300,210,0.25,0.5]);
});

test('all pixel sampler rows preserve DWORDs, decoded bias and write counts independently',()=>{
  const state=deviceState({},640,480),expected=defaults().sampler;
  const set=(slot,key,value)=>state.call('SetSamplerState',slot,key,value);
  for (let slot=0;slot<16;slot++) {
    assert.equal(state.drawSampler(slot).bias,0);
    for (const key of [0,14,16,17,63,65,0xffffffff])
      assert.equal(set(slot,key,2),0x8876086c);
    for (let key=1;key<=13;key++) {
      const value=[0,3,2,2,0xffffffff,2,2,1,0xbf800000+slot,0,4,0,1,1][key];
      assert.equal(set(slot,key,value),0);
      assert.equal(set(slot,key,value),0);
      expected.set(slot*64+key,value);
    }
  }
  assert.deepEqual(state.snapshot().sampler,expected);
  assert.equal(state.stats().writes,16*13*2);
  assert.equal(state.stats().changes,16*11);
  for (let slot=0;slot<16;slot++) {
    const decoded=state.drawSampler(slot);
    assert.equal(decoded.bias,-1-slot*2**-23);
    assert.equal(decoded.u,'clamp-to-edge');
    assert.equal(decoded.v,'mirror-repeat');
  }
});

test('sampler snapshots keep sparse keys and remain independent of live draw state',()=>{
  const state=deviceState({},1920,1080);
  const set=(slot,key,value)=>assert.equal(state.call('SetSamplerState',slot,key,value),0);
  const before=state.snapshot().sampler;
  set(0,1,2);
  set(1,1,3);
  set(15,8,0x80000000);
  const current=state.snapshot().sampler;
  assert.deepEqual([...current.keys()],[...defaults().sampler.keys()]);
  assert.equal(current.get(1),2);
  assert.equal(current.get(65),3);
  assert.equal(current.get(15*64+8),0x80000000);
  assert.equal(state.drawSampler(15).bias,-0);
  assert.equal(before.get(1),1);
  current.clear();
  assert.equal(state.drawSampler(0).u,'mirror-repeat');
  assert.equal(state.snapshot().sampler.get(65),3);
});

test('programmable sampler updates preserve submitted packets and retry invalid states',()=>{
  const state=deviceState({},640,480),packets=[];
  const target={drawProgrammable:packet=>{packets.push(packet);return 0;}};
  const buffer={gpu:{},size:2048,ensure:()=>0,format:101};
  const stream={buffer,offset:0,stride:20},buffers={binding:()=>stream};
  const samplers=[{index:15,type:'2d'},{index:0,type:'2d'}];
  const program={elements:[[0,0,2,0,0,0]],ps:{result:{reflection:{samplers}}}};
  let image={layout:{format:21}};
  const textures={sample:i=>i===15?image:null};
  const draw=()=>indexedDraw(target,buffers,textures,state,258,true,null,[4,0,0,4,0,2],program);
  const set=(key,value)=>assert.equal(state.call('SetSamplerState',15,key,value),0);
  assert.equal(draw(),0);
  const original=packets[0].images[0];
  const saved={...original};
  for (const [key,value] of [[1,3],[2,2],[5,2],[6,2],[7,1],[8,0xbe800000]]) set(key,value);
  assert.equal(draw(),0);
  assert.deepEqual(packets[1].images[0],{...saved,u:'clamp-to-edge',v:'mirror-repeat',
    mag:2,min:2,mip:1,bias:-0.25});
  assert.deepEqual(packets[1].images[1],packets[0].images[1]);
  assert.deepEqual(original,saved);
  // The same sampler state must observe new bindings even without a write.
  image=false;
  assert.match(draw().pending,/texture 15 unavailable/);
  image={layout:{format:21,cube:true}};
  assert.equal(draw(),0);
  assert.equal(packets[2].cubeMask,1<<15);
  assert.equal(packets[2].images[0].image,image);
  for (const [key,bad,good] of [[1,4,3],[2,0,2],[5,3,2],[6,0,2],[7,3,1],[8,0x7fc00000,0],[9,1,0],[11,1,0]]) {
    set(key,bad);
    assert.match(draw().pending,/programmable sampler 15/);
    assert.match(draw().pending,/programmable sampler 15/);
    set(key,good);
    assert.equal(draw(),0);
  }
  assert.deepEqual(original,saved);
  assert.equal(packets[1].images[0].bias,-0.25);
});

test('sampler lists stay ordered and independent after a late rejection and a shader switch',()=>{
  const state=deviceState({},640,480),packets=[],reads=[];
  const target={drawProgrammable:packet=>{packets.push(packet);return 0;}};
  let uploads=0;
  const buffer={gpu:{},size:2048,format:101,ensure(){uploads++;return 0;}};
  const buffers={binding:()=>({buffer,offset:0,stride:20})};
  const samplers=Array.from({length:16},(_,i)=>({index:15-i,type:'2d'}));
  const image={layout:{format:21,cube:true}};
  let busy=true;
  const textures={sample(i){reads.push(i);return i===0 && busy?false:i===3?image:null;}};
  const draw=list=>indexedDraw(target,buffers,textures,state,0,true,null,[4,0,0,4,0,2],
    {elements:[[0]],ps:{result:{reflection:{samplers:list}}}});
  assert.match(draw(samplers).pending,/texture 0 unavailable/);
  assert.deepEqual(reads,samplers.map(s=>s.index));
  assert.equal(uploads,0);
  assert.equal(packets.length,0);
  busy=false;
  assert.equal(draw(samplers),0);
  assert.equal(draw([]),0);
  assert.equal(draw([samplers[15]]),0);
  assert.deepEqual(packets.map(p=>p.images.map(i=>i.s.index)),[samplers.map(s=>s.index),[],[0]]);
  assert.deepEqual(packets.map(p=>p.cubeMask),[1<<3,0,0]);
  assert.equal(packets[0].images[12].s.type,'cube');
  assert.equal(samplers[12].type,'2d');
});

test('draw words track each valid render key and leave previously submitted packets intact',()=>{
  const state=deviceState({},640,480);
  const {renderWords}=state.drawState();
  for (const [key,initial] of defaults().render) {
    assert.equal(renderWords[key],initial);
    const value=(0xfedcba98^key)>>>0;
    assert.equal(state.call('SetRenderState',key,value),0);
    assert.equal(renderWords[key],value);
    assert.equal(state.snapshot().render.get(key),value);
    assert.equal(state.call('SetRenderState',key,initial),0);
    assert.equal(renderWords[key],initial);
  }
  const before=renderWords.slice();
  for (const key of [0,renderWords.length,0xffffffff])
    assert.equal(state.call('SetRenderState',key,1),0x8876086c);
  assert.equal(state.call('SetRenderState',165,1),0);
  assert.deepEqual(renderWords,before);

  const packets=[],target={drawProgrammable:packet=>{packets.push(packet);return 0;}};
  const buffer={gpu:{},size:2048,ensure:()=>0,format:101};
  const buffers={binding:()=>({buffer,offset:0,stride:20})};
  const program={vs:{},ps:{result:{reflection:{samplers:[]}}},elements:[[0]],constants:{}};
  const draw=()=>indexedDraw(target,buffers,null,state,0,true,null,[4,0,0,4,0,2],program);
  assert.equal(draw(),0);
  for (const [key,value] of [[27,1],[19,5],[20,6],[15,1],[25,4],[24,259],[52,1],[57,511]])
    assert.equal(state.call('SetRenderState',key,value),0);
  assert.equal(draw(),0);
  for (const [key,value] of Object.entries(program)) assert.equal(packets[1][key],value);
  assert.deepEqual(packets[1].blend,{src:5,dst:6});
  assert.deepEqual(packets[1].alphaTest,{func:4,reference:3});
  assert.equal(packets[1].stencil.reference,255);
  assert.equal(state.call('SetRenderState',56,0),0);
  assert.match(draw().pending,/stencil/);
  assert.equal(packets[1].stencil.compare,8);
  assert.equal(packets[0].blend,undefined);
  assert.equal(packets[0].alphaTest,null);
  assert.equal(packets[0].stencil,undefined);
});

test('indexed draws use only shader inputs and validate every bound vertex stream before upload',()=>{
  const state=deviceState({},640,480),packets=[],uploads=[];
  const target={drawProgrammable:p=>{packets.push(p);return 0;}};
  const bindings=new Map();
  for (const [slot,offset,stride,size] of [[-1,0,0,12],[2,4,12,64],[6,8,8,48]]) {
    const buffer={gpu:{slot},size,format:101,ensure(){uploads.push(slot);return 0;}};
    bindings.set(slot,{offset,stride,buffer});
  }
  const buffers={binding:slot=>bindings.get(slot)};
  const inputs=[{usage:5,usageIndex:0},{usage:0,usageIndex:0}];
  const elements=[[6,0,1,0,5,0],[2,0,2,0,0,0],[0,0,2,0,3,0]];
  const program={elements,vs:{result:{reflection:{inputs}}},ps:{result:{reflection:{samplers:[]}}}};
  const draw=()=>indexedDraw(target,buffers,null,state,0,true,null,[4,1,0,4,0,2],program);
  const uv=bindings.get(6);
  bindings.delete(6);
  assert.equal(draw(),0x8876086c);
  bindings.set(6,uv);
  uv.buffer.lock={};
  assert.equal(draw(),0x8876086c);
  uv.buffer.lock=null;
  uv.buffer.size--;
  assert.equal(draw(),0x8876086c);
  uv.buffer.size++;
  uv.offset=2;
  assert.match(draw().pending,/stride or offset/);
  uv.offset=8;
  uv.stride=0;
  assert.match(draw().pending,/stride or offset/);
  uv.stride=8;
  assert.deepEqual(uploads,[]);
  const ensure=uv.buffer.ensure;
  uv.buffer.ensure=()=>({pending:'io'});
  assert.deepEqual(draw(),{pending:'io'});
  assert.equal(packets.length,0);
  uv.buffer.ensure=ensure;
  uploads.length=0;
  assert.equal(draw(),0);
  assert.deepEqual(uploads,[2,-1,6]);
  assert.deepEqual(packets[0].streams,[
    {slot:2,offset:4,stride:12,vertices:{slot:2}},
    {slot:6,offset:8,stride:8,vertices:{slot:6}}
  ]);
  assert.equal(packets[0].base,1);
  inputs.pop();
  bindings.delete(2);
  assert.equal(draw(),0);
  assert.deepEqual(packets[1].streams,[packets[0].streams[1]]);
  elements.push([3,0,1,0,5,0]);
  assert.match(draw().pending,/ambiguous/);
});
