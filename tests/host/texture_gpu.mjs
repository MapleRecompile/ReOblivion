import {gpuTexture,textureLayout,region,attachmentView} from '../../web/gpu/texture.mjs';

// Pack unrelated rows at independent aligned offsets, then map once after
// overwriting the guest source. Padding is deliberately excluded from checks.
export async function verifyTextureUploads(device,profile) {
  const cases=[[22,0,4,2],[21,1,4,4],[32,1,4,2],[33,0,4,4],[28,0,5,3]];
  if (profile.bc) cases.push([0x31545844,2,8,8],[0x33545844,2,8,8],[0x35545844,3,8,8]);
  const output=device.createBuffer({size:cases.length*1024,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  const encoder=device.createCommandEncoder(), resources=[], checks=[];
  try {
    for (const [i,[format,mip,w,h]] of cases.entries()) {
      const layout=textureLayout(w,h,0,format,profile.bc);
      const gpu=gpuTexture(device,layout);
      resources.push(gpu);
      const level=layout.levels[mip];
      const rect=region(layout,level,mip || format===28?undefined:[1,0,w-1,2]);
      const bytes=Uint8Array.from({length:rect.length},(_,j)=>(j*13+i*47)&255);
      const expected=bytes.slice();
      gpu.upload(mip,rect,bytes);
      if (bytes.some((value,j)=>value!==expected[j])) throw Error('upload mutated guest storage');
      bytes.fill(0);
      encoder.copyTextureToBuffer({texture:gpu.texture,mipLevel:mip,origin:[rect.x,rect.y]},
        {buffer:output,offset:i*1024,bytesPerRow:256},[rect.width,rect.height]);
      for (let y=0;y<rect.rows;y++) for (let x=0;x<rect.rowBytes;x++)
        checks.push([i*1024+y*256+x,layout.opaque && x%4===3?255:expected[y*rect.pitch+x]]);
    }
    device.queue.submit([encoder.finish()]);
    await output.mapAsync(GPUMapMode.READ);
    const data=new Uint8Array(output.getMappedRange());
    for (const [p,v] of checks) if (data[p]!==v) throw Error('texture readback byte '+p);
    output.unmap();
    return {formats:cases.map(row=>row[0]),verifiedBytes:checks.length,cube:await verifyCube(device)};
  } finally {
    output.destroy();
    for (const resource of resources) resource.destroy();
  }
}

// Upload the base level, clear six distinct render attachments at level
// one and sample the actual cube along each cardinal direction.
async function verifyCube(device) {
  const layout=textureLayout(4,4,2,32);
  layout.cube=true;
  const image=gpuTexture(device,layout,true);
  const result=device.createBuffer({size:48,usage:GPUBufferUsage.STORAGE|GPUBufferUsage.COPY_SRC});
  const read=device.createBuffer({size:48,usage:GPUBufferUsage.MAP_READ|GPUBufferUsage.COPY_DST});
  try {
    const code=`
      @group(0) @binding(0) var tex: texture_cube<f32>;
      @group(0) @binding(1) var point: sampler;
      @group(0) @binding(2) var<storage,read_write> values: array<u32>;
      @compute @workgroup_size(12)
      fn main(@builtin(local_invocation_index) i: u32) {
        let face=i%6u;
        var dir=vec3f(0);
        dir[face/2u]=select(1.,-1.,face%2u==1u);
        let pixel=textureSampleLevel(tex,point,dir,f32(i/6u));
        values[i]=pack4x8unorm(pixel);
      }`;
    const pipeline=await device.createComputePipelineAsync({layout:'auto',
      compute:{module:device.createShaderModule({code}),entryPoint:'main'}});
    const group=device.createBindGroup({layout:pipeline.getBindGroupLayout(0),entries:[
      {binding:0,resource:image.texture.createView({dimension:'cube'})},
      {binding:1,resource:device.createSampler()},{binding:2,resource:{buffer:result}}]});
    const enc=device.createCommandEncoder();
    for (let face=0;face<6;face++) {
      image.upload(0,region(layout,layout.levels[0]),new Uint8Array(64).fill(10+face),face);
      const view=attachmentView({texture:image.texture,mip:1,face});
      enc.beginRenderPass({colorAttachments:[{view,loadOp:'clear',storeOp:'store',
        clearValue:[(128+face)/255,0,0,1]}]}).end();
    }
    const pass=enc.beginComputePass();
    pass.setPipeline(pipeline);
    pass.setBindGroup(0,group);
    pass.dispatchWorkgroups(1);
    pass.end();
    enc.copyBufferToBuffer(result,0,read,0,48);
    device.queue.submit([enc.finish()]);
    await read.mapAsync(GPUMapMode.READ);
    const values=[...new Uint32Array(read.getMappedRange())];
    read.unmap();
    return values;
  } finally {image.destroy();result.destroy();read.destroy();}
}
