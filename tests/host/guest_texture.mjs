// Test-only hook. Compare against the current guest lock, never save pixels.
export function captureUpload(target,device) {
  let image;
  const create=target.createTexture;
  target.createTexture=layout=>{
    if (image) throw Error('unverified texture');
    image=create(layout);
    return image;
  };
  return async (source,width,height)=>{
    if (!image || source.length!==width*height*4) throw Error('guest texture sequence');
    const gpu=image.texture;
    if (gpu.width!==width || gpu.height!==height || gpu.format!=='bgra8unorm' || gpu.mipLevelCount!==1)
      throw Error('source texture layout');
    const stride=Math.ceil(width*4/256)*256;
    const out=device.createBuffer({size:stride*height,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    try {
      const cmd=device.createCommandEncoder();
      cmd.copyTextureToBuffer({texture:gpu},{buffer:out,bytesPerRow:stride},[width,height]);
      device.queue.submit([cmd.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint8Array(out.getMappedRange());
      for (let y=0;y<height;y++) {
        const row=source.subarray(y*width*4,(y+1)*width*4);
        if (row.some((b,i)=>data[y*stride+i]!==((i&3)===3?255:b))) throw Error('guest texture readback');
      }
      out.unmap();
      image=undefined;
    } finally { out.destroy(); }
  };
}
