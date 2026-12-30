import {programDepth} from '../../web/gpu/programmable.mjs';
import {verifyDepth} from './guest_texture.mjs';
import {textureLayout} from '../../web/gpu/texture.mjs';
import {display} from '../../web/gpu/display.mjs';

export async function verifyDisplay() {
  const adapter=await navigator.gpu.requestAdapter();
  const device=await adapter.requestDevice();
  const canvas=new OffscreenCanvas(1,1);
  const target=display(device,canvas);
  const context=canvas.getContext('webgpu');
  const output=device.createBuffer({size:3*256,usage:GPUBufferUsage.MAP_READ | GPUBufferUsage.COPY_DST});
  const samples=[],offscreen=[],depthSamples=[],readbacks=[];
  device.pushErrorScope('validation');
  try {
    for (const [w,h,color] of [[640,480,0x123456],[800,600,0xfedcba]]) {
      const pending=target.resize(w,h);
      if (pending.pending!=='io') throw Error('no allocation barrier');
      await pending.ready;
      if (target.resize(w,h)!==0 || canvas.width!==w || canvas.height!==h) throw Error('resize');
      target.clear(7,color,0.75,29);
      target.clear(2,0,0.25,0);
      target.clear(4,0,0,1);
      target.present();
      const enc=device.createCommandEncoder();
      enc.copyTextureToBuffer({texture:context.getCurrentTexture(),origin:[w-1,h-1]},
        {buffer:output,bytesPerRow:256},[1,1]);
      device.queue.submit([enc.finish()]);
      await output.mapAsync(GPUMapMode.READ);
      const pixel=new DataView(output.getMappedRange()).getUint32(0,true);
      output.unmap();
      if (pixel!==0xff000000+color) throw Error('BGRA mismatch '+pixel.toString(16));
      samples.push([w,h,pixel.toString(16)]);
      if (w===640) {
        const cube={...textureLayout(256,256,1,21),cube:true};
        await target.createRenderTexture(cube).ready;
        const rt=target.createRenderTexture(cube),mainDepth=target.depthView();
        try {
          for (const face of [0,5]) {
            const view={texture:rt.texture,width:256,height:256,mip:0,face};
            target.clear(7,0x030f1d+face,1,0,view);
            target.clear(2,0,0.5,0,view);
          }
          const enc=device.createCommandEncoder();
          for (const [i,face] of [0,5].entries())
            enc.copyTextureToBuffer({texture:rt.texture,origin:[255,255,face]},
              {buffer:output,offset:i*256,bytesPerRow:256},[1,1]);
          device.queue.submit([enc.finish()]);
          await output.mapAsync(GPUMapMode.READ);
          const data=new DataView(output.getMappedRange());
          if (data.getUint32(0,true)!==0x030f1d || data.getUint32(256,true)!==0x030f22 ||
              target.depthView()!==mainDepth) throw Error('cube depth or color alias');
          output.unmap();
        } finally { rt.destroy(); }
        for (const [width,height] of [[320,240],[256,256]]) {
          const layout=textureLayout(width,height,1,21);
          await target.createRenderTexture(layout).ready;
          const small=target.createRenderTexture(layout);
          try {
            const view={texture:small.texture,width,height,mip:0};
            target.clear(7,0xff315abd,1,0,view);
            target.clear(2,0,0.25,0,view);
            const cmd=device.createCommandEncoder();
            cmd.copyTextureToBuffer({texture:small.texture,origin:[width-1,height-1,0]},
              {buffer:output,bytesPerRow:256},[1,1]);
            device.queue.submit([cmd.finish()]);
            await output.mapAsync(GPUMapMode.READ);
            if (new DataView(output.getMappedRange()).getUint32(0,true)!==0xff315abd ||
                target.depthView()!==mainDepth) throw Error('small 2D target alias');
            output.unmap();
          } finally { small.destroy(); }
        }
        target.clear(6,0,0.5,0);
        const alloc=target.createDepthSurface(256,256);
        if (alloc.pending!=='io') throw Error('no depth allocation barrier');
        await alloc.ready;
        const preview=target.createDepthSurface(256,256);
        try {
          target.bindDepthSurface(preview);
          if (target.depthView()===mainDepth) throw Error('aliased preview depth');
          target.clear(6,0,1,0);
          depthSamples.push(await verifyDepth(target,device,256,256));
          target.bindDepthSurface();
          if (target.depthView()!==mainDepth) throw Error('lost main depth');
          depthSamples.push(await verifyDepth(target,device,640,480,true));
        } finally {
          target.bindDepthSurface();
          preview.destroy();
        }
        for (const [width,height,mip] of [[256,256,0],[73,3,1]]) {
          const layout=textureLayout(width<<mip,height<<mip,mip+1,22);
          await target.createRenderTexture(layout).ready;
          const gpu=target.createRenderTexture(layout);
          try {
            const view={texture:gpu.texture,mip,width,height,opaque:true};
            target.clear(1,0x1234ab,1,0,view);
            device.queue.writeTexture({texture:gpu.texture,mipLevel:mip,origin:[width-1,height-1]},
              Uint8Array.of(5,6,7,255),{},[1,1]);
            const bytes=await target.readTarget(view);
            if (bytes.length!==width*height*4) throw Error('readback pitch');
            const pixels=new DataView(bytes.buffer,bytes.byteOffset,bytes.length);
            for (let i=0;i<bytes.length;i+=4) {
              const expected=i===bytes.length-4?0xff070605:0xff1234ab;
              if (pixels.getUint32(i,true)!==expected) throw Error('readback pixel '+i);
            }
            readbacks.push([width,height,mip,bytes.length]);
          } finally { gpu.destroy(); }
        }
        for (const format of [21,22,32,33]) {
          const layout=textureLayout(w,h,1,format);
          const pending=target.createRenderTexture(layout);
          await pending.ready;
          const gpu=target.createRenderTexture(layout);
          try {
            // 006C99FD clears a full target with zero alpha. XRGB formats
            // must still read as opaque. The original back buffer stays put.
            target.clear(7,0x00121b1b,1,0,{texture:gpu.texture,mip:0,opaque:layout.opaque});
            const pass=device.createCommandEncoder();
            for (const [i,texture,origin] of [[0,gpu.texture,[0,0]],[1,gpu.texture,[639,479]],
                                               [2,target.colorTexture(),[320,240]]])
              pass.copyTextureToBuffer({texture,origin},{buffer:output,offset:i*256,bytesPerRow:256},[1,1]);
            device.queue.submit([pass.finish()]);
            await output.mapAsync(GPUMapMode.READ);
            const view=new DataView(output.getMappedRange());
            offscreen.push([format,...[0,256,512].map(p=>view.getUint32(p,true))]);
            output.unmap();
          } finally { gpu.destroy(); }
        }
      }
    }
    const mipDraws=[],blendPixels=[],ambientPixels=[];
    const strips=await verifyStrips(device,target,output,mipDraws,blendPixels,ambientPixels);
    const alphaPixels=[];
    const filterPixels=await verifyFilters(device,target,output,alphaPixels);
    const {fixedBatchPixels,msaaEdges}=await verifyFixedBatch(device);
    const stencil=await verifyStencil(device);
    const error=await device.popErrorScope();
    if (error) throw Error(error.message);
    return {fixedBatchPixels,msaaEdges,stencil,present:samples,strips,filterPixels,alphaPixels,ambientPixels,offscreen,mipDraws,blendPixels,depthSamples,readbacks};
  } finally {
    output.destroy();
    target.close();
    device.destroy();
  }
}

// Compare fixed draws on the actual device across a full uniform arena,
// a buffer rewrite and a final readback. Every column has its own color.
async function verifyFixedBatch(device) {
  const width=67,height=8;
  const target=display(device,new OffscreenCanvas(1,1),{fixedBatch:true});
  const identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
  async function ready(op) {
    const value=op();
    if (value?.pending!=='io') return value;
    await value.ready;
    return op();
  }
  let vertices,indices;
  try {
    await ready(()=>target.resize(width,height));
    const xy=[[-2,2],[-2,-2],[2,2],[2,-2]];
    const v=new Float32Array(xy.flatMap(([x,y])=>[x,y,.5,0,0]));
    const ix=new Uint16Array([0,1,2,3]);
    vertices=await ready(()=>target.createBuffer(false,v.byteLength));
    indices=await ready(()=>target.createBuffer(true,ix.byteLength));
    vertices.upload(0,new Uint8Array(v.buffer));
    indices.upload(0,new Uint8Array(ix.buffer));
    target.clear(7,0,1,0);
    const packet={vertices,indices,indexSize:2,offset:0,start:0,base:0,primitives:2,strip:true,
      world:identity,view:identity,projection:identity,viewport:[0,0,width,height,0,1],
      cull:1,compare:8,mask:15,write:true,blend:false};
    for (let x=0;x<width;x++) {
      packet.scissor=[x,0,1,height];
      packet.diffuse=[(x+1)/255,1,0,1];
      if (await ready(()=>target.drawIndexed(packet))!==0) throw Error('fixed batch draw');
      if (x===64) indices.upload(0,new Uint8Array(ix.byteLength));
      if (x===65) indices.upload(0,new Uint8Array(ix.buffer));
    }
    const bytes=await target.readTarget({texture:target.colorTexture(),width,height});
    const data=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
    for (let i=0;i<width*height;i++) {
      const x=i%width;
      const expected=x===65?0xff000000:0xff00ff00+(x+1)*65536;
      if (data.getUint32(i*4,true)!==expected) throw Error('fixed batch pixel '+i);
    }
    // A diagonal through pixel centers has fractional coverage only with
    // MSAA. Reuse the same buffers and pipeline state across both resets.
    const side=8,msaaEdges=[];
    vertices.upload(0,new Uint8Array(new Float32Array(
      [[-1,1],[-1,-1],[1,1]].flatMap(([x,y])=>[x,y,.5,0,0])).buffer));
    delete packet.scissor;
    Object.assign(packet,{primitives:1,viewport:[0,0,side,side,0,1],diffuse:[1,1,1,1]});
    for (const samples of [1,4,1]) {
      if (await ready(()=>target.resize(side,side,samples))!==0) throw Error('MSAA resize');
      target.clear(7,0,1,0);
      if (await ready(()=>target.drawIndexed(packet))!==0) throw Error('MSAA triangle');
      let scene;
      if (samples===4) {
        const layout=textureLayout(side,side,1,21);
        const gpu=await ready(()=>target.createRenderTexture(layout));
        try {
          const view={texture:gpu.texture,width:side,height:side,mip:0};
          target.resolveBackBuffer(view);
          scene=await target.readTarget(view);
        } finally {gpu.destroy();}
      }
      target.present();
      const resolved=await target.readTarget({texture:target.colorTexture(),width:side,height:side});
      if (scene && !scene.every((v,i)=>v===resolved[i])) throw Error('scene resolve mismatch');
      const red=resolved.filter((_,i)=>i%4===2);
      if (!red.includes(0) || !red.includes(255)) throw Error('missing triangle');
      msaaEdges.push(red.filter(v=>v>0 && v<255).length);
    }
    return {fixedBatchPixels:width*height,msaaEdges};
  } finally {
    indices?.destroy();
    vertices?.destroy();
    target.close();
  }
}

async function verifyStrips(device,target,output,mipDraws,blendPixels,ambientPixels) {
  async function ready(allocate) {
    const value=allocate();
    if (value?.pending!=='io') return value;
    await value.ready;
    return allocate();
  }
  async function upload(data,index) {
    const gpu=await ready(()=>target.createBuffer(index,data.byteLength));
    gpu.upload(0,new Uint8Array(data.buffer));
    return gpu;
  }
  const positions=[[-.8,.8],[-.8,-.8],[.8,.8],[.8,-.8]];
  const vertices=await upload(new Float32Array(positions.flatMap(([x,y])=>[x,y,.5,0,0,1,x*320,y*240])),false);
  const identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
  // At 1.6 texels per pixel, nearest selects mip 1 while linear blends
  // red and green. Disabling mip filtering must restore the red base.
  const texture=device.createTexture({size:[2,2],format:'rgba8unorm',mipLevelCount:2,
    usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
  device.queue.writeTexture({texture},new Uint32Array(4).fill(0xff0000ff),{bytesPerRow:8},[2,2]);
  device.queue.writeTexture({texture,mipLevel:1},new Uint32Array([0xff00ff00]),{},[1,1]);
  const samples=[];
  try {
    for (const Type of [Uint16Array,Uint32Array]) {
      const indices=await upload(new Type([0,1,2,3]),true);
      try {
        for (const mipFilter of [2,0,1,null]) {
          target.clear(7,0,1,0);
          const result=await ready(()=>target.drawIndexed({vertices,indices,indexSize:Type.BYTES_PER_ELEMENT,
            offset:0,start:0,base:0,primitives:2,strip:true,normalOnly:true,colored:false,
            viewport:[0,0,800,600,0,1],world:identity,view:identity,projection:identity,diffuse:[1,1,1,1],
            image:mipFilter===null?null:{texture,lod:0},repeat:true,mipFilter,
            lighting:{second:mipFilter===null?null:{toward:[0,0,1],direct:[0,1,0]},
              normal:identity.slice(0,12),ambient:[0,0,0],direct:[1,0,0],emissive:[0,0,0],
              toward:[0,0,1],normalize:true},cull:1,compare:8,mask:15,write:true,blend:false}));
          if (result!==0) throw Error('strip submission');
          const enc=device.createCommandEncoder();
          const origins=[[200,150],[600,450],[16,16]];
          origins.forEach((origin,i)=>enc.copyTextureToBuffer({texture:target.colorTexture(),origin},
            {buffer:output,offset:i*256,bytesPerRow:256},[1,1]));
          device.queue.submit([enc.finish()]);
          await output.mapAsync(GPUMapMode.READ);
          const data=new DataView(output.getMappedRange());
          samples.push([Type.BYTES_PER_ELEMENT,mipFilter,...origins.map((_,i)=>data.getUint32(i*256,true).toString(16))]);
          output.unmap();
        }
        if (Type===Uint16Array) {
          for (const colorOnly of [false,true]) {
            const data=new Float32Array(positions.flatMap(([x,y])=>
              colorOnly?[x,y,.5,0,0,0]:[x,y,.5,0,0,1,0,0,0]));
            const packed=new Uint32Array(data.buffer);
            for (let i=colorOnly?3:6;i<packed.length;i+=colorOnly?6:9) packed[i]=0x80c08040;
            const colored=await upload(data,false);
            try {
              for (const [ambient,material] of [
                [[0,0,0],false],[[.5,.25,.25],false],[[128/255,64/255,32/255],true],[null,false]
              ]) {
                target.clear(7,0,1,0);
                const lighting=ambient && {material,ambient,direct:[0,0,0],toward:[0,0,0],
                  emissive:[0,ambient[0]?16/255:0,0],normal:identity.slice(0,12)};
                const status=await ready(()=>target.drawIndexed({vertices:colored,indices,indexSize:2,
                  offset:0,start:0,base:0,primitives:2,strip:true,colored:true,colorOnly,lighting,
                  viewport:[0,0,800,600,0,1],world:identity,view:identity,projection:identity,
                  diffuse:[1,1,1,material?64/255:1],cull:1,compare:8,mask:15,write:true}));
                if (status!==0) throw Error('ambient submission');
                const copy=device.createCommandEncoder();
                copy.copyTextureToBuffer({texture:target.colorTexture(),origin:[400,300]},{buffer:output},[1,1]);
                device.queue.submit([copy.finish()]);
                await output.mapAsync(GPUMapMode.READ);
                ambientPixels.push(new DataView(output.getMappedRange()).getUint32(0,true));
                output.unmap();
              }
            } finally {colored.destroy();}
          }
          target.clear(7,0x123456,1,0);
          // With depth bound, NEVER rejects the strip. Detaching depth
          // makes the same draw visible. Rebinding must restore rejection.
          const small=await ready(()=>target.createRenderTexture(textureLayout(256,256,1,21)));
          try {
            const color={texture:small.texture,mip:0,width:256,height:256,opaque:false};
            const packet={vertices,indices,indexSize:2,offset:0,start:0,base:0,primitives:2,
              strip:true,normalOnly:true,viewport:[0,0,256,256,0,1],world:identity,view:identity,
              projection:identity,diffuse:[1,0,0,1],cull:1,compare:1,mask:7,write:false,color};
            for (const depth of [true,false,true]) {
              target.clear(depth?7:1,0xff0000ff,1,0,color);
              if (await ready(()=>target.drawIndexed({...packet,depth}))!==0) throw Error('depth toggle draw');
              const enc=device.createCommandEncoder();
              enc.copyTextureToBuffer({texture:small.texture,origin:[128,128]},{buffer:output},[1,1]);
              device.queue.submit([enc.finish()]);
              await output.mapAsync(GPUMapMode.READ);
              const pixel=new DataView(output.getMappedRange()).getUint32(0,true);
              output.unmap();
              if (pixel!==(depth?0xff0000ff:0xffff0000)) throw Error('depth toggle '+pixel.toString(16));
            }
          } finally {small.destroy();}
          for (const format of [21,32,22,33]) {
            const layout=textureLayout(1600,1200,2,format);
            const gpu=await ready(()=>target.createRenderTexture(layout));
            try {
              const color={texture:gpu.texture,mip:1,opaque:layout.opaque,width:800,height:600};
              target.clear(7,0x00121b1b,1,0,color);
              const packet={vertices,indices,indexSize:2,offset:0,start:0,base:0,primitives:2,
                strip:true,normalOnly:true,viewport:[0,0,800,600,0,1],scissor:[0,0,400,600],
                world:identity,view:identity,projection:identity,diffuse:[1,0,0,0],
                cull:1,compare:8,mask:15,write:true,blend:false,color};
              if (await ready(()=>target.drawIndexed(packet))!==0) throw Error('offscreen strip');
              const enc=device.createCommandEncoder();
              for (const [i,x] of [[0,200],[1,600],[2,200]]) {
                enc.copyTextureToBuffer({texture:i===2?target.colorTexture():gpu.texture,
                  mipLevel:i===2?0:1,origin:[x,150]},{buffer:output,offset:i*256,bytesPerRow:256},[1,1]);
              }
              device.queue.submit([enc.finish()]);
              await output.mapAsync(GPUMapMode.READ);
              const view=new DataView(output.getMappedRange());
              mipDraws.push([format,...[0,256,512].map(p=>view.getUint32(p,true))]);
              output.unmap();
              // Identical geometry and target. Only the blend pair changes.
              if (format===21) for (const [src,dst] of [[2,2],[5,6],[9,1],[2,1],[2,2],[5,2]]) {
                target.clear(7,0xff0000ff,1,0,color);
                packet.blend={src,dst};
                // Continue uses SRCALPHA/ONE. Half alpha must add half
                // the red contribution without reducing destination blue.
                if (src===5 && dst===2) packet.diffuse=[1,0,0,0.5];
                if (await ready(()=>target.drawIndexed(packet))!==0) throw Error('blend submission');
                const copy=device.createCommandEncoder();
                copy.copyTextureToBuffer({texture:gpu.texture,mipLevel:1,origin:[200,150]},
                  {buffer:output,bytesPerRow:256},[1,1]);
                device.queue.submit([copy.finish()]);
                await output.mapAsync(GPUMapMode.READ);
                blendPixels.push(new DataView(output.getMappedRange()).getUint32(0,true));
                output.unmap();
              }
            } finally { gpu.destroy(); }
          }
        }
      } finally { indices.destroy(); }
    }
  } finally { vertices.destroy(); texture.destroy(); }
  return samples;
}

async function verifyFilters(device,target,output,alphaPixels) {
  const texture=device.createTexture({size:[2,2],format:'rgba8unorm',
    usage:GPUTextureUsage.TEXTURE_BINDING|GPUTextureUsage.COPY_DST});
  device.queue.writeTexture({texture},new Uint32Array([0xff0000ff,0xff00ff00,0xffff0000,0xffffffff]),
    {bytesPerRow:8},[2,2]);
  async function ready(op) {
    const status=op();
    if (status?.pending!=='io') return status;
    await status.ready;
    return op();
  }
  const vertices=await ready(()=>target.createBuffer(false,96));
  const indices=await ready(()=>target.createBuffer(true,8));
  const identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],pixels=[];
  try {
    indices.upload(0,new Uint8Array(new Uint16Array([0,1,2,3]).buffer));
    const quad=[[-.8,.8],[-.8,-.8],[.8,.8],[.8,-.8]];
    // Constant UV forces magnification. Mirror maps V=1.875 to 0.125.
    vertices.upload(0,new Uint8Array(new Float32Array(
      quad.flatMap(([x,y])=>[x,y,.5,1.375,1.875])).buffer));
    // COUNT2 before addressing. Shift U to 1.625, then swap and
    // translate both axes to (1.75,1.25). Restore the original red.
    const shift=[...identity],swap=[0,1,0,0,1,0,0,0,-.125,-.125,1,0,0,0,0,1];
    shift[8]=.25;
    for (const [u,v,mag,textureTransform,colorOnly=false] of [
      [1,2,1],[2,2,1],[1,3,1],[3,3,1],[1,3,2],[1,2,1,shift],[1,2,1,swap],[1,2,1],
      [1,2,1,shift,true],[1,2,1,null,true]
    ]) {
      if (colorOnly) {
        const data=new Float32Array(quad.flatMap(([x,y])=>[x,y,.5,0,1.375,1.875]));
        const packed=new Uint32Array(data.buffer);
        for (let i=3;i<packed.length;i+=6) packed[i]=0x80c08040;
        vertices.upload(0,new Uint8Array(data.buffer));
      }
      target.clear(7,0,1,0);
      const status=await ready(()=>target.drawIndexed({vertices,indices,indexSize:2,strip:true,
        offset:0,start:0,base:0,primitives:2,viewport:[0,0,800,600,0,1],
        world:identity,view:identity,projection:identity,diffuse:[1,1,1,1],
        colored:colorOnly,colorOnly,image:{texture,lod:0},textureTransform,filter:{u,v,mag,min:1},cull:1,compare:8,mask:15,write:true}));
      if (status!==0) throw Error('filter submission');
      const encoder=device.createCommandEncoder();
      encoder.copyTextureToBuffer({texture:target.colorTexture(),origin:[400,300]},{buffer:output},[1,1]);
      device.queue.submit([encoder.finish()]);
      await output.mapAsync(GPUMapMode.READ);
      pixels.push(new DataView(output.getMappedRange()).getUint32(0,true));
      output.unmap();
    }
    // The red foreground is 128/255 alpha, or 64/255 after modulation.
    // A farther green quad tests whether a discarded fragment wrote depth.
    device.queue.writeTexture({texture},new Uint32Array(4).fill(0x80ffffff),{bytesPerRow:8},[2,2]);
    vertices.upload(0,new Uint8Array(new Float32Array(
      quad.flatMap(([x,y])=>[x,y,.5,.5,.5])).buffer));
    const draw=async extra=>{
      const status=await ready(()=>target.drawIndexed({vertices,indices,indexSize:2,strip:true,
        offset:0,start:0,base:0,primitives:2,viewport:[0,0,800,600,0,1],
        world:identity,view:identity,projection:identity,cull:1,compare:2,mask:15,write:true,...extra}));
      if (status!==0) throw Error('alpha submission');
    };
    const sample=async offset=>{
      const enc=device.createCommandEncoder();
      enc.copyTextureToBuffer({texture:target.colorTexture(),origin:[400,300]},{buffer:output,offset},[1,1]);
      device.queue.submit([enc.finish()]);
    };
    const far=[...identity];
    far[14]=.25;
    for (const textured of [false,true]) for (let func=1;func<=8;func++) for (const delta of [-1,0,1]) {
      target.clear(7,0xff0000ff,1,0);
      await draw({image:textured?{texture,lod:0}:null,diffuse:[1,0,0,128/255],
        alphaTest:{func,reference:(textured?64:128)+delta}});
      await sample(0);
      await draw({diffuse:[0,1,0,1],projection:far});
      await sample(256);
      await output.mapAsync(GPUMapMode.READ);
      const pair=new DataView(output.getMappedRange());
      alphaPixels.push([pair.getUint32(0,true),pair.getUint32(256,true)]);
      output.unmap();
    }
  } finally {vertices.destroy();indices.destroy();texture.destroy();}
  return pixels;
}

async function verifyStencil(device) {
  const color=device.createTexture({size:[4,1],format:'rgba8unorm',
    usage:GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.COPY_SRC});
  const depth=device.createTexture({size:[4,1],format:'depth24plus-stencil8',usage:GPUTextureUsage.RENDER_ATTACHMENT});
  const out=device.createBuffer({size:16,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  try {
    const module=device.createShaderModule({code:`
      @vertex fn vs(@builtin(vertex_index) i:u32)->@builtin(position) vec4f {
        let pt=array(vec2f(-1.,-1.),vec2f(3.,-1.),vec2f(-1.,3.));
        return vec4f(pt[i],0.5,1.);
      }
      @fragment fn fs()->@location(0) vec4f {return vec4f(1.,0.,0.,1.);}`});
    const make=(compare,pass,readMask,writeMask,mask)=>device.createRenderPipelineAsync({
      layout:'auto',vertex:{module,entryPoint:'vs'},fragment:{module,entryPoint:'fs',
        targets:[{format:color.format,writeMask:mask}]},
      depthStencil:programDepth({compare:4,write:false,stencil:{compare,pass,fail:1,depthFail:1,readMask,writeMask}})});
    const mark=await make(8,3,255,15,0),test=await make(3,1,255,255,15);
    const enc=device.createCommandEncoder();
    const pass=enc.beginRenderPass({colorAttachments:[{view:color.createView(),
      loadOp:'clear',storeOp:'store',clearValue:[0,0,1,1]}],depthStencilAttachment:{
        view:depth.createView(),depthLoadOp:'clear',depthStoreOp:'store',depthClearValue:1,
        stencilLoadOp:'clear',stencilStoreOp:'store',stencilClearValue:0xa0}});
    pass.setPipeline(mark);
    pass.setStencilReference(5);
    pass.setScissorRect(1,0,2,1);
    pass.draw(3);
    pass.setPipeline(test);
    pass.setScissorRect(0,0,4,1);
    pass.setStencilReference(0xa5);
    pass.draw(3);
    pass.end();
    enc.copyTextureToBuffer({texture:color},{buffer:out},[4,1]);
    device.queue.submit([enc.finish()]);
    await out.mapAsync(GPUMapMode.READ);
    const result=[...new Uint32Array(out.getMappedRange())];
    out.unmap();
    return result;
  } finally {color.destroy();depth.destroy();out.destroy();}
}
