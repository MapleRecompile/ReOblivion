// Small readback gate for the D3D9 startup profile. No game data is used.
// One source texture, an 8-bit glyph coverage mask, depth, then a second
// render pass sampling the first target. Rows are copied with explicit pitch.
const shader=`
@group(0) @binding(0) var pixels: texture_2d<f32>;
@vertex fn vs(@builtin(vertex_index) i:u32,@builtin(instance_index) layer:u32)
    -> @builtin(position) vec4f {
  let xy=array(vec2f(-1,-1),vec2f(3,-1),vec2f(-1,3));
  let depth=array(0.5,0.9,0.2,0.1);
  return vec4f(xy[i],depth[layer],1);
}
@fragment fn solid() -> @location(0) vec4f { return vec4f(1,0,0,1); }
@fragment fn image(@builtin(position) p:vec4f) -> @location(0) vec4f {
  return textureLoad(pixels,vec2i(p.xy)%vec2i(textureDimensions(pixels)),0);
}
@fragment fn glyph() -> @location(0) vec4f {
  return vec4f(0,0,1,textureLoad(pixels,vec2i(0),0).r);
}`;

async function draw(device,format,depthFormat,compressed) {
  const texture=(format,size,usage)=>device.createTexture({size,format,usage});
  const U=GPUTextureUsage;
  const target=texture(format,[8,8],U.TEXTURE_BINDING|U.RENDER_ATTACHMENT);
  const output=texture(format,[8,8],U.COPY_SRC|U.RENDER_ATTACHMENT);
  const depth=texture(depthFormat,[8,8],U.RENDER_ATTACHMENT);
  const mask=texture('r8unorm',[1,1],U.COPY_DST|U.TEXTURE_BINDING);
  const green=texture(compressed?'bc1-rgba-unorm':'rgba8unorm',compressed?[4,4]:[1,1],
    U.COPY_DST|U.TEXTURE_BINDING);
  const readback=device.createBuffer({size:8*256,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  const owned=[target,output,depth,mask,green,readback];
  try {
    device.queue.writeTexture({texture:mask},new Uint8Array([128]),{},[1,1]);
    const bytes=compressed?[224,7,0,0,0,0,0,0]:[0,255,0,255];
    device.queue.writeTexture({texture:green},new Uint8Array(bytes),{},compressed?[4,4]:[1,1]);
    const module=device.createShaderModule({code:shader});
    const blend={color:{srcFactor:'src-alpha',dstFactor:'one-minus-src-alpha'},
      alpha:{srcFactor:'one',dstFactor:'one-minus-src-alpha'}};
    function pipeline(entryPoint,useDepth=true) {
      return device.createRenderPipelineAsync({layout:'auto',vertex:{module,entryPoint:'vs'},
        fragment:{module,entryPoint,targets:[{format,...entryPoint==='glyph'?{blend}:{}}]},
        ...(useDepth?{depthStencil:{format:depthFormat,depthWriteEnabled:true,depthCompare:'less'}}:{})});
    }
    const [flat,tex,font,copy]=await Promise.all([
      pipeline('solid'),pipeline('image'),pipeline('glyph'),pipeline('image',false)]);
    const encoder=device.createCommandEncoder();
    const color=t=>[{view:t.createView(),loadOp:'clear',storeOp:'store',clearValue:[0,0,0,1]}];
    let pass=encoder.beginRenderPass({colorAttachments:color(target),
      depthStencilAttachment:{view:depth.createView(),depthLoadOp:'clear',depthClearValue:1,
        depthStoreOp:'store',...(depthFormat.includes('stencil')?{stencilReadOnly:true}:{})}});
    function triangle(pipe,layer,source) {
      pass.setPipeline(pipe);
      if (source) pass.setBindGroup(0,device.createBindGroup({layout:pipe.getBindGroupLayout(0),
        entries:[{binding:0,resource:source.createView()}]}));
      pass.draw(3,1,0,layer);
    }
    triangle(flat,0);
    triangle(tex,1,green); // behind red, must be rejected everywhere
    pass.setScissorRect(4,0,4,8);
    triangle(tex,2,green);
    pass.setScissorRect(0,4,4,4);
    triangle(font,3,mask);
    pass.end();
    pass=encoder.beginRenderPass({colorAttachments:color(output)});
    triangle(copy,0,target);
    pass.end();
    encoder.copyTextureToBuffer({texture:output},{buffer:readback,bytesPerRow:256},[8,8]);
    device.queue.submit([encoder.finish()]);
    await readback.mapAsync(GPUMapMode.READ);
    const data=new Uint8Array(readback.getMappedRange());
    for (let y=0;y<8;y++) for (let x=0;x<8;x++) {
      const p=y*256+x*4, expected=x>=4?[0,255,0,255]:y<4?[255,0,0,255]:[127,0,128,255];
      if (format==='bgra8unorm') [expected[0],expected[2]]=[expected[2],expected[0]];
      if (expected.some((v,i)=>Math.abs(data[p+i]-v)>1))
        throw Error('unexpected '+format+' pixel at '+x+','+y+' '+data.slice(p,p+4));
    }
    readback.unmap();
    return {format,depthFormat,compressed,draws:5,verifiedPixels:64};
  } finally { for (const resource of owned) resource.destroy(); }
}

export async function probeGraphics(gpu=navigator.gpu,use) {
  const adapter=await gpu?.requestAdapter();
  if (!adapter) throw Error('WebGPU adapter unavailable');
  const bc=adapter.features.has('texture-compression-bc');
  const floatFilter=adapter.features.has('float32-filterable');
  const requiredFeatures=[];
  if (bc) requiredFeatures.push('texture-compression-bc');
  if (floatFilter) requiredFeatures.push('float32-filterable');
  const device=await adapter.requestDevice({requiredFeatures});
  const errors=[], rows=[];
  device.addEventListener('uncapturederror',e=>errors.push(e.error.message));
  try {
    for (const format of ['bgra8unorm','rgba8unorm'])
      for (const depth of ['depth24plus-stencil8','depth16unorm']) {
        device.pushErrorScope('validation');
        try { rows.push(await draw(device,format,depth,bc && format==='bgra8unorm')); }
        finally {
          const error=await device.popErrorScope();
          if (error) throw Error(error.message);
        }
      }
    await device.queue.onSubmittedWorkDone();
    if (errors.length) throw Error(errors.join(','));
    const {maxTextureDimension2D,maxTextureDimension3D,maxVertexBuffers,maxVertexAttributes,
      maxColorAttachments,maxSampledTexturesPerShaderStage}=device.limits;
    const profile={rows,bc,floatFilter,fallback:adapter.info?.isFallbackAdapter??null,
      limits:{maxTextureDimension2D,maxTextureDimension3D,maxVertexBuffers,maxVertexAttributes,
        maxColorAttachments,maxSampledTexturesPerShaderStage}};
    if (!use) return profile;
    const result=await use(profile,device);
    await device.queue.onSubmittedWorkDone();
    if (errors.length) throw Error(errors.join(','));
    return result;
  } finally { device.destroy(); }
}
