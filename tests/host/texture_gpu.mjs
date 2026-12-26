import {gpuTexture,textureLayout,region} from '../../web/gpu/texture.mjs';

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
    return {formats:cases.map(row=>row[0]),verifiedBytes:checks.length};
  } finally {
    output.destroy();
    for (const resource of resources) resource.destroy();
  }
}
