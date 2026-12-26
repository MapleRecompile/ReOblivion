import {display} from '../../web/gpu/display.mjs';

export async function verifyDisplay() {
  const adapter=await navigator.gpu.requestAdapter();
  const device=await adapter.requestDevice();
  const canvas=new OffscreenCanvas(1,1);
  const target=display(device,canvas);
  const context=canvas.getContext('webgpu');
  const output=device.createBuffer({size:256,usage:GPUBufferUsage.MAP_READ | GPUBufferUsage.COPY_DST});
  const samples=[];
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
    }
    const error=await device.popErrorScope();
    if (error) throw Error(error.message);
    return samples;
  } finally {
    output.destroy();
    target.close();
    device.destroy();
  }
}
