// Test-only hook. Compare against the current guest lock, never save pixels.
export function captureUpload(target,device) {
  let image,done=false;
  const create=target.createTexture;
  target.createTexture=layout=>{
    if (image) throw Error('unexpected second texture');
    image=create(layout);
    return image;
  };
  return async source=>{
    if (done || !image || source.length!==8) throw Error('guest texture sequence');
    const gpu=image.texture;
    if (gpu.width!==2 || gpu.height!==1 || gpu.format!=='bgra8unorm' || gpu.mipLevelCount!==1)
      throw Error('source texture layout');
    const out=device.createBuffer({size:256,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    try {
      const cmd=device.createCommandEncoder();
      cmd.copyTextureToBuffer({texture:gpu},{buffer:out,bytesPerRow:256},[2,1]);
      device.queue.submit([cmd.finish()]);
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint8Array(out.getMappedRange());
      if (source.some((b,i)=>data[i]!==((i&3)===3?255:b))) throw Error('guest texture readback');
      out.unmap();
      done=true;
      target.createTexture=create;
    } finally { out.destroy(); }
  };
}
