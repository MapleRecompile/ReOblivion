// Logical payload of live D3D resources backed by WebGPU, excluding the
// canvas, driver alignment, caches, internal renderer and readback buffers.
export function textureBytes(layout) {
  const {gpuFormat,levels,cube}=layout;
  const block=gpuFormat.startsWith('bc')?4:1;
  const unit=block===4?(gpuFormat.startsWith('bc1-')?8:16):
    gpuFormat==='r8unorm'?1:gpuFormat==='rgba32float'?16:gpuFormat==='rgba16float'?8:4;
  return levels.reduce((sum,{w,h})=>sum+Math.ceil(w/block)*Math.ceil(h/block)*unit,0)*(cube?6:1);
}

export function trackDisplayMemory(target) {
  const bytes={images:0,depth:0,buffers:0};
  for (const [method,key,size] of [
    ['createTexture','images',textureBytes],
    ['createRenderTexture','images',textureBytes],
    ['createDepthSurface','depth',(w,h)=>w*h*4],
    ['createBuffer','buffers',(_,n)=>n]
  ]) {
    const allocate=target[method];
    target[method]=function(...args) {
      const row=allocate.apply(this,args);
      if (!row || row.pending) return row;
      const cost=size(...args),destroy=row.destroy;
      bytes[key]+=cost;
      let live=true;
      row.destroy=function() {
        if (!live) throw Error('resource released twice');
        destroy.call(this);
        live=false;
        bytes[key]-=cost;
      };
      return row;
    };
  }
  return ()=>({...bytes,total:bytes.images+bytes.depth+bytes.buffers});
}
