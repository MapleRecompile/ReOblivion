import {blendComponent} from './programmable.mjs';
import {attachmentView} from './texture.mjs';

// D3D9 row-vector matrices occupy WGSL columns. Multiplying them in
// reverse order applies world, view and projection without a CPU transpose.
const code=`
struct State {
  world:mat4x4f, view:mat4x4f, projection:mat4x4f,
  diffuse:vec4f, viewport:vec4f,
  ambient:vec4f, direct:vec4f, emissive:vec4f, toward:vec4f, normalMatrix:mat3x3f,
  secondDirect:vec4f, secondToward:vec4f,
  uvAxes:vec4f, uvOffset:vec2f, alphaTest:vec2u
}
@group(0) @binding(0) var<uniform> state:State;
@group(1) @binding(0) var source:texture_2d<f32>;
@group(1) @binding(1) var filtering:sampler;
struct Vertex { @builtin(position) pos:vec4f, @location(0) uv:vec2f, @location(1) color:vec4f }
fn project(position:vec3f,uv:vec2f,color:vec4f)->Vertex {
  let world=state.world*vec4f(position,1.);
  let clip=state.projection*(state.view*world);
  // D3D9 pixel centers are at integer window coordinates.
  let tex=uv.x*state.uvAxes.xy+uv.y*state.uvAxes.zw+state.uvOffset.xy;
  return Vertex(vec4f(clip.xy+vec2f(1.,-1.)*clip.w/state.viewport.zw,clip.zw),tex,color);
}
@vertex fn vs(@location(0) position:vec3f,@location(1) uv:vec2f)->Vertex {
  return project(position,uv,state.diffuse);
}
fn shade(position:vec3f,uv:vec2f,normal:vec3f,color:vec4f)->Vertex {
  var rgb=color.rgb;
  if (state.direct.w>0.) {
    var n=state.normalMatrix*normal;
    if (state.toward.w>0. && dot(n,n)>0.) { n=normalize(n); }
    let light=state.ambient.xyz+state.direct.xyz*max(dot(n,state.toward.xyz),0.)
      +state.secondDirect.xyz*max(dot(n,state.secondToward.xyz),0.);
    rgb=clamp(rgb*light+state.emissive.xyz,vec3f(0.),vec3f(1.));
  }
  return project(position,uv,vec4f(rgb,color.a));
}
@vertex fn normals(@location(0) position:vec3f,@location(1) uv:vec2f,
                   @location(2) normal:vec3f)->Vertex {
  return shade(position,uv,normal,state.diffuse);
}
@vertex fn ambientOnly(@location(0) position:vec3f,@location(1) uv:vec2f)->Vertex {
  return shade(position,uv,vec3f(0.),state.diffuse);
}
@vertex fn diffuseOnly(@location(0) position:vec3f,@location(1) uv:vec2f,
                       @location(3) bgra:vec4f)->Vertex {
  return shade(position,uv,vec3f(0.),bgra.bgra);
}
@vertex fn colored(@location(0) position:vec3f,@location(1) uv:vec2f,
                   @location(2) normal:vec3f,@location(3) bgra:vec4f)->Vertex {
  return shade(position,uv,normal,bgra.bgra);
}
@fragment fn fs(in:Vertex)->@location(0) vec4f {return in.color;}
@fragment fn textured(in:Vertex)->@location(0) vec4f {
  return textureSample(source,filtering,in.uv)*in.color;
}
// Test the final stage alpha before color blending or depth writes.
// The comparison mask uses bits 1, 2 and 4 for less, equal and greater.
fn tested(color:vec4f)->vec4f {
  let a8=u32(clamp(color.a,0.,1.)*255.+0.5);
  let ref8=state.alphaTest.x;
  let relation=select(select(4u,1u,a8<ref8),2u,a8==ref8);
  if ((state.alphaTest.y & relation)==0u) { discard; }
  return color;
}
@fragment fn fsTest(in:Vertex)->@location(0) vec4f {return tested(in.color);}
@fragment fn texturedTest(in:Vertex)->@location(0) vec4f {
  return tested(textureSample(source,filtering,in.uv)*in.color);
}
`;
const comparisons=[null,'never','less','equal','less-equal','greater','not-equal','greater-equal','always'];

export function fixedRenderer(device,{batch=false}={}) {
  const byFormat=new Map(),renderViews=new WeakMap(),data=new Float32Array(100);
  const words=new Uint32Array(data.buffer);
  // Keep each draw's constants intact until submit, even if the guest
  // rewrites every field between draws. Slices are relative to one pass.
  const alignment=device.limits?.minUniformBufferOffsetAlignment??256;
  const stride=batch?Math.ceil(data.byteLength/alignment)*alignment:data.byteLength;
  const capacity=batch?64:1;
  const staging=batch?new Float32Array(stride*capacity/4):data;
  const uniform=device.createBuffer({size:staging.byteLength,usage:GPUBufferUsage.UNIFORM|GPUBufferUsage.COPY_DST});
  const used=new Set();
  let open;
  function flush(resource) {
    if (!open || (resource && !used.has(resource))) return;
    open.pass.end();
    const bytes=(open.count-1)*stride+data.byteLength;
    device.queue.writeBuffer(uniform,0,staging.buffer,0,bytes);
    device.queue.submit([open.encoder.finish()]);
    used.clear();
    open=undefined;
  }
  function binding(pipeline,slot) {
    return device.createBindGroup({layout:pipeline.getBindGroupLayout(0),
      entries:[{binding:0,resource:{buffer:uniform,offset:slot*stride,size:data.byteLength}}]});
  }
  const module=device.createShaderModule({code});
  const samplers=new Map();
  const address=[null,'repeat','mirror-repeat','clamp-to-edge'];
  function sampler(filter,repeat,mip) {
    const fallback=repeat?1:3;
    const {u=fallback,v=fallback,min=2,mag=2}=filter??{};
    const key=u|(v<<2)|(min<<4)|(mag<<6)|((mip===2)<<8);
    if (!samplers.has(key)) samplers.set(key,device.createSampler({
      addressModeU:address[u],addressModeV:address[v],minFilter:min===2?'linear':'nearest',
      magFilter:mag===2?'linear':'nearest',mipmapFilter:mip===2?'linear':'nearest'}));
    return samplers.get(key);
  }
  function prepare({depth=true,rasterBias,alphaTest,blend,cull,compare,mask,write,image,colored,colorOnly,normalOnly,strip,indexSize,color,lighting},sampleCount) {
    const format=color?color.texture.format:'bgra8unorm';
    // Preserve the opaque alpha initialized by Clear for XRGB targets.
    if (color?.opaque) mask&=7;
    const stride=colorOnly?24:colored?36:normalOnly?32:20;
    // A packed-color declaration can select material lighting. In that case
    // retain the UV offset but leave the packed color attribute unused.
    const useColor=colored && !lighting?.material;
    // Pack the validated fixed-function states without allocating a string
    // per draw. Keep unusual inputs on the original, non-truncating key.
    let pipelines=byFormat.get(format);
    if (!pipelines) byFormat.set(format,pipelines=new Map());
    const src=blend?.src,dst=blend?.dst,stripSize=strip?indexSize:0;
    const packed=!rasterBias && typeof depth==='boolean' && typeof write==='boolean' &&
      Number.isInteger(cull) && cull>=1 && cull<=3 && Number.isInteger(compare) && compare>=1 && compare<=8 &&
      Number.isInteger(mask) && mask>=0 && mask<=15 && (!strip || indexSize===2 || indexSize===4) &&
      (!blend || (Number.isInteger(src) && src>=1 && src<=10 && Number.isInteger(dst) && dst>=1 && dst<=10));
    // Bits 0..15 hold blend factors, mask and depth comparison. The stride
    // is one of 20,24,32,36. Bit 28 selects packed vertex color.
    const key=packed?(src | dst<<4 | mask<<8 | compare<<12 | cull<<16 | stripSize<<18 |
      (stride/4)<<21 | depth<<25 | write<<26 | !!alphaTest<<27 | !!useColor<<28 | !!image<<29 | (sampleCount===4)<<30):
      [depth,src,dst,cull,compare,mask,write,!!alphaTest,!!image,stride,!!useColor,stripSize,sampleCount,rasterBias?.depthBias,rasterBias?.depthBiasSlopeScale].join('/');
    const existing=pipelines.get(key);
    if (existing) return existing;
    const component=blendComponent(blend);
    const row={views:new WeakMap()};
    pipelines.set(key,row);
    row.ready=device.createRenderPipelineAsync({
      layout:'auto',multisample:{count:sampleCount},
      vertex:{module,entryPoint:colorOnly?(useColor?'diffuseOnly':'ambientOnly'):useColor?'colored':(normalOnly || colored)?'normals':'vs',buffers:[{arrayStride:stride,
        attributes:[{shaderLocation:0,offset:0,format:'float32x3'},
          {shaderLocation:1,offset:stride-8,format:'float32x2'},
          ...(!colorOnly && (colored || normalOnly))?[{shaderLocation:2,offset:12,format:'float32x3'}]:[],
          ...useColor?[{shaderLocation:3,offset:stride-12,format:'unorm8x4'}]:[]]}]},
      fragment:{module,entryPoint:(image?'textured':'fs')+(alphaTest?'Test':''),targets:[{format,writeMask:mask,
        blend:blend?{color:component,alpha:component}:undefined}]},
      primitive:{topology:strip?'triangle-strip':'triangle-list',
        stripIndexFormat:strip?(indexSize===2?'uint16':'uint32'):undefined,frontFace:'cw',cullMode:[null,'none','front','back'][cull]},
      depthStencil:depth?{format:'depth24plus-stencil8',depthWriteEnabled:write,depthCompare:comparisons[compare],...rasterBias}:undefined
    }).then(pipeline=>{
      row.bind=[binding(pipeline,0)];
      row.pipeline=pipeline;
    });
    return row;
  }
  function draw(target,packet,query) {
    const row=prepare(packet,packet.color?1:target.sampleCount??1);
    if (!row.pipeline) return {pending:'io',ready:row.ready};
    const {viewport,world,view,projection,diffuse,vertices,indices,indexSize,offset,start,base,primitives}=packet;
    data.set(world);
    data.set(view,16);
    data.set(projection,32);
    data.set(diffuse,48);
    const {lighting,repeat=false,mipFilter=0}=packet;
    data[63]=lighting?1:0;
    if (lighting) {
      data.set(lighting.ambient,56);
      data.set(lighting.direct,60);
      data.set(lighting.emissive,64);
      data.set(lighting.toward,68);
      data[71]=lighting.normalize?1:0;
      data.set(lighting.normal,72);
      if (lighting.second) {
        data.set(lighting.second.direct,84);
        data.set(lighting.second.toward,88);
      } else data.fill(0,84,92);
    }
    // D3DTTFF_COUNT2 with a two-component vertex attribute uses
    // (u,v,1) and the first two columns of the stage-zero matrix.
    const uv=packet.textureTransform;
    data[92]=uv?.[0]??1;data[93]=uv?.[1]??0;
    data[94]=uv?.[4]??0;data[95]=uv?.[5]??1;
    data[96]=uv?.[8]??0;data[97]=uv?.[9]??0;
    if (packet.alphaTest) {
      words[98]=packet.alphaTest.reference;
      words[99]=packet.alphaTest.func-1;
    }
    data.set(viewport.slice(0,4),52);
    const {color}=packet;
    let rtv=target.rtv;
    if (color) {
      rtv=renderViews.get(color);
      if (!rtv) {
        rtv=attachmentView(color);
        renderViews.set(color,rtv);
      }
    }
    const dsv=packet.depth===false?undefined:target.dsv;
    if (open && (query || open.rtv!==rtv || open.dsv!==dsv)) flush();
    if (!open) {
      const encoder=device.createCommandEncoder();
      const pass=encoder.beginRenderPass({
        occlusionQuerySet:query?.set,
        colorAttachments:[{view:rtv,loadOp:'load',storeOp:'store'}],
        depthStencilAttachment:!dsv?undefined:{view:dsv,depthLoadOp:'load',depthStoreOp:'store',
          stencilLoadOp:'load',stencilStoreOp:'store'}
      });
      open={encoder,pass,rtv,dsv,count:0,scissor:false};
      if (color) used.add(color.texture);
    }
    const {pass}=open,slot=open.count++;
    if (batch) {
      staging.set(data,slot*stride/4);
      used.add(vertices.buffer);
      used.add(indices.buffer);
      if (packet.image) used.add(packet.image.texture);
    }
    pass.setPipeline(row.pipeline);
    pass.setBindGroup(0,row.bind[slot]??=binding(row.pipeline,slot));
    if (packet.image) {
      const {texture,lod}=packet.image;
      const filtering=sampler(packet.filter,repeat,mipFilter);
      let cached=row.views.get(texture);
      if (cached?.lod!==lod || cached.filtering!==filtering || cached.mipFilter!==mipFilter) {
        // MIPFILTER=NONE restricts the view to the currently selected LOD.
        const view=texture.createView({baseMipLevel:lod,mipLevelCount:mipFilter?undefined:1});
        const group=device.createBindGroup({layout:row.pipeline.getBindGroupLayout(1),
          entries:[{binding:0,resource:view},{binding:1,resource:filtering}]});
        cached={group,lod,filtering,mipFilter};
        row.views.set(texture,cached);
      }
      pass.setBindGroup(1,cached.group);
    }
    pass.setViewport(...viewport);
    if (packet.scissor) pass.setScissorRect(...packet.scissor);
    else if (open.scissor) pass.setScissorRect(0,0,color?.width??target.width,color?.height??target.height);
    open.scissor=!!packet.scissor;
    pass.setVertexBuffer(0,vertices.buffer,offset);
    pass.setIndexBuffer(indices.buffer,indexSize===2?'uint16':'uint32');
    if (query) pass.beginOcclusionQuery(query.index);
    pass.drawIndexed(packet.strip?primitives+2:primitives*3,1,start,base);
    if (query) pass.endOcclusionQuery();
    if (query || open.count===capacity) flush();
    return 0;
  }
  return {draw,flush,close(){flush();uniform.destroy();}};
}
