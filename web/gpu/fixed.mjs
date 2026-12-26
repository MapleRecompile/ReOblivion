// D3D9 row-vector matrices occupy WGSL columns. Multiplying them in
// reverse order applies world, view and projection without a CPU transpose.
const code=`
struct State {
  world:mat4x4f, view:mat4x4f, projection:mat4x4f,
  diffuse:vec4f, viewport:vec4f
}
@group(0) @binding(0) var<uniform> state:State;
@vertex fn vs(@location(0) position:vec3f)->@builtin(position) vec4f {
  let world=state.world*vec4f(position,1.);
  let clip=state.projection*(state.view*world);
  // D3D9 pixel centers are at integer window coordinates.
  return vec4f(clip.xy+vec2f(1.,-1.)*clip.w/state.viewport.zw,clip.zw);
}
@fragment fn fs()->@location(0) vec4f {return state.diffuse;}
`;
const comparisons=[null,'never','less','equal','less-equal','greater','not-equal','greater-equal','always'];

export function fixedRenderer(device) {
  const pipelines=new Map(),data=new Float32Array(56);
  const uniform=device.createBuffer({size:data.byteLength,usage:GPUBufferUsage.UNIFORM|GPUBufferUsage.COPY_DST});
  const module=device.createShaderModule({code});
  function prepare({blend,cull,compare,mask,write}) {
    const key=[blend,cull,compare,mask,write].join('/');
    if (pipelines.has(key)) return pipelines.get(key);
    const component={srcFactor:'src-alpha',dstFactor:'one-minus-src-alpha'};
    const row={};
    pipelines.set(key,row);
    row.ready=device.createRenderPipelineAsync({
      layout:'auto',
      vertex:{module,entryPoint:'vs',buffers:[{arrayStride:20,
        attributes:[{shaderLocation:0,offset:0,format:'float32x3'}]}]},
      fragment:{module,entryPoint:'fs',targets:[{format:'bgra8unorm',writeMask:mask,
        blend:blend?{color:component,alpha:component}:undefined}]},
      primitive:{topology:'triangle-list',frontFace:'cw',cullMode:[null,'none','front','back'][cull]},
      depthStencil:{format:'depth24plus-stencil8',depthWriteEnabled:write,depthCompare:comparisons[compare]}
    }).then(pipeline=>{
      row.bind=device.createBindGroup({layout:pipeline.getBindGroupLayout(0),
        entries:[{binding:0,resource:{buffer:uniform}}]});
      row.pipeline=pipeline;
    });
    return row;
  }
  function draw(target,packet,query) {
    const row=prepare(packet);
    if (!row.pipeline) return {pending:'io',ready:row.ready};
    const {viewport,world,view,projection,diffuse,vertices,indices,indexSize,offset,start,base,primitives}=packet;
    data.set(world);
    data.set(view,16);
    data.set(projection,32);
    data.set(diffuse,48);
    data.set(viewport.slice(0,4),52);
    // Submit before the next queue write can change a dynamic range.
    device.queue.writeBuffer(uniform,0,data);
    const encoder=device.createCommandEncoder();
    const pass=encoder.beginRenderPass({
      occlusionQuerySet:query?.set,
      colorAttachments:[{view:target.rtv,loadOp:'load',storeOp:'store'}],
      depthStencilAttachment:{view:target.dsv,depthLoadOp:'load',depthStoreOp:'store',
        stencilLoadOp:'load',stencilStoreOp:'store'}
    });
    pass.setPipeline(row.pipeline);
    pass.setBindGroup(0,row.bind);
    pass.setViewport(...viewport);
    pass.setVertexBuffer(0,vertices.buffer,offset);
    pass.setIndexBuffer(indices.buffer,indexSize===2?'uint16':'uint32');
    if (query) pass.beginOcclusionQuery(query.index);
    pass.drawIndexed(primitives*3,1,start,base);
    if (query) pass.endOcclusionQuery();
    pass.end();
    device.queue.submit([encoder.finish()]);
    return 0;
  }
  return {draw,close:()=>uniform.destroy()};
}
