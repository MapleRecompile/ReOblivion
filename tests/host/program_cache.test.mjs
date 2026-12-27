import {test} from 'node:test';
import assert from 'node:assert/strict';
import {programRenderer} from '../../web/gpu/programmable.mjs';

function setup(t) {
  for (const [name,flags] of Object.entries({GPUShaderStage:{VERTEX:1,FRAGMENT:2},GPUBufferUsage:{UNIFORM:1,COPY_DST:2},
      GPUTextureUsage:{TEXTURE_BINDING:4,COPY_DST:2}})) {
    if (globalThis[name]) continue;
    globalThis[name]=flags;
    t.after(()=>{delete globalThis[name];});
  }
  const writes=[],groups=[],textures=[],pipelines=[],passes=[];
  const pass={setPipeline(){},setBindGroup(){},setViewport(){},setVertexBuffer(){},
    setIndexBuffer(){},drawIndexed(){},end(){}};
  const device={
    createBuffer:()=>({destroy(){}}),
    createTexture(desc) {
      const row={desc,destroy(){this.destroyed=true;},createView:options=>({options})};
      textures.push(row);
      return row;
    },
    createSampler:options=>({options}),
    createBindGroup(desc){groups.push(structuredClone(desc.entries.slice(2)));return {};},
    createBindGroupLayout:({entries})=>entries,
    createPipelineLayout:({bindGroupLayouts})=>bindGroupLayouts,
    createRenderPipelineAsync:async({layout,depthStencil})=>{
      pipelines.push(depthStencil);
      assert.deepEqual(layout[0].map(e=>e.binding),[0,1,2,3]);
      assert.equal(layout[0][1].buffer.type,'uniform');
      assert.equal(layout[0][2].texture.viewDimension,s.type);
      return {getBindGroupLayout:i=>layout[i]};
    },
    createCommandEncoder:()=>({beginRenderPass:desc=>{passes.push(desc);return pass;},finish:()=>({})}),
    queue:{writeBuffer(buffer,offset,bytes){writes.push({buffer,offset,bytes:bytes.slice()});},
      writeTexture({texture},bytes,layout,size){Object.assign(texture,{bytes,layout,size});},submit(){}}
  };
  const reflection={version:{major:2},floatDefaults:[],intDefaults:[],boolDefaults:[],
    floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:16,samplers:[]};
  const vs={result:{reflection:{...reflection,kind:'vertex',inputs:[{usage:0,usageIndex:0,location:0}],
    viewportOffset:16,uniformBytes:32}}};
  const s={type:'cube',textureBinding:2,samplerBinding:3};
  const ps={result:{reflection:{...reflection,kind:'pixel',samplers:[s],colorOutputs:[0]}}};
  const bank=()=>({F:new Uint8Array(16),I:new Uint8Array(),B:new Uint8Array()});
  const packet={vs,ps,stride:12,elements:[[0,0,2,0,0,0]],images:[{image:null,s,u:'repeat',
    v:'repeat',mip:2,min:2,mag:2}],constants:{vs:bank(),ps:bank()},indexSize:2,strip:true,write:true,
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{},indices:{},offset:0,start:0,base:0,primitives:3};
  const renderer=programRenderer(device);
  const translator={linkShaderSemantics:()=>({ok:true})};
  async function draw() {
    let status=renderer.draw({},translator,packet);
    if (status.pending==='io') {
      await status.ready;
      status=renderer.draw({},translator,packet);
    }
    assert.equal(status,0);
  }
  return {draw,renderer,packet,writes,groups,textures,pipelines,passes};
}

test('an unbound programmable cube provides six opaque black faces and is released',async t=>{
  const {draw,renderer,packet,textures,groups}=setup(t);
  await draw();
  await draw();
  assert.equal(textures.length,1);
  const [cube]=textures;
  assert.deepEqual(cube.desc.size,[1,1,6]);
  assert.deepEqual(cube.size,[1,1,6]);
  assert.equal(cube.layout.rowsPerImage,1);
  assert.deepEqual([...cube.bytes],Array(6).fill([0,0,0,255]).flat());
  assert.equal(groups[0][0].resource.options.dimension,'cube');
  packet.images[0].image={};
  await assert.rejects(draw(),/bound cube/);
  renderer.close();
  assert.equal(cube.destroyed,true);
});

test('uniform reuse follows the actual shared buffer across pipeline and value changes',async t=>{
  const {draw,renderer,packet,writes,groups}=setup(t);
  await draw();
  await draw();
  assert.deepEqual(renderer.stats(),{draws:2,writes:2,bytes:48,avoidedBytes:48,groups:1});
  packet.constants.ps.F[0]=3;
  await draw();
  assert.equal(groups.length,1);
  assert.equal(writes[2].bytes[0],3);
  packet.compare=3;
  packet.constants.ps.F[0]=4;
  await draw();
  packet.compare=4;
  packet.constants.ps.F[0]=3;
  await draw();
  assert.deepEqual(writes.map(row=>row.bytes[0]),[0,0,3,4,3]);
  assert.equal(groups.length,2);
  assert.equal(writes[2].buffer,writes[4].buffer);
  packet.viewport[2]=320;
  await draw();
  assert.equal(writes.length,6);
  assert.equal(new Float32Array(writes[5].bytes.buffer)[4],320);
  assert.equal(renderer.stats().avoidedBytes+renderer.stats().bytes,6*48);
  renderer.close();
});

test('bind group reuse is invalidated by image, mip and sampler changes',async t=>{
  const {draw,renderer,packet,groups}=setup(t);
  const item=packet.images[0];
  item.s.type='2d';
  const texture=()=>({createView:options=>({options})});
  item.image={texture:texture(),lod:0};
  await draw();
  await draw();
  assert.equal(groups.length,1);
  item.image.lod=1;
  await draw();
  assert.equal(groups[1][0].resource.options.baseMipLevel,1);
  item.mag=1;
  await draw();
  assert.equal(groups[2][1].resource.options.magFilter,'nearest');
  item.image.texture=texture();
  await draw();
  assert.equal(groups.length,4);
  item.mip=0;
  await draw();
  assert.equal(groups[4][0].resource.options.mipLevelCount,1);
  assert.equal(renderer.stats().writes,2);
  renderer.close();
});

test('switching depth off separates pipelines and omits the depth attachment',async t=>{
  const {draw,renderer,packet,pipelines,passes}=setup(t);
  packet.write=false;
  for (const depth of [true,false,true]) {
    packet.depth=depth;
    await draw();
    assert.equal(!!passes.at(-1).depthStencilAttachment,depth);
  }
  assert.deepEqual(pipelines.map(Boolean),[true,false]);
  assert.equal(renderer.stats().groups,2);
  renderer.close();
});
