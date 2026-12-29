import '/d9wg.js';
import {textureLayout,region,gpuTexture} from '/texture.mjs';
import {shaderCompiler} from '/shaders.mjs';
import {floatLayout,programRenderer} from '/programmable.mjs';

async function verify(device,batch,mergePasses=false) {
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
  const layout=floatLayout(draw.elements,draw.streams,vs.result.reflection.inputs);
  const capture=draw.replay?await (await fetch('/strip')).json():null;
  const width=capture?640:32,height=capture?480:32;
  const banks={},images=[];
  let vertices,indices,triangle;
  function buffer(data,usage) {
    const b=device.createBuffer({size:data.byteLength,usage:usage|GPUBufferUsage.COPY_DST});
    device.queue.writeBuffer(b,0,data);
    return b;
  }
  function uniform(binding,row,values) {
    const r=row.result.reflection;
    const constants=new Float32Array(r.floatRegionBytes/4);
    for (const [reg,data] of values) constants.set(data,reg*4);
    banks[binding?'ps':'vs']={F:new Uint8Array(constants.buffer),I:new Uint8Array(256),B:new Uint8Array(64)};
  }
  if (capture) {
    const decode=s=>Uint8Array.from(atob(s),v=>v.charCodeAt(0));
    for (const stage of ['vs','ps']) banks[stage]=Object.fromEntries(
      Object.entries(capture.banks[stage]).map(([kind,data])=>[kind,decode(data)]));
    for (const [i,s] of ps.result.reflection.samplers.entries()) {
      const row=capture.strip.images[i],{count,data}=capture.images[i];
      if (s.index!==row.index) throw Error('sampler order');
      const layout=textureLayout(row.width,row.height,count,row.format,true);
      const gpu=gpuTexture(device,layout),bytes=decode(data);
      if (bytes.length!==layout.bytes) throw Error('incomplete mip chain');
      layout.levels.forEach((level,mip)=>{
        const rect=region(layout,level);
        gpu.upload(mip,rect,bytes.subarray(rect.start,rect.start+rect.length));
      });
      images.push({...row,s,image:{texture:gpu.texture,lod:row.lod}});
    }
    vertices=buffer(decode(capture.vertices),GPUBufferUsage.VERTEX);
    const data=decode(capture.indices),padded=new Uint8Array(Math.ceil(data.length/4)*4);
    padded.set(data);
    indices=buffer(padded,GPUBufferUsage.INDEX);
  } else {
    uniform(0,vs,[[0,[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]],
      [13,[0,0,1,0]],[17,[0,0,1,2]],[18,[0,1,0,2]]]);
    uniform(1,ps,[[1,[1,0,0,1]]]);
    for (const s of ps.result.reflection.samplers) {
      const texture=device.createTexture({size:[1,1],format:'rgba8unorm',
        usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
      const pixel=s.index===1?[128,128,255,255]:[255,255,255,255];
      device.queue.writeTexture({texture},Uint8Array.from(pixel),{},[1,1]);
      images.push({s,image:{texture,lod:0},u:'repeat',v:'repeat',mip:2,min:2,mag:2});
    }
    triangle=new Float32Array([[-.8,-.8],[.8,-.8],[0,.8]].flatMap(([x,y])=>
      [x,y,.5, 0,0,1, 0,1,0,1, .5,.5, 1,0,0, 0,1,0]));
    vertices=buffer(triangle,GPUBufferUsage.VERTEX);
    // Include opposite winding with a degenerate join so only one face passes culling.
    indices=buffer(new Uint16Array([0,1,2,2,1,0]),GPUBufferUsage.INDEX);
  }
  const color=device.createTexture({size:[width,height],format:state.format,
    usage:GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.COPY_SRC});
  const depth=device.createTexture({size:[width,height],format:'depth24plus-stencil8',
    usage:GPUTextureUsage.RENDER_ATTACHMENT});
  const output=device.createBuffer({size:capture?width*height*4:3840,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  const clear=device.createCommandEncoder();
  const pass=clear.beginRenderPass({colorAttachments:[{view:color.createView(),loadOp:'clear',
    clearValue:capture?[18/255,27/255,27/255,0]:[0,0,1,1],storeOp:'store'}],depthStencilAttachment:{view:depth.createView(),
    depthLoadOp:'clear',depthClearValue:1,depthStoreOp:'store',stencilLoadOp:'clear',stencilStoreOp:'store'}});
  pass.end();
  device.queue.submit([clear.finish()]);
  const renderer=programRenderer(device,{batch,mergePasses});
  const packet={vs,ps,elements:draw.elements,stride:72,constants:banks,images,vertices:{buffer:vertices},
    indices:{buffer:indices},viewport:[0,0,width,height,0,1],offset:0,primitives:4,start:0,base:0,...state};
  if (capture) {
    const {images:info,...fields}=capture.strip;
    Object.assign(packet,fields,{color:{texture:color,mip:0},scissor:capture.scissor});
  }
  const target={rtv:color.createView(),dsv:depth.createView()};
  const submit=()=>renderer.draw(target,translator,packet);
  try {
    const first=submit();
    if (first.pending!=='io') throw Error('missing compile barrier');
    await first.ready;
    const result=submit();
    if (result!==0) throw Error(result.pending);
    if (!capture) {
      // Different views of the same target force a new pass. Preserve the
      // stored depth and color when both passes share a command buffer.
      if (mergePasses) target.rtv=color.createView();
      packet.scissor=[0,0,4,4];
      if (submit()!==0) throw Error('pipeline reuse failed');
      packet.scissor=undefined;
      // Reject a nearer fragment, then draw farther away. The latter
      // can only reach the color buffer if discard also preserved depth.
      sample(3584);
      if (mergePasses && renderer.stats().submissions!==1) throw Error('expected two passes in one submission');
      const reset=device.createCommandEncoder();
      reset.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
        clearValue:[0,0,1,1],storeOp:'store'}],depthStencilAttachment:{view:target.dsv,
        depthLoadOp:'clear',depthClearValue:1,depthStoreOp:'store',stencilLoadOp:'clear',stencilStoreOp:'store'}}).end();
      device.queue.submit([reset.finish()]);
      packet.viewport[5]=.25;
      packet.alphaTest={func:5,reference:255};
      const variant=submit();
      if (variant.pending!=='io') throw Error('missing alpha variant');
      await variant.ready;
      const rejected=submit();
      if (rejected!==0) throw Error(rejected.pending);
      function sample(offset) {
        renderer.flush();
        const e=device.createCommandEncoder();
        e.copyTextureToBuffer({texture:color,origin:[16,16]},{buffer:output,offset,bytesPerRow:256},[1,1]);
        device.queue.submit([e.finish()]);
      }
      sample(512);
      packet.viewport[5]=1;
      packet.alphaTest={func:4,reference:255};
      if (submit()!==0) throw Error('dynamic alpha comparison recompiled');
      sample(768);
      // A two-triangle list uses all six indices. Clear only color so
      // the list must also pass the original less-equal depth test.
      const blue=device.createCommandEncoder();
      blue.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
        clearValue:[0,0,1,1],storeOp:'store'}]}).end();
      device.queue.submit([blue.finish()]);
      packet.alphaTest=null;
      packet.strip=false;
      packet.primitives=2;
      const list=submit();
      if (list.pending!=='io') throw Error('list reused strip pipeline');
      await list.ready;
      if (submit()!==0 || submit()!==0) throw Error('list pipeline reuse failed');
      sample(1024);
      // Split positions from the other attributes. Keep holes in the D3D
      // stream numbers and pad each buffer with a different start offset.
      const position=new Float32Array(2+3*3),other=new Float32Array(1+3*15);
      for (let i=0;i<3;i++) {
        position.set(triangle.subarray(i*18,i*18+3),2+i*3);
        other.set(triangle.subarray(i*18+3,i*18+18),1+i*15);
      }
      packet.elements=draw.elements.map(([,offset,...rest])=>
        offset===0?[6,0,...rest]:[2,offset-12,...rest]);
      packet.streams=[
        {slot:2,stride:60,offset:4,vertices:{buffer:buffer(other,GPUBufferUsage.VERTEX)}},
        {slot:6,stride:12,offset:8,vertices:{buffer:buffer(position,GPUBufferUsage.VERTEX)}}
      ];
      const split=submit();
      if (split.pending!=='io') throw Error('missing multi-stream pipeline');
      await split.ready;
      const clearSplit=device.createCommandEncoder();
      clearSplit.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
        clearValue:[0,0,1,1],storeOp:'store'}]}).end();
      device.queue.submit([clearSplit.finish()]);
      const splitResult=submit();
      if (splitResult!==0) throw Error(splitResult.pending);
      sample(3328);
      packet.elements=draw.elements;
      delete packet.streams;
      if (submit()!==0) throw Error('original single stream lost');
      renderer.flush();
      const base=device.createCommandEncoder();
      base.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
        clearValue:[0,0,1,1],storeOp:'store'}]}).end();
      device.queue.submit([base.finish()]);
      packet.strip=true;
      packet.primitives=4;
      packet.write=false;
      packet.blend={src:2,dst:2};
      // Existing geometry is at depth .5. Nearer fragments must fail
      // EQUAL even though they would pass LESS_EQUAL.
      packet.compare=3;
      packet.viewport[5]=.25;
      const additive=submit();
      if (additive.pending!=='io') throw Error('missing additive pipeline');
      await additive.ready;
      if (submit()!==0) throw Error('additive draw failed');
      sample(1536);
      packet.viewport[5]=1;
      if (mergePasses) target.rtv=color.createView();
      if (submit()!==0) throw Error('equal-depth draw failed');
      sample(1280);
      packet.compare=4;
      const otherDepth=submit();
      if (otherDepth.pending!=='io') throw Error('missing depth comparison in pipeline key');
      await otherDepth.ready;
      if (submit()!==0) throw Error('restoring depth comparison failed');
      packet.blend=undefined;
      const opaque=submit();
      if (opaque.pending!=='io') throw Error('blend state missing from pipeline key');
      await opaque.ready;
      if (submit()!==0) throw Error('restoring opaque draw failed');
      const diffuse=images.find(item=>item.s.index===0);
      if (diffuse) {
        // Sampler 0 supplies alpha. Reject the transparent mip over blue and
        // accept the opaque base after changing only the bias.
        const texture=device.createTexture({size:[2,2],mipLevelCount:2,format:'rgba8unorm',
          usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
        device.queue.writeTexture({texture},new Uint8Array(16).fill(255),{bytesPerRow:8},[2,2]);
        device.queue.writeTexture({texture,mipLevel:1},new Uint8Array(4),{},[1,1]);
        renderer.flush(vertices);
        diffuse.image={texture,lod:0};
        for (const [i,u] of [0,6.4,3.2].entries())
          device.queue.writeBuffer(vertices,72*i+40,new Float32Array([u,0.5]));
        packet.lodBias=true;
        const background=device.createCommandEncoder();
        background.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
          clearValue:[0,0,1,1],storeOp:'store'}]}).end();
        device.queue.submit([background.finish()]);
        packet.alphaTest={func:3,reference:255};
        diffuse.bias=3;
        const biased=submit();
        if (biased.pending!=='io') throw Error('missing bias variant');
        await biased.ready;
        if (submit()!==0) throw Error('bias draw failed');
        sample(1792);
        diffuse.bias=-0.25;
        if (submit()!==0) throw Error('bias value recompiled');
        sample(2048);
        // Keep the same shader, blend, bias and alpha state. Change only
        // the sampler dimension, then rebind the original 2D texture.
        const clearBlue=()=>{
          const encoder=device.createCommandEncoder();
          encoder.beginRenderPass({colorAttachments:[{view:target.rtv,loadOp:'clear',
            clearValue:[0,0,1,1],storeOp:'store'}]}).end();
          device.queue.submit([encoder.finish()]);
        };
        const cube=device.createTexture({size:[2,2,6],format:'rgba8unorm',
          usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
        const original={s:diffuse.s,image:diffuse.image};
        packet.cubeMask=1;
        diffuse.s={...diffuse.s,type:'cube'};
        diffuse.image={texture:cube,layout:{cube:true},lod:0};
        clearBlue();
        const variant=submit();
        if (variant.pending!=='io') throw Error('missing cube variant '+variant.pending);
        await variant.ready;
        if (submit()!==0) throw Error('cube draw failed');
        sample(2304);
        device.queue.writeTexture({texture:cube},new Uint8Array(96).fill(255),
          {bytesPerRow:8,rowsPerImage:2},[2,2,6]);
        if (submit()!==0) throw Error('cube draw recompiled');
        sample(2560);
        packet.cubeMask=0;
        Object.assign(diffuse,original);
        clearBlue();
        diffuse.bias=3;
        if (submit()!==0) throw Error('2D variant lost');
        sample(2816);
        diffuse.bias=-0.25;
        if (submit()!==0) throw Error('2D bias recompiled');
        sample(3072);
      }
    }
  } finally {renderer.close();}
  const enc=device.createCommandEncoder();
  if (capture) {
    enc.copyTextureToBuffer({texture:color},{buffer:output,bytesPerRow:width*4},[width,height]);
    device.queue.submit([enc.finish()]);
    await output.mapAsync(GPUMapMode.READ);
    const pixels=new Uint32Array(output.getMappedRange());
    let changedPixels=0;
    for (const pixel of pixels) if (pixel!==0x00121b1b) changedPixels++;
    output.unmap();
    return {layout,modules:compiler.stats().modules,primitives:packet.primitives,changedPixels};
  }
  for (const [offset,origin] of [[0,[16,16]],[256,[0,0]]])
    enc.copyTextureToBuffer({texture:color,origin},{buffer:output,offset,bytesPerRow:256},[1,1]);
  device.queue.submit([enc.finish()]);
  await output.mapAsync(GPUMapMode.READ);
  const pixels=new DataView(output.getMappedRange());
  const result={layout,storedCenter:pixels.getUint32(3584,true).toString(16),center:pixels.getUint32(0,true).toString(16),
    outside:pixels.getUint32(256,true).toString(16),modules:compiler.stats().modules,
    alphaRejected:pixels.getUint32(512,true).toString(16),fartherPassed:pixels.getUint32(768,true).toString(16),
    listCenter:pixels.getUint32(1024,true).toString(16),
    splitCenter:pixels.getUint32(3328,true).toString(16),
    additive:pixels.getUint32(1280,true).toString(16),
    cubeSwitch:images.some(t=>t.s.index===0)?[2304,2560,2816,3072].map(o=>pixels.getUint32(o,true).toString(16)):null,
    biased:images.some(t=>t.s.index===0)?[1792,2048].map(o=>pixels.getUint32(o,true).toString(16)):null,
    unequal:pixels.getUint32(1536,true).toString(16)};
  output.unmap();
  return result;
}

let device;
try {
  const adapter=await navigator.gpu.requestAdapter();
  device=await adapter.requestDevice({requiredFeatures:adapter.features.has('texture-compression-bc')?['texture-compression-bc']:[]});
  device.pushErrorScope('validation');
  const result=await verify(device,false);
  const batched=await verify(device,true);
  if (JSON.stringify(batched)!==JSON.stringify(result)) throw Error('batched shader readback mismatch');
  const merged=await verify(device,true,true);
  if (JSON.stringify(merged)!==JSON.stringify(result)) throw Error('merged shader readback mismatch');
  result.batchMatched=result.mergeMatched=true;
  const error=await device.popErrorScope();
  if (error) throw Error(error.message);
  postMessage(result);
} catch (e) {
  postMessage({error:String(e).slice(0,800)});
} finally {device?.destroy();}
