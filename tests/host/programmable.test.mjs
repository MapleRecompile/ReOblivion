import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {floatLayout,packConstants,programLayout,alphaProgram,linkStrip} from '../../web/gpu/programmable.mjs';

const report=name=>JSON.parse(readFileSync(new URL(
  '../../reports/tes4-1.0.228-cb6aa2fb/'+name+'.json',import.meta.url)));
test('shader pair matches the traced semantic order and rejects invalid or duplicate declarations',()=>{
  const local=report('shader-parameters-local-trace');
  const {elements,streams,shaders}=local.stop.draw;
  const pair=report('program-pair');
  assert.equal(pair.wasmSha256,local.wasmSha256);
  for (const stage of ['vs','ps']) assert.equal(pair.records[stage].sha256,shaders[stage].sha256);
  const resolve=e=>floatLayout(e,streams,shaders.vs.inputs);
  assert.deepEqual(resolve(elements),pair.layout);
  assert.deepEqual(resolve(elements.toReversed()),pair.layout);
  for (const bad of [[...elements,elements[0]],elements.slice(1),
      ...[[1,0,2],[0,4,4],[0,0,4],[0,64,2]].map(row=>[[...row,0,0,0],...elements.slice(1)])])
    assert.throws(()=>resolve(bad));
  assert.deepEqual([pair.modules,pair.syntheticInputs,pair.center,pair.outside],[2,true,'ffff0000','ff0000ff']);
});

test('constant packing overlays local DEFs and viewport without changing application registers',()=>{
  const bank={F:new Uint8Array(32),I:new Uint8Array(16),B:new Uint8Array(16)};
  const reflection={kind:'vertex',floatRegionBytes:32,intRegionBytes:16,boolRegionBytes:16,
    uniformBytes:80,viewportOffset:64,floatDefaults:[{register:1,values:[1,2,3,4]}],
    intDefaults:[{register:0,values:[-1,7,8,9]}],boolDefaults:[{register:2,value:1}]};
  const bytes=new Uint8Array(80);
  const f=new Float32Array(bytes.buffer),i=new Int32Array(bytes.buffer);
  new Float32Array(bank.F.buffer)[1]=9;
  packConstants(bytes,reflection,bank,640,480);
  assert.deepEqual([...f.slice(0,8)],[0,9,0,0,1,2,3,4]);
  assert.deepEqual([...i.slice(8,16)],[-1,7,8,9,0,0,1,0]);
  assert.deepEqual([...f.slice(16)],[640,480,0,0]);
  assert.ok(bank.F.slice(16).every(x=>!x) && bank.I.every(x=>!x) && bank.B.every(x=>!x));
  assert.throws(()=>packConstants(bytes,{...reflection,viewportOffset:48},bank,640,480));
});

test('real scene strip reaches the same shader pair and changes part of an isolated target',()=>{
  const replay=report('program-replay'),local=report('program-strip-local-trace');
  const {programStrip:strip}=local.frames;
  const accepted=[local.wasmSha256,report('scene-alpha-local-trace').wasmSha256,
    report('scene-pass-local-trace').wasmSha256];
  assert.ok(accepted.includes(replay.wasmSha256));
  assert.equal(replay.syntheticInputs,false);
  assert.deepEqual(replay.layout,report('program-pair').layout);
  assert.equal(replay.primitives,109);
  assert.equal(replay.primitives,strip.primitives);
  assert.equal(strip.offscreen,true);
  assert.equal(strip.indexSize,2);
  assert.equal(strip.stride,72);
  assert.deepEqual(strip.viewport,[0,0,640,480,0,1]);
  assert.deepEqual(strip.images.map(t=>[t.index,t.width,t.height,t.mip]),[[0,64,64,2],[1,16,16,0],[4,128,128,0]]);
  assert.ok(replay.changedPixels>0 && replay.changedPixels<640*480);
  for (const stage of ['vs','ps'])
    assert.equal(replay.records[stage].sha256,local.stop.draw.shaders[stage].sha256);
});

test('alpha comparison mask and dynamic reference occupy one separate pixel register',()=>{
  const bank={F:new Uint8Array(16).fill(0x80),I:new Uint8Array(),B:new Uint8Array()};
  const reflection={kind:'pixel',floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,
    uniformBytes:32,alphaTestOffset:16,floatDefaults:[],intDefaults:[],boolDefaults:[]};
  const bytes=new Uint8Array(32);
  const pack=(func,reference)=>packConstants(bytes,reflection,bank,32,32,{func,reference});
  for (let func=1;func<=8;func++) for (const reference of [0,100,255]) {
    pack(func,reference);
    assert.deepEqual(new Uint32Array(bytes.buffer,16),Uint32Array.of(reference,func-1,0,0));
    assert.deepEqual(bytes.subarray(0,16),bank.F);
  }
  for (const args of [[0,1],[9,1],[5,-1],[5,256],[5,.5]]) assert.throws(()=>pack(...args));
  assert.throws(()=>packConstants(bytes,reflection,bank,32,32));
  const pair=report('program-pair');
  assert.equal(pair.alphaRejected,'ff0000ff');
  assert.equal(pair.fartherPassed,'ffff0000');
  assert.equal(pair.listCenter,'ffff0000');
  assert.equal(pair.additive,'ffff00ff');
  assert.equal(pair.unequal,'ff0000ff');
});

test('second pass pair matches the guest declaration and both observed program digests',()=>{
  const local=report('scene-pass-local-trace'),pair=report('scene-pass-pair');
  const {shaders,elements,streams}=local.stop.draw;
  assert.equal(local.frames.simulated.draws,43);
  assert.equal(local.frames.programStrip.primitives,167);
  assert.equal(local.wasmSha256,pair.wasmSha256);
  assert.deepEqual(pair.records.vs.alsoMatches,[390]);
  assert.deepEqual([pair.records.vs.index,pair.records.ps.index],[428,460]);
  for (const [i,k] of ['vs','ps'].entries()) {
    assert.equal(shaders[k].sha256,local.frames.simulated.nextHashes[i]);
    assert.equal(shaders[k].sha256,pair.records[k].sha256);
  }
  assert.deepEqual(floatLayout(elements,streams,shaders.vs.inputs),pair.layout);
  assert.equal(pair.syntheticInputs,true);
  assert.equal(pair.alphaRejected,'ff0000ff');
  assert.equal(pair.listCenter,'ffff0000');
  assert.equal(pair.fartherPassed,'ffff0000');
});

globalThis.GPUShaderStage??={VERTEX:1,FRAGMENT:2};
const mockLayouts={createBindGroupLayout:d=>d,createPipelineLayout:d=>d};

test('scene discovery validates the same layout, semantics and state as WebGPU',async()=>{
  const {elements,streams,shaders}=report('secondary-local-trace').stop.draw;
  const stage=(kind,info)=>({result:{reflection:{kind,version:{major:2},...info}}});
  const vs=stage('vertex',shaders.vs),ps=stage('pixel',{...shaders.ps,colorOutputs:[0]});
  const state={indexSize:2,cull:2,mask:7,compare:4,write:true,format:'bgra8unorm'};
  const t={linkShaderSemantics:()=>({ok:true})};
  const check=(opts=state)=>programLayout(t,vs,ps,elements,streams,opts);
  const linked=await linkStrip({...mockLayouts,createRenderPipelineAsync:async desc=>desc},t,vs,ps,elements,streams,state);
  assert.deepEqual(check(),linked.layout);
  assert.equal(linked.pipeline.vertex.buffers[0].arrayStride,72);
  const modes=['never','less','equal','less-equal','greater','not-equal','greater-equal','always'];
  for (const [i,expected] of modes.entries()) {
    const device={...mockLayouts,createRenderPipelineAsync:async desc=>desc};
    const draw=await linkStrip(device,t,vs,ps,elements,streams,{...state,compare:i+1,write:false});
    assert.equal(draw.pipeline.depthStencil.depthCompare,expected);
    assert.equal(draw.pipeline.depthStencil.depthWriteEnabled,false);
  }
  for (const bad of [{indexSize:1},{cull:0},{mask:16},{compare:9},{compare:0}])
    assert.throws(()=>check({...state,...bad}),/state/);
  t.linkShaderSemantics=()=>({ok:true,link:{}});
  assert.throws(()=>check(),/specialization/);
  t.linkShaderSemantics=()=>({ok:false,error:'missing varying'});
  await assert.rejects(linkStrip({},t,vs,ps,elements,streams,state),/missing varying/);
  t.specializeShader=()=>({ok:true,reflection:{alphaTestOffset:-1}});
  assert.throws(()=>alphaProgram(t,ps),/uniform/);
  t.specializeShader=(_,opts)=>{
    assert.equal(opts.alphaTestUniform,true);
    assert.match(opts.alphaTestDiscard,/discard/);
    return {ok:true,reflection:{alphaTestOffset:112}};
  };
  assert.equal(alphaProgram(t,ps).reflection.alphaTestOffset,112);
});

test('packed skin indices stay four normalized bytes with BGRA swizzling in the vertex program',async()=>{
  const {elements,streams,shaders}=report('skin-input-local-trace').stop.draw;
  const vs={result:{reflection:{kind:'vertex',version:{major:2},...shaders.vs}}};
  const ps={result:{reflection:{kind:'pixel',version:{major:2},colorOutputs:[0],...shaders.ps}}};
  const state={indexSize:2,cull:2,mask:7,compare:4,write:true,format:'bgra8unorm'};
  const t={linkShaderSemantics:()=>({ok:true}),specializeShader:(source,options)=>{
    assert.equal(source,vs.result);
    assert.deepEqual(options,{bgraInputLocations:[6]});
    return {...source,ok:true,wgsl:'converted'};
  }};
  const device={...mockLayouts,createRenderPipelineAsync:async d=>d,createShaderModule:({code})=>code};
  const {pipeline,layout}=await linkStrip(device,t,vs,ps,elements,streams,state);
  assert.equal(pipeline.vertex.module,'converted');
  assert.equal(layout[0].arrayStride,88);
  assert.deepEqual(layout[0].attributes.map(a=>a.offset),[0,64,76,28,56,12,24]);
  assert.deepEqual(layout[0].attributes.at(-1),{offset:24,format:'unorm8x4',shaderLocation:6});
  const changed=type=>elements.map(e=>e[4]===2?[0,24,type,0,2,0]:e);
  assert.throws(()=>programLayout(t,vs,ps,changed(5),streams,state),/unsupported/);
  assert.throws(()=>programLayout(t,vs,ps,elements,[{slot:0,stride:84}],state),/unsupported/);
  t.specializeShader=()=>({ok:true,reflection:{uniformBytes:0}});
  await assert.rejects(linkStrip(device,t,vs,ps,elements,streams,state),/vertex variant/);
});

test('the observed VS 1.1 and PS 2.1 pair consumes position and UV only',()=>{
  const {elements,streams,shaders}=report('depth-equal-local-trace').stop.draw;
  const vs={result:{reflection:{...shaders.vs,kind:'vertex',version:{major:1,minor:1}}}};
  const ps={result:{reflection:{...shaders.ps,kind:'pixel',version:{major:2,minor:1},colorOutputs:[0]}}};
  const t={linkShaderSemantics:()=>({ok:true})};
  const state={indexSize:2,mask:7,compare:3,cull:2};
  const resolve=()=>programLayout(t,vs,ps,elements,streams,state);
  assert.deepEqual(resolve(),[{slot:0,arrayStride:72,attributes:[
    {shaderLocation:0,offset:0,format:'float32x3'},
    {shaderLocation:1,offset:40,format:'float32x2'}]}]);
  vs.result.reflection.version.minor=0;
  assert.throws(resolve,/unsupported/);
  vs.result.reflection.version.minor=1;
  ps.result.reflection.version.major=1;
  assert.throws(resolve,/unsupported/);
});

test('inventory background accepts implicit PS 1.3 r0 only with a valid varying link',()=>{
  const elements=[[0,0,2,0,0,0],[0,12,1,0,5,0]];
  const inputs=[{usage:0,usageIndex:0,location:0},{usage:5,usageIndex:0,location:1}];
  const vs={result:{reflection:{kind:'vertex',version:{major:1,minor:1},inputs,samplers:[]}}};
  const base={kind:'pixel',version:{major:1,minor:3},colorOutputs:[],writesDepth:false,
    samplers:[0,1].map(index=>({index,type:'2d',depth:false}))};
  const t={linkShaderSemantics:()=>({ok:true,link:null})};
  const resolve=changes=>programLayout(t,vs,{result:{reflection:{...base,...changes}}},
    elements,[{slot:0,stride:20}],{indexSize:2,cull:1,compare:4,mask:7});
  assert.deepEqual(resolve(),[{slot:0,arrayStride:20,attributes:[
    {shaderLocation:0,offset:0,format:'float32x3'},{shaderLocation:1,offset:12,format:'float32x2'}]}]);
  for (const bad of [{version:{major:1,minor:2}},{version:{major:2,minor:0}},
                     {colorOutputs:[0]},{writesDepth:true},{samplers:[{type:'3d'}]}])
    assert.throws(()=>resolve(bad),/unsupported shader pair/);
  t.linkShaderSemantics=()=>({ok:false,error:'missing UV'});
  assert.throws(()=>resolve(),/missing UV/);
});

test('sampler bias vectors follow the alpha mask and clear sparse reused slots',()=>{
  const bank={F:new Uint8Array(16),I:new Uint8Array(0),B:new Uint8Array(0)};
  const bytes=new Uint8Array(64).fill(0xcd);
  const ref={kind:'pixel',floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:64,
    alphaTestOffset:16,samplerLodBiasOffset:32,samplerBiasCount:8,floatDefaults:[],intDefaults:[],boolDefaults:[]};
  const alpha={reference:100,func:4};
  const pack=(images,r=ref)=>packConstants(bytes,r,bank,640,480,alpha,images);
  const items=[{s:{index:4},bias:1.5},{s:{index:0},bias:-0.25}];
  pack(items);
  assert.deepEqual([...new Uint32Array(bytes.buffer,16,4)],[100,3,0,0]);
  assert.deepEqual([...new Float32Array(bytes.buffer,32)],[-0.25,0,0,0,1.5,0,0,0]);
  pack([{s:{index:4},bias:2}]);
  assert.deepEqual([...new Float32Array(bytes.buffer,32)],[0,0,0,0,2,0,0,0]);
  assert.throws(()=>pack(items,{...ref,samplerLodBiasOffset:16}),/layout/);
  assert.throws(()=>pack([{s:{index:8},bias:1}]),/bias/);
});

test('packed words, viewport and alpha remain within a nonzero target offset',()=>{
  const storage=new Uint8Array(64).fill(0xde),out=storage.subarray(16,48);
  const bank={F:Uint8Array.from({length:32},(_,i)=>i),I:new Uint8Array(),B:new Uint8Array()};
  const ref={floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:32,
    floatDefaults:[],intDefaults:[],boolDefaults:[]};
  assert.equal(packConstants(out,{...ref,kind:'vertex',viewportOffset:16},bank,320,200),out);
  assert.deepEqual([...new Float32Array(storage.buffer,32,4)],[320,200,0,0]);
  storage.fill(0xde,32,48);
  packConstants(out,{...ref,kind:'pixel',alphaTestOffset:16},bank,0,0,{func:6,reference:115});
  assert.deepEqual([...new Uint32Array(storage.buffer,32,4)],[115,5,0,0]);
  assert.deepEqual(out.slice(0,16),bank.F.slice(0,16));
  assert.ok(storage.slice(0,16).every(x=>x===0xde) && storage.slice(48).every(x=>x===0xde));
});

test('single-register copies preserve raw bytes at unaligned offsets and across overlap',()=>{
  const reflection={kind:'pixel',floatRegionBytes:0,intRegionBytes:16,boolRegionBytes:16,
    uniformBytes:32,floatDefaults:[],intDefaults:[],boolDefaults:[]};
  for (const offset of [0,1,4]) {
    const data=Uint8Array.from({length:48},(_,i)=>255-i);
    const bank={F:new Uint8Array(0),I:data.subarray(offset,offset+16),B:data.subarray(24,40)};
    const target=offset===0?data.subarray(4,36):new Uint8Array(32);
    const expected=Uint8Array.of(...bank.I,...bank.B);
    assert.deepEqual(packConstants(target,reflection,bank),expected);
  }
});
