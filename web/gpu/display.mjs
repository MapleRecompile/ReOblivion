import {programRenderer} from './programmable.mjs';
import {fixedRenderer} from './fixed.mjs';
import {gpuTexture,attachmentView} from './texture.mjs';

// A single implicit DISCARD back buffer. Canvas textures are only borrowed
// during Present. Keep the render target alive across JS event-loop turns.
export function display(device,canvas,{batch=true,fixedBatch=false,mergePasses=false,directUniforms=false}={}) {
  const context=canvas.getContext('webgpu');
  if (!context) throw Error('no WebGPU canvas');
  const format='bgra8unorm', depthFormat='depth24plus-stencil8';
  let current,stage,fixed,programs,explicitDepth,lost=false;
  const allocations=new Map();
  // Preserve queue order when the guest mutates a resource that is still
  // referenced by an unsubmitted render pass.
  const flush=resource=>{
    programs?.flush(resource);
    fixed?.flush(resource);
  };
  const endPass=()=>{
    programs?.endPass();
    fixed?.flush();
  };
  function setDirectUniforms(on) {
    // Both paths share the same staged bytes and bindings. Changing how
    // later constants are packed does not end the current render pass.
    programs?.setDirectUniforms(on);
    directUniforms=!!on;
  }
  function setMergePasses(on) {
    fixed?.flush();
    programs?.setMergePasses(on);
    mergePasses=!!on;
  }
  const release=row=>{row?.color?.destroy();row?.depth?.destroy();row?.scratchDepth?.destroy();};
  device.lost.then(()=>{lost=true;});
  const configure=(width,height)=>{
    canvas.width=width;
    canvas.height=height;
    context.configure({device,format,alphaMode:'opaque',usage:
      GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_DST | GPUTextureUsage.COPY_SRC});
  };
  async function allocate(row) {
    const size=[row.width,row.height];
    device.pushErrorScope('out-of-memory');
    device.pushErrorScope('validation');
    try {
      row.color=device.createTexture({size,format,usage:GPUTextureUsage.RENDER_ATTACHMENT |
        GPUTextureUsage.COPY_SRC | GPUTextureUsage.TEXTURE_BINDING});
      row.depth=device.createTexture({size,format:depthFormat,usage:GPUTextureUsage.RENDER_ATTACHMENT});
      row.rtv=row.color.createView();
      row.dsv=row.depth.createView();
    } catch (e) { row.error=e; }
    finally {
      const errors=await Promise.all([device.popErrorScope(),device.popErrorScope()]);
      row.error??=errors.find(Boolean);
      row.done=true;
      if (stage!==row) release(row);
    }
  }
  // Retry the same guest call after both error scopes resolve. A failed
  // allocation must not discard the last good render targets.
  function resize(width,height) {
    if (lost) return 0x88760868;
    if (!stage) {
      stage={width,height};
      stage.ready=allocate(stage);
    }
    if (stage.width!==width || stage.height!==height) throw Error('display resize mismatch');
    if (!stage.done) return {pending:'io',ready:stage.ready};
    const candidate=stage;
    stage=undefined;
    if (candidate.error) {
      release(candidate);
      throw Error('WebGPU target creation failed: '+candidate.error.message);
    }
    try { configure(width,height); }
    catch (e) {
      release(candidate);
      if (current) configure(current.width,current.height);
      throw e;
    }
    flush();
    release(current);
    current=candidate;
    return 0;
  }
  function createDepthSurface(width,height) {
    return acquire('depth/'+width+'/'+height,()=>{
      const depth=device.createTexture({size:[width,height],format:depthFormat,
        usage:GPUTextureUsage.RENDER_ATTACHMENT});
      return {width,height,dsv:depth.createView(),destroy(){flush();depth.destroy();}};
    });
  }
  function bindDepthSurface(next) {
    endPass();
    explicitDepth=next;
  }
  function attachments(color) {
    if (explicitDepth) return {width:explicitDepth.width,height:explicitDepth.height,
      rtv:current.rtv,dsv:explicitDepth.dsv};
    if (!color || color.width===undefined || color.height===undefined ||
        color.width===current.width && color.height===current.height) return current;
    // The device requires a full clear after each small-target rebind.
    // Retain just one exact-size attachment, independent of main depth.
    const {width,height}=color;
    if (current.scratch?.width!==width || current.scratch?.height!==height) {
      flush();
      current.scratchDepth?.destroy();
      current.scratchDepth=device.createTexture({size:[width,height],format:depthFormat,
        usage:GPUTextureUsage.RENDER_ATTACHMENT});
      current.scratch={width,height,dsv:current.scratchDepth.createView()};
    }
    return current.scratch;
  }
  function clear(flags,argb,z,stencil,color) {
    endPass();
    const desc={colorAttachments:[]};
    if (flags&1) {
      const view=color?attachmentView(color):current.rtv;
      const alpha=color && !color.opaque?(argb>>>24)/255:1;
      desc.colorAttachments.push({view,loadOp:'clear',storeOp:'store',
        clearValue:[((argb>>>16)&255)/255,((argb>>>8)&255)/255,(argb&255)/255,alpha]});
    }
    if (flags&6) desc.depthStencilAttachment={view:attachments(color).dsv,
      depthLoadOp:flags&2?'clear':'load',depthClearValue:flags&2?z:1,depthStoreOp:'store',
      stencilLoadOp:flags&4?'clear':'load',stencilClearValue:stencil&255,stencilStoreOp:'store'};
    // Selecting a scratch depth attachment can flush the previous encoder.
    // Only borrow it once the attachments are final.
    const shared=programs?.clearEncoder(flags&1?color?.texture:undefined);
    const encoder=shared??device.createCommandEncoder();
    encoder.beginRenderPass(desc).end();
    if (!shared) device.queue.submit([encoder.finish()]);
    return 0;
  }
  function present() {
    flush();
    const encoder=device.createCommandEncoder();
    encoder.copyTextureToTexture({texture:current.color},{texture:context.getCurrentTexture()},
      [current.width,current.height]);
    device.queue.submit([encoder.finish()]);
    return 0;
  }
  // Scope validation and OOM separately. Do not publish the COM object
  // until both resolve. Calls retried after a yield claim the allocation once.
  function createRenderTexture(layout) {
    const key=[layout.width,layout.height,layout.format,layout.levels.length,layout.cube?6:1].join('/');
    return acquire(key,()=>gpuTexture(device,layout,true,flush));
  }
  async function readTarget({texture,mip,face=0,width,height}) {
    // X8R8G8B8 already has the guest's B,G,R,X byte order. WebGPU
    // requires 256-byte row alignment even for a narrow texture mip.
    if (texture.format!=='bgra8unorm') throw Error('unsupported readback format');
    const pitch=width*4,stride=Math.ceil(pitch/256)*256;
    flush();
    const buffer=device.createBuffer({size:stride*height,
      usage:GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ});
    try {
      const enc=device.createCommandEncoder();
      enc.copyTextureToBuffer({texture,mipLevel:mip,origin:[0,0,face]},
        {buffer,bytesPerRow:stride},[width,height]);
      device.queue.submit([enc.finish()]);
      await buffer.mapAsync(GPUMapMode.READ);
      const src=new Uint8Array(buffer.getMappedRange());
      if (stride===pitch) return src.slice();
      const bytes=new Uint8Array(pitch*height);
      for (let y=0;y<height;y++) bytes.set(src.subarray(y*stride,y*stride+pitch),y*pitch);
      return bytes;
    } finally {
      buffer.unmap();
      buffer.destroy();
    }
  }
  function createBuffer(indices,size) {
    if (size>device.limits.maxBufferSize) return null;
    return acquire((indices?'ib/':'vb/')+size,()=>{
      const usage=indices?GPUBufferUsage.INDEX:GPUBufferUsage.VERTEX;
      const buffer=device.createBuffer({size,usage:usage|GPUBufferUsage.COPY_DST|GPUBufferUsage.COPY_SRC});
      return {buffer,upload(offset,data){flush(buffer);device.queue.writeBuffer(buffer,offset,data);},
        destroy(){flush(buffer);buffer.destroy();}};
    });
  }
  function acquire(key,allocate) {
    let row=allocations.get(key);
    if (!row) {
      row={};
      allocations.set(key,row);
      device.pushErrorScope('out-of-memory');
      device.pushErrorScope('validation');
      try { row.gpu=allocate(); }
      catch (e) { row.error=e; }
      row.ready=Promise.all([device.popErrorScope(),device.popErrorScope()]).then(([validation,oom])=>{
        row.error??=validation;
        row.oom=oom;
        row.done=true;
        if (allocations.get(key)!==row) row.gpu?.destroy();
      });
    }
    if (!row.done) return {pending:'io',ready:row.ready};
    allocations.delete(key);
    if (row.error || row.oom) {
      row.gpu?.destroy();
      if (row.error) throw Error('WebGPU '+key+': '+row.error.message);
      return null;
    }
    return row.gpu;
  }
  function drawIndexed(packet,query) {
    programs?.flush();
    fixed??=fixedRenderer(device,{batch:batch && fixedBatch});
    return fixed.draw(packet.depth===false?current:attachments(packet.color),packet,query);
  }
  function close() {
    fixed?.close();
    programs?.close();
    for (const row of allocations.values()) if (row.done) row.gpu?.destroy();
    allocations.clear();
    release(current);
    if (stage?.done) release(stage);
    current=stage=undefined;
    context.unconfigure();
  }
  return {resize,clear,present,close,drawIndexed,setMergePasses,setDirectUniforms,drawProgrammable(packet) {
    fixed?.flush();
    programs??=programRenderer(device,{batch,mergePasses,directUniforms});
    return programs.draw(packet.depth===false?current:attachments(packet.color),this.shaders.translator,packet);
  },flush,readTarget,createDepthSurface,bindDepthSurface,programStats:()=>programs?.stats(),createBuffer,createRenderTexture,colorTexture:()=>current?.color,depthView:()=>explicitDepth?.dsv??current?.dsv,lost:()=>lost,createTexture:layout=>gpuTexture(device,layout,false,flush)};
}
