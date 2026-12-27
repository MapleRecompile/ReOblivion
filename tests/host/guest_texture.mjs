// Test-only hook. Compare against the current guest lock, never save pixels.
export function captureUpload(target,device,cubes=false) {
  let image;
  const create=target.createTexture;
  target.createTexture=layout=>{
    if (image) throw Error('unverified texture');
    image=create(layout);
    return image;
  };
  const verify=async (source,width,height,format=22,mipLevel=0,count=1,face)=>{
    if ((face!==undefined && (!cubes || face<0 || face>=6)) ||
        image?.texture.depthOrArrayLayers!==(face===undefined?1:6)) throw Error('unexpected texture layers');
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
      cmd.copyTextureToBuffer({texture:gpu,mipLevel,origin:[0,0,face??0]},{buffer:out,bytesPerRow:stride},[columns*block,rows*block]);
      device.queue.submit([cmd.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint8Array(out.getMappedRange());
      for (let y=0;y<rows;y++) {
        const row=source.subarray(y*pitch,(y+1)*pitch);
        if (row.some((b,i)=>data[y*stride+i]!==(format===22 && (i&3)===3?255:b))) throw Error('guest texture readback');
      }
      out.unmap();
      if (face!==undefined) verify.faces++;
      if (mipLevel+1===count && (face===undefined || face===5)) image=undefined;
    } finally { out.destroy(); }
  };
  return Object.assign(verify,{cubes,faces:0});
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
export async function verifyDepth(target,device,width=640,height=480,half=false) {
  const view=target.depthView();
  if (!view) throw Error('no depth surface');
  const color=device.createTexture({size:[width,height],format:'rgba8unorm',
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
    const match=half?3:0;
    const samples=[[0,0,0,match],[width-1,height-1,0,match],[width-1,0,1,match],[0,height-1,0,3-match]];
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

// Resolve occlusion for the real guest passes. Do not replay or recolor the
// primitives. A zero-alpha draw can still pass raster and depth tests.
export function captureDraws(target,device,layers=false,canvas) {
  const count=canvas?10:layers?5:2,packets=[],size=16+(canvas?2452:count*92);
  const present=target.present;
  let intermediate,frame;
  if (canvas) target.present=()=>{
    if (frame || packets.length!==10) throw Error('unexpected Present');
    const status=present();
    if (status) return status;
    // Capture the exact swap texture in this turn before the browser can
    // advance the canvas. No presentation or rendering is synthesized here.
    const pixels=640*480;
    frame=device.createBuffer({size:pixels*12,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    const enc=device.createCommandEncoder();
    const images=[canvas.getContext('webgpu').getCurrentTexture(),target.colorTexture(),intermediate];
    images.forEach((texture,i)=>enc.copyTextureToBuffer({texture},
      {buffer:frame,bytesPerRow:2560,offset:i*pixels*4},[640,480]));
    device.queue.submit([enc.finish()]);
    return 0;
  };
  const create=target.createBuffer,submit=target.drawIndexed,uploads=[];
  const set=device.createQuerySet({type:'occlusion',count:2});
  let index=0;
  target.createBuffer=(indices,size)=>{
    const gpu=create(indices,size);
    if (!gpu?.buffer) return gpu;
    const upload=gpu.upload;
    gpu.upload=(offset,bytes)=>{
      uploads.push({gpu,offset,bytes:bytes.slice()});
      upload(offset,bytes);
    };
    return gpu;
  };
  target.drawIndexed=packet=>{
    const status=submit(packet,index<2?{set,index}:undefined);
    if (!status) {
      packets.push(packet);
      index++;
      if (canvas && index===5) {
        intermediate=device.createTexture({format:'bgra8unorm',size:[640,480],
          usage:GPUTextureUsage.COPY_DST|GPUTextureUsage.COPY_SRC});
        const enc=device.createCommandEncoder();
        enc.copyTextureToTexture({texture:target.colorTexture()},{texture:intermediate},[640,480]);
        device.queue.submit([enc.finish()]);
      }
    }
    return status;
  };
  return async()=>{
    target.drawIndexed=submit;
    target.createBuffer=create;
    target.present=present;
    if (index!==count || uploads.length!==count*2) throw Error('draw capture count');
    const resolved=device.createBuffer({size:16,usage:GPUBufferUsage.QUERY_RESOLVE|GPUBufferUsage.COPY_SRC});
    const out=device.createBuffer({size,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    try {
      const enc=device.createCommandEncoder();
      enc.resolveQuerySet(set,0,2,resolved,0);
      enc.copyBufferToBuffer(resolved,0,out,0,16);
      let pos=16;
      for (const {gpu,offset,bytes} of uploads) {
        enc.copyBufferToBuffer(gpu.buffer,offset,out,pos,bytes.length);
        pos+=bytes.length;
      }
      if (pos!==size) throw Error('geometry payload size');
      device.queue.submit([enc.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint8Array(out.getMappedRange()),view=new DataView(data.buffer);
      for (let i=0;i<2;i++) if (!view.getBigUint64(i*8,true)) throw Error('occluded draw '+i);
      pos=16;
      for (const {bytes} of uploads) {
        if (bytes.some((v,i)=>v!==data[pos+i])) throw Error('GPU vertex or index mismatch');
        pos+=bytes.length;
      }
      out.unmap();
      const result={visibleDraws:2,verifiedGeometry:pos-16};
      if (layers) Object.assign(result,await verifyLayers(device,intermediate??target.colorTexture(),packets.slice(3,5)));
      if (canvas) {
        await frame.mapAsync(GPUMapMode.READ);
        const data=new Uint32Array(frame.getMappedRange()),pixels=640*480;
        let changed=0;
        for (let i=0;i<pixels;i++) {
          if (data[i]!==data[pixels+i]) throw Error('Present copy mismatch '+i);
          if ((data[i]^data[2*pixels+i])&0xffffff) changed++;
        }
        frame.unmap();
        if (!changed) throw Error('missing second half of frame');
        result.canvasPixels=pixels;
        result.changedPixels=changed;
      }
      return result;
    } finally {
      intermediate?.destroy();
      frame?.destroy();
      resolved.destroy();
      out.destroy();
      set.destroy();
    }
  };
}

// Invert the two axis-aligned guest quads at integer D3D9 sample centers.
// Their source mips were separately verified against the original DDS bytes.
async function verifyLayers(device,color,packets) {
  const images=[color,...packets.map(p=>p.image.texture)];
  const bytes=images.reduce((sum,t)=>sum+t.width*t.height*4,0);
  const out=device.createBuffer({size:bytes,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  try {
    const enc=device.createCommandEncoder();
    let offset=0;
    const offsets=images.map(texture=>{
      const {width,height}=texture,start=offset;
      if (texture.format!=='bgra8unorm' || width%64) throw Error('layer format');
      enc.copyTextureToBuffer({texture},{buffer:out,offset,bytesPerRow:width*4},[width,height]);
      offset+=width*height*4;
      return start;
    });
    device.queue.submit([enc.finish()]);
    await out.mapAsync(GPUMapMode.READ);
    const data=new Uint8Array(out.getMappedRange());
    function tap(layer,x,y) {
      const {world,projection}=packets[layer];
      const localX=(x-320)*world[13]/(320*projection[0])-world[12];
      const localY=world[14]-(240-y)*world[13]/(240*projection[5]);
      if (localX<0 || localY<0 || localX>=(layer?330:1280) || localY>=(layer?466:960)) return;
      const {width:w,height:h}=images[layer+1];
      const u=localX*w/(layer?512:1280)-0.5,v=localY*h/(layer?512:960)-0.5;
      const left=Math.floor(u),top=Math.floor(v),fx=u-left,fy=v-top;
      const color=[0,0,0,0];
      for (let dy=0;dy<2;dy++) for (let dx=0;dx<2;dx++) {
        const col=Math.min(w-1,Math.max(0,left+dx)),row=Math.min(h-1,Math.max(0,top+dy));
        const pos=offsets[layer+1]+4*(row*w+col),weight=(dx?fx:1-fx)*(dy?fy:1-fy);
        for (let k=0;k<4;k++) color[k]+=weight*data[pos+k];
      }
      return color;
    }
    let checkedPixels=0,overlayPixels=0;
    for (let y=9;y<480;y+=13) for (let x=7;x<640;x+=13) {
      const a=tap(0,x,y),b=tap(1,x,y);
      if (!a) throw Error('background does not cover viewport');
      let changed=false;
      for (let k=0;k<3;k++) {
        const background=Math.round(a[k]*a[3]/255);
        const expected=b?Math.round(background+(b[k]-background)*b[3]/255):background;
        const actual=data[(y*640+x)*4+k];
        if (Math.abs(actual-expected)>3) throw Error('layer pixel '+[x,y,k,actual,expected]);
        if (Math.abs(background-expected)>8) changed=true;
      }
      if (changed) overlayPixels++;
      checkedPixels++;
    }
    out.unmap();
    return {checkedPixels,overlayPixels};
  } finally { out.destroy(); }
}
