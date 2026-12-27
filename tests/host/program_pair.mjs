import '/d9wg.js';
import {shaderCompiler} from '/shaders.mjs';
import {linkStrip,packConstants} from '/programmable.mjs';

async function verify(device) {
  const translator=globalThis.D3D9ShaderPipeline;
  const compiler=shaderCompiler(translator,device);
  const draw=await (await fetch('/draw')).json();
  async function prepare(stage) {
    const tokens=new Uint32Array(await (await fetch('/'+stage)).arrayBuffer());
    let row=compiler.prepare(tokens);
    if (row.pending==='io') {
      await row.ready;
      row=compiler.prepare(tokens);
    }
    if (row.pending) throw Error(row.pending);
    const expected=draw.shaders[stage],reflection=row.result.reflection;
    for (const key of ['inputs','samplers','uniformBytes'])
      if (JSON.stringify(reflection[key])!==JSON.stringify(expected[key])) throw Error(stage+' '+key);
    return row;
  }
  const vs=await prepare('vs'),ps=await prepare('ps');
  const state={format:'bgra8unorm',cull:draw.render[22],mask:draw.render[168],
    compare:draw.render[23],write:!!draw.render[14],indexSize:2};
  const {pipeline,layout}=await linkStrip(device,translator,vs,ps,draw.elements,draw.streams,state);
  const size=32,entries=[];
  function buffer(data,usage) {
    const b=device.createBuffer({size:data.byteLength,usage:usage|GPUBufferUsage.COPY_DST});
    device.queue.writeBuffer(b,0,data);
    return b;
  }
  function uniform(binding,row,values) {
    const r=row.result.reflection;
    const constants=new Float32Array(r.floatRegionBytes/4);
    for (const [reg,data] of values) constants.set(data,reg*4);
    const packed=packConstants(new Uint8Array(r.uniformBytes),r,
      {F:new Uint8Array(constants.buffer),I:new Uint8Array(256),B:new Uint8Array(64)},size,size);
    entries.push({binding,resource:{buffer:buffer(packed,GPUBufferUsage.UNIFORM)}});
  }
  uniform(0,vs,[[0,[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]],
    [13,[0,0,1,0]],[17,[0,0,1,2]],[18,[0,1,0,2]]]);
  uniform(1,ps,[[1,[1,0,0,1]]]);
  const sampler=device.createSampler();
  for (const s of ps.result.reflection.samplers) {
    const texture=device.createTexture({size:[1,1],format:'rgba8unorm',
      usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
    const pixel=s.index===1?[128,128,255,255]:[255,255,255,255];
    device.queue.writeTexture({texture},Uint8Array.from(pixel),{},[1,1]);
    entries.push({binding:s.textureBinding,resource:texture.createView()},
      {binding:s.samplerBinding,resource:sampler});
  }
  const group=device.createBindGroup({layout:pipeline.getBindGroupLayout(0),entries});
  const vertices=buffer(new Float32Array([[-.8,-.8],[.8,-.8],[0,.8]].flatMap(([x,y])=>
    [x,y,.5, 0,0,1, 0,1,0,1, .5,.5, 1,0,0, 0,1,0])),GPUBufferUsage.VERTEX);
  // Include opposite winding with a degenerate join so only one face passes culling.
  const indices=buffer(new Uint16Array([0,1,2,2,1,0]),GPUBufferUsage.INDEX);
  const color=device.createTexture({size:[size,size],format:state.format,
    usage:GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.COPY_SRC});
  const depth=device.createTexture({size:[size,size],format:'depth24plus-stencil8',
    usage:GPUTextureUsage.RENDER_ATTACHMENT});
  const output=device.createBuffer({size:512,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  const enc=device.createCommandEncoder();
  const pass=enc.beginRenderPass({colorAttachments:[{view:color.createView(),loadOp:'clear',
    clearValue:[0,0,1,1],storeOp:'store'}],depthStencilAttachment:{view:depth.createView(),
    depthLoadOp:'clear',depthClearValue:1,depthStoreOp:'store',stencilLoadOp:'clear',stencilStoreOp:'store'}});
  pass.setPipeline(pipeline);
  pass.setBindGroup(0,group);
  pass.setVertexBuffer(0,vertices);
  pass.setIndexBuffer(indices,'uint16');
  pass.drawIndexed(6);
  pass.end();
  for (const [offset,origin] of [[0,[16,16]],[256,[0,0]]])
    enc.copyTextureToBuffer({texture:color,origin},{buffer:output,offset,bytesPerRow:256},[1,1]);
  device.queue.submit([enc.finish()]);
  await output.mapAsync(GPUMapMode.READ);
  const pixels=new DataView(output.getMappedRange());
  const result={layout,center:pixels.getUint32(0,true).toString(16),
    outside:pixels.getUint32(256,true).toString(16),modules:compiler.stats().modules};
  output.unmap();
  return result;
}

let device;
try {
  const adapter=await navigator.gpu.requestAdapter();
  device=await adapter.requestDevice();
  device.pushErrorScope('validation');
  const result=await verify(device);
  const error=await device.popErrorScope();
  if (error) throw Error(error.message);
  postMessage(result);
} catch (e) {
  postMessage({error:String(e).slice(0,800)});
} finally {device?.destroy();}
