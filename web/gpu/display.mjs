import {programRenderer} from './programmable.mjs';
import {fixedRenderer} from './fixed.mjs';
import {gpuTexture,attachmentView} from './texture.mjs';

// Apply the desktop ramp only on Present. Render targets and D3D readbacks
// must retain their original colors. One vec4 per input code keeps the
// three independent lookup tables in a single aligned uniform buffer.
function gammaPass(device,format) {
  const module=device.createShaderModule({code:`
    @group(0) @binding(0) var source: texture_2d<f32>;
    @group(0) @binding(1) var<uniform> ramp: array<vec4f,256>;

    @vertex fn vertex(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
      let corners = array(vec2f(-1,-1),vec2f(3,-1),vec2f(-1,3));
      return vec4f(corners[i],0,1);
    }
    @fragment fn fragment(@builtin(position) p: vec4f) -> @location(0) vec4f {
      let rgb = textureLoad(source,vec2i(p.xy),0).rgb;
      let index = vec3u(round(rgb*255.0));
      return vec4f(ramp[index.r].r,ramp[index.g].g,ramp[index.b].b,1);
    }`});
  const pipeline=device.createRenderPipeline({layout:'auto',vertex:{module,entryPoint:'vertex'},
    fragment:{module,entryPoint:'fragment',targets:[{format}]}});
  const values=new Float32Array(256*4);
  const buffer=device.createBuffer({size:values.byteLength,usage:GPUBufferUsage.UNIFORM|GPUBufferUsage.COPY_DST});
  return {
    update(ramp) {
      for (let i=0;i<256;i++) {
        values[4*i]=ramp[i]/65535;
        values[4*i+1]=ramp[256+i]/65535;
        values[4*i+2]=ramp[512+i]/65535;
      }
      device.queue.writeBuffer(buffer,0,values);
    },
    draw(encoder,row,screen) {
      row.gammaGroup??=device.createBindGroup({layout:pipeline.getBindGroupLayout(0),entries:[
        {binding:0,resource:row.resolved},{binding:1,resource:{buffer}}]});
      const pass=encoder.beginRenderPass({colorAttachments:[{view:screen.createView(),
        loadOp:'clear',storeOp:'store'}]});
      pass.setPipeline(pipeline);
      pass.setBindGroup(0,row.gammaGroup);
      pass.draw(3);
      pass.end();
    },
    destroy(){buffer.destroy();}
  };
}

// A single implicit DISCARD back buffer. Canvas textures are only borrowed
// during Present. Keep the render target alive across JS event-loop turns.
export function display(device,canvas,{batch=true,fixedBatch=false,mergePasses=false}={}) {
  const context=canvas.getContext('webgpu');
  if (!context) throw Error('no WebGPU canvas');
  const format='bgra8unorm', depthFormat='depth24plus-stencil8';
  let current,stage,fixed,programs,explicitDepth,lost=false;
  const allocations=new Map();
  // Preserve queue order when the guest mutates a resource that is still
  // referenced by an unsubmitted render pass.
  const flush=(resource,upload=false,offset,bytes)=>{
    if (resource) api.beforeMutation?.(resource,upload,offset,bytes);
    if (!resource || pending===resource) uploadStream();
    programs?.flush(resource);
    fixed?.flush(resource);
  };
  const endPass=()=>{
    programs?.endPass();
    fixed?.flush();
  };
  function setMergePasses(on) {
    uploadStream();
    fixed?.flush();
    programs?.setMergePasses(on);
    mergePasses=!!on;
  }
  const release=row=>{row?.color?.destroy();row?.msaa?.destroy();row?.depth?.destroy();row?.scratchDepth?.destroy();};
  device.lost.then(()=>{lost=true;});
  const configure=(width,height)=>{
    canvas.width=width;
    canvas.height=height;
    context.configure({device,format,alphaMode:'opaque',usage:
      GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_DST | GPUTextureUsage.COPY_SRC});
  };
  async function allocate(row) {
    const size=[row.width,row.height],sampleCount=row.sampleCount;
    device.pushErrorScope('out-of-memory');
    device.pushErrorScope('validation');
    try {
      row.color=device.createTexture({size,format,usage:GPUTextureUsage.RENDER_ATTACHMENT |
        GPUTextureUsage.COPY_SRC | GPUTextureUsage.TEXTURE_BINDING});
      const attachment={size,sampleCount,usage:GPUTextureUsage.RENDER_ATTACHMENT};
      if (sampleCount>1) row.msaa=device.createTexture({...attachment,format});
      row.depth=device.createTexture({...attachment,format:depthFormat});
      row.resolved=row.color.createView();
      row.rtv=row.msaa?.createView()??row.resolved;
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
  function resize(width,height,sampleCount=1) {
    if (sampleCount!==1 && sampleCount!==4) return 0x8876086c;
    if (lost) return 0x88760868;
    if (!stage) {
      stage={width,height,sampleCount};
      stage.ready=allocate(stage);
    }
    if (stage.width!==width || stage.height!==height || stage.sampleCount!==sampleCount) throw Error('display resize mismatch');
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
  function createDepthSurface(width,height,sampleCount=1) {
    return acquire('depth/'+width+'/'+height+'/'+sampleCount,()=>{
      const depth=device.createTexture({size:[width,height],sampleCount,format:depthFormat,
        usage:GPUTextureUsage.RENDER_ATTACHMENT});
      return {width,height,sampleCount,dsv:depth.createView(),destroy(){flush();depth.destroy();}};
    });
  }
  function bindDepthSurface(next) {
    endPass();
    explicitDepth=next;
  }
  function attachments(color) {
    if (explicitDepth && (!color || color.width===explicitDepth.width && color.height===explicitDepth.height))
      return {width:explicitDepth.width,height:explicitDepth.height,
        rtv:current.rtv,sampleCount:explicitDepth.sampleCount,dsv:explicitDepth.dsv};
    if (!color || color.width===undefined || color.height===undefined ||
        !explicitDepth && current.sampleCount===1 && color.width===current.width && color.height===current.height) return current;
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
  let gamma,correct=false;
  function setGammaRamp(ramp) {
    correct=ramp.some((v,i)=>v!==(i&255)*257);
    if (!correct) return;
    gamma??=gammaPass(device,format);
    gamma.update(ramp);
  }
  // A resolve reads the samples without discarding them. The guest may
  // composite more draws onto this same back buffer before Present.
  function resolve(encoder,resolveTarget) {
    encoder.beginRenderPass({colorAttachments:[{
      view:current.rtv,resolveTarget,loadOp:'load',storeOp:'store'
    }]}).end();
  }
  function resolveBackBuffer(color) {
    flush();
    const encoder=device.createCommandEncoder();
    resolve(encoder,attachmentView(color));
    device.queue.submit([encoder.finish()]);
    return 0;
  }
  // The game's streaming vertex buffer wraps several times per frame
  // with multiple actors. Append verified copies in disjoint ranges.
  // Present submits every reader before the next frame can reuse offset 0.
  const vertexLimit=Math.min(1024*1024,device.limits.maxBufferSize);
  let retained,staging,stagedWords,used=0,mirrored=0;
  const dirty=[];
  // Consecutive NOOVERWRITE locks on the same stream are disjoint.
  // Snapshot the guest bytes at Unlock. A wrap, a different buffer or
  // a submission must publish the old range before any new readers.
  const streamLimit=128*1024;
  let pending,stream,start=0,end=0;
  function uploadStream() {
    if (!pending) return;
    device.queue.writeBuffer(pending,start,stream,0,end-start);
    pending=undefined;
  }
  function appendStream(buffer,offset,data) {
    if (pending && (buffer!==pending || offset!==end || end-start+data.length>stream.length))
      uploadStream();
    if (!pending) {
      stream??=new Uint8Array(streamLimit);
      pending=buffer;
      start=end=offset;
    }
    stream.set(data,end-start);
    end+=data.length;
  }
  // Retained vertices are consumed only by programmable draws. Coalesce
  // adjacent ranges right before their encoder is submitted, including
  // submissions triggered internally by a full uniform arena.
  function uploadVertices() {
    uploadStream();
    for (let i=0;i<dirty.length;i+=2) {
      const start=dirty[i];
      device.queue.writeBuffer(retained,start,staging,start,dirty[i+1]-start);
    }
    dirty.length=0;
  }
  // Only this display writes the retained buffer. Its staging memory
  // mirrors the same byte offsets across frames, regardless of which
  // meshes use them. Compare every word before keeping a previous range.
  function stageVertices(offset,data) {
    if (!staging) {
      staging=new Uint8Array(vertexLimit);
      stagedWords=new Uint32Array(staging.buffer,0,vertexLimit>>>2);
    }
    const end=offset+data.length;
    if (end<=mirrored && !(data.byteOffset&3)) {
      const src=new Uint32Array(data.buffer,data.byteOffset,data.length/4);
      const start=offset>>>2;
      let i=0;
      while (i<src.length && src[i]===stagedWords[start+i]) i++;
      if (i===src.length) return;
    }
    staging.set(data,offset);
    if (offset<=mirrored) mirrored=Math.max(mirrored,end);
    // Bridge short unchanged gaps to avoid a queue call per small mesh.
    if (dirty.length && offset-dirty[dirty.length-1]<=8192) dirty[dirty.length-1]=end;
    else dirty.push(offset,end);
  }
  function retainVertices(data) {
    if (!data.length || data.length%4 || used+data.length>vertexLimit) return;
    if (retained===undefined) {
      const buffer=acquire('retained',()=>device.createBuffer({
        size:vertexLimit,usage:GPUBufferUsage.VERTEX|GPUBufferUsage.COPY_DST
      }));
      // This optional path cannot suspend a guest draw. Until the error
      // scopes resolve, or on allocation failure, use its normal upload.
      if (buffer?.pending) return;
      retained=buffer;
    }
    if (!retained) return;
    const offset=used;
    if (batch && programs && mergePasses) {
      stageVertices(offset,data);
    } else {
      uploadVertices();
      device.queue.writeBuffer(retained,offset,data);
      // A direct write bypassed staging. Never use a stale mirror
      // when the next merged encoder starts partway through a frame.
      if (staging) staging.set(data,offset);
      else mirrored=0;
    }
    used+=data.length;
    return {buffer:retained,offset};
  }
  function present() {
    flush();
    const encoder=device.createCommandEncoder();
    if (current.msaa) resolve(encoder,current.resolved);
    // A failed draw can leave bytes staged without an encoder.
    if (dirty.length) {
      mirrored=0;
      dirty.length=0;
    }
    used=0;
    const screen=context.getCurrentTexture();
    if (correct) gamma.draw(encoder,current,screen);
    else encoder.copyTextureToTexture({texture:current.color},{texture:screen},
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
      // Face and HUD geometry rewrite small index buffers for each
      // pass. A complete byte-for-byte repeat has no GPU hazard. Still
      // notify the draw tracker, which needs the current upload range.
      let previous;
      return {buffer,upload(offset,data,append=false){
          const mirror=indices && api.beforeMutation && size<=16384 && !(size%4) && !offset &&
            data instanceof Uint8Array && data.byteLength===size && !(data.byteOffset%4);
          if (mirror && previous) {
            const words=new Uint32Array(data.buffer,data.byteOffset,size/4);
            let i=0;
            while (i<words.length && previous[i]===words[i]) i++;
            if (i===words.length) {
              api.beforeMutation(buffer,true,offset,data);
              return;
            }
          }
          if (append) api.beforeMutation?.(buffer,true,offset,data);
          else flush(buffer,true,offset,data);
          if (!indices && append && batch && programs && mergePasses && api.beforeMutation &&
              data instanceof Uint8Array && data.length && data.length<=streamLimit &&
              !((offset|data.length)&3) && offset>=0 && offset+data.length<=size) {
            appendStream(buffer,offset,data);
            return;
          }
          if (pending===buffer) uploadStream();
          device.queue.writeBuffer(buffer,offset,data);
          if (mirror) {
            previous??=new Uint32Array(size/4);
            previous.set(new Uint32Array(data.buffer,data.byteOffset,size/4));
          } else previous=undefined;
        },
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
    uploadStream();
    programs?.flush();
    fixed??=fixedRenderer(device,{batch:batch && fixedBatch});
    return fixed.draw(packet.depth===false?current:attachments(packet.color),packet,query);
  }
  function close() {
    uploadStream();
    fixed?.close();
    programs?.close();
    retained?.destroy();
    for (const row of allocations.values()) if (row.done) row.gpu?.destroy();
    allocations.clear();
    release(current);
    if (stage?.done) release(stage);
    current=stage=undefined;
    gamma?.destroy();
    gamma=undefined;
    correct=false;
    context.unconfigure();
  }
  const api={resize,clear,resolveBackBuffer,present,close,setGammaRamp,drawIndexed,setMergePasses,drawProgrammable(packet) {
    fixed?.flush();
    programs??=programRenderer(device,{batch,mergePasses,beforeSubmit:uploadVertices});
    return programs.draw(packet.depth===false?current:attachments(packet.color),this.shaders.translator,packet);
  },retainVertices,flush,readTarget,createDepthSurface,bindDepthSurface,programStats:()=>programs?.stats(),createBuffer,createRenderTexture,colorTexture:()=>current?.color,depthView:()=>explicitDepth?.dsv??current?.dsv,lost:()=>lost,createTexture:layout=>gpuTexture(device,layout,false,flush)};
  return api;
}
