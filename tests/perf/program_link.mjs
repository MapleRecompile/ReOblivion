// Manual Node comparison: first use of each state, no GPU or game assets.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {pathToFileURL} from 'node:url';
import {resolve} from 'node:path';

const [base='.',candidate='.',pipeline='../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js']=process.argv.slice(2);
await import(pathToFileURL(resolve(pipeline)));
const d9=globalThis.D3D9ShaderPipeline;
globalThis.GPUBufferUsage={UNIFORM:1,COPY_DST:2};
globalThis.GPUShaderStage={VERTEX:1,FRAGMENT:2};
const {samplers}=JSON.parse(await readFile(new URL('./fixtures/program_walk.json',import.meta.url)));
// Synthetic VS 2.0. Forward POSITION and COLOR0 to oPos and oD0.
const source=d9.compileShader(Uint32Array.of(0xfffe0200,
   0x200001f,0x80000000,0x900f0000,0x200001f,0x8000000a,0x900f0001,
   0x2000001,0xc00f0000,0x90e40000,0x2000001,0xd00f0000,0x90e40001,0xffff));
assert.ok(source.ok,source.error);
const load=dir=>import(pathToFileURL(resolve(dir,'web/gpu/programmable.mjs')));
const hosts=[await load(base),await load(candidate)];
async function measure(host,packed) {
  const counts={variants:0,modules:0,groups:0,layouts:0,pipelines:0};
  const descriptors=[];
  const device={
    createBuffer:()=>({destroy(){}}),
    createShaderModule:({code})=>{counts.modules++;return code;},
    createBindGroupLayout:({entries})=>{counts.groups++;return entries;},
    createPipelineLayout:({bindGroupLayouts})=>{counts.layouts++;return bindGroupLayouts;},
    createRenderPipelineAsync:async d=>{counts.pipelines++;descriptors.push(d);return {};}
  };
  const translator={linkShaderSemantics:()=>({ok:true}),specializeShader:(...args)=>{
    counts.variants++;
    return d9.specializeShader(...args);
  }};
  const vs={result:source,module:source.wgsl};
  const pixels=new Map();
  for (const n of new Set(samplers)) pixels.set(n,{module:'ps'+n,result:{reflection:{
    kind:'pixel',version:{major:2},colorOutputs:[0],uniformBytes:192,
    samplers:Array.from({length:n},(_,i)=>({type:'2d',textureBinding:2+2*i,samplerBinding:3+2*i}))
  }}});
  const elements=[[0,0,2,0,0,0],[0,12,packed?4:3,0,10,0]];
  const packets=samplers.map((n,i)=>({vs,ps:pixels.get(n),elements,indexSize:2,
    cull:2+(i&1),mask:7-((i>>>1)&7),stride:(packed?16:28)+4*(i>>>4),compare:4,write:true}));
  const renderer=host.programRenderer(device,{batch:true});
  const start=process.threadCpuUsage();
  for (const packet of packets) {
    const result=renderer.draw({},translator,packet);
    assert.equal(result.pending,'io');
    await result.ready;
  }
  const {user,system}=process.threadCpuUsage(start);
  assert.equal(counts.pipelines,packets.length);
  renderer.close();
  return {counts,descriptors,ms:(user+system)/1000};
}

const median=a=>a.sort((a,b)=>a-b)[a.length>>1];
for (const packed of [false,true]) {
  const times=[[],[]],ratios=[];
  let counts;
  for (let r=-3;r<13;r++) {
    const pair=[];
    for (const i of r%2?[1,0]:[0,1]) pair[i]=await measure(hosts[i],packed);
    assert.deepEqual(pair[0].descriptors,pair[1].descriptors);
    counts=pair.map(x=>x.counts);
    if (r<0) continue;
    for (let i=0;i<2;i++) times[i].push(pair[i].ms);
    ratios.push(pair[1].ms/pair[0].ms);
  }
  console.log(JSON.stringify({packed,counts,ms:times.map(median),ratio:median(ratios)}));
}
