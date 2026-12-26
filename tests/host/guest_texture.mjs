// Test-only hook. Compare against the current guest lock, never save pixels.
export function captureUpload(target,device) {
  let image;
  const create=target.createTexture;
  target.createTexture=layout=>{
    if (image) throw Error('unverified texture');
    image=create(layout);
    return image;
  };
  return async (source,width,height,format=22,mipLevel=0,count=1)=>{
    const compressed=new Map([[0x31545844,'bc1-rgba-unorm'],[0x33545844,'bc2-rgba-unorm'],
      [0x35545844,'bc3-rgba-unorm']]).get(format);
    const block=compressed?4:1;
    const columns=Math.ceil(width/block),rows=Math.ceil(height/block);
    const pitch=columns*(compressed?(format===0x31545844?8:16):4);
    if (!image || source.length!==pitch*rows) throw Error('guest texture sequence');
    const gpu=image.texture;
    if (Math.max(1,gpu.width>>mipLevel)!==width || Math.max(1,gpu.height>>mipLevel)!==height ||
        gpu.format!==(compressed??'bgra8unorm') || gpu.mipLevelCount!==count)
      throw Error('source texture layout');
    const stride=Math.ceil(pitch/256)*256;
    const out=device.createBuffer({size:stride*rows,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    try {
      const cmd=device.createCommandEncoder();
      cmd.copyTextureToBuffer({texture:gpu,mipLevel},{buffer:out,bytesPerRow:stride},[columns*block,rows*block]);
      device.queue.submit([cmd.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint8Array(out.getMappedRange());
      for (let y=0;y<rows;y++) {
        const row=source.subarray(y*pitch,(y+1)*pitch);
        if (row.some((b,i)=>data[y*stride+i]!==(format===22 && (i&3)===3?255:b))) throw Error('guest texture readback');
      }
      out.unmap();
      if (mipLevel+1===count) image=undefined;
    } finally { out.destroy(); }
  };
}

// Exercise real guest allocations only after startup timing and network accounting.
export function captureTargets(target,device) {
  const textures=[],create=target.createRenderTexture;
  target.createRenderTexture=layout=>{
    const image=create(layout);
    if (image?.texture) textures.push(image.texture);
    return image;
  };
  return async ()=>{
    const usage=GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_SRC;
    if (textures.length!==3 || new Set(textures).size!==3 ||
        textures.some(t=>t.width!==640 || t.height!==480 || t.mipLevelCount!==1 ||
          t.format!=='bgra8unorm' || (t.usage&usage)!==usage)) throw Error('target allocation');
    const out=device.createBuffer({size:6*256,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    device.pushErrorScope('validation');
    try {
      const cmd=device.createCommandEncoder();
      const clear=(t,clearValue)=>cmd.beginRenderPass({colorAttachments:[
        {view:t.createView(),loadOp:'clear',storeOp:'store',clearValue}
      ]}).end();
      const colors=[0x40ff0000,0x8000ff00,0xff0000ff];
      textures.forEach((texture,i)=>{
        if (target.clear(1,colors[i],1,0,{texture,mip:0,opaque:false})!==0)
          throw Error('target clear');
      });
      const corners=[[0,0],[639,479]];
      textures.forEach((texture,i)=>corners.forEach(([x,y],j)=>
        cmd.copyTextureToBuffer({texture,origin:[x,y,0]},{buffer:out,offset:(2*i+j)*256},[1,1,1])));
      for (const t of textures) clear(t,[0,0,0,0]);
      device.queue.submit([cmd.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const bytes=new Uint8Array(out.getMappedRange());
      for (let i=0;i<6;i++) {
        const pixel=new DataView(bytes.buffer).getUint32(i*256,true);
        if (pixel!==colors[i>>1]) throw Error('target readback '+i);
      }
      out.unmap();
      return 6;
    } finally {
      out.destroy();
      const error=await device.popErrorScope();
      if (error) throw Error(error.message);
    }
  };
}

// Prove both attachments with a read-only depth/stencil test. Only the
// separate scratch color image is written. No guest draw or timing credit.
export async function verifyDepth(target,device) {
  const view=target.depthView();
  if (!view) throw Error('no implicit depth surface');
  const color=device.createTexture({size:[640,480],format:'rgba8unorm',
    usage:GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.COPY_SRC});
  const out=device.createBuffer({size:1024,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  device.pushErrorScope('validation');
  try {
    const module=device.createShaderModule({code:`
      @vertex fn vs(@builtin(vertex_index) i:u32)->@builtin(position) vec4f {
        let p=array<vec2f,3>(vec2f(-1,-1),vec2f(3,-1),vec2f(-1,3));
        return vec4f(p[i%3u],select(1.,0.5,i>=3u),1.);
      }
      @fragment fn fs()->@location(0) vec4f {return vec4f(1.,0.,0.,1.);}
    `});
    const pipeline=await device.createRenderPipelineAsync({
      layout:'auto',vertex:{module,entryPoint:'vs'},
      fragment:{module,entryPoint:'fs',targets:[{format:'rgba8unorm'}]},
      depthStencil:{format:'depth24plus-stencil8',depthWriteEnabled:false,depthCompare:'equal',
        stencilFront:{compare:'equal'},stencilBack:{compare:'equal'},stencilWriteMask:0}
    });
    const enc=device.createCommandEncoder();
    const pass=enc.beginRenderPass({
      colorAttachments:[{view:color.createView(),loadOp:'clear',storeOp:'store',clearValue:[0,0,0,0]}],
      depthStencilAttachment:{view,depthReadOnly:true,stencilReadOnly:true}
    });
    pass.setPipeline(pipeline);
    // Two witnesses at opposite corners, and two negative controls.
    const samples=[[0,0,0,0],[639,479,0,0],[639,0,1,0],[0,479,0,3]];
    for (const [x,y,ref,first] of samples) {
      pass.setScissorRect(x,y,1,1);
      pass.setStencilReference(ref);
      pass.draw(3,1,first);
    }
    pass.end();
    samples.forEach(([x,y],i)=>enc.copyTextureToBuffer({texture:color,origin:[x,y]},
      {buffer:out,offset:i*256},[1,1]));
    device.queue.submit([enc.finish()]);
    await out.mapAsync(GPUMapMode.READ);
    const pixels=new DataView(out.getMappedRange());
    for (let i=0;i<samples.length;i++)
      if (pixels.getUint32(256*i,true)!==(i<2?0xff0000ff:0)) throw Error('depth or stencil mismatch '+i);
    out.unmap();
    return samples.length;
  } finally {
    color.destroy();
    out.destroy();
    const error=await device.popErrorScope();
    if (error) throw Error(error.message);
  }
}
