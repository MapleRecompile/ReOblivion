import {test} from 'node:test';
import assert from 'node:assert/strict';
import {programRenderer} from '../../web/gpu/programmable.mjs';

function setup(t) {
  for (const [name,flags] of Object.entries({GPUBufferUsage:{UNIFORM:1,COPY_DST:2},
      GPUTextureUsage:{TEXTURE_BINDING:4,COPY_DST:2}})) {
    if (globalThis[name]) continue;
    globalThis[name]=flags;
    t.after(()=>{delete globalThis[name];});
  }
  const writes=[],groups=[],textures=[];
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
    createRenderPipelineAsync:async()=>({getBindGroupLayout:()=>({})}),
    createCommandEncoder:()=>({beginRenderPass:()=>pass,finish:()=>({})}),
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
  return {draw,renderer,packet,writes,groups,textures};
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
