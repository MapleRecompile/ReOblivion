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
