// Node diagnostic only. Check the allocation/retry protocol without a GPU.
// Keep presentation opt-in so ordinary traces stop at the first Present.
export function mockDisplay({firstFrame=false,menu=false,world=false,replay=false,currentCell,sceneSwaps,fromCavern=false,fromSubterrane=false,fromSanctum=false,fromSewer=false,cross=false,returning=false,leavingSewer}={}) {
  let waiting=false,bytes;
  const surfaces=new WeakSet();
  let previousFog,exteriorSky=false;
  function unexpected() { throw Error('unexpected frame on mock display'); }
  const target={
    drawIndexed(packet) {
      if (packet.image) {
        const {width,height,format}=packet.image.layout;
        if (!width || !height || !format) unexpected();
      }
      if (!packet.primitives || packet.indexSize!==2 || packet.offset || packet.start)
        return {pending:'unexpected indexed draw'};
      return 0;
    },
    createBuffer(indices,size) {
      const shadow=new Uint8Array(size);
      return {shadow:replay?shadow:undefined,upload:(offset,data)=>shadow.set(data,offset),destroy(){}};
    },
    createDepthSurface(width,height) {
      return {width,height,destroy(){}};
    },
    bindDepthSurface() {},
    createRenderTexture(layout) {
      const texture={layout};
      surfaces.add(texture);
      return {texture,destroy(){surfaces.delete(texture);}};
    },
    createTexture(layout) {
      if (replay) {
        const shadow=new Uint8Array(layout.bytes);
        return {texture:{shadow},upload(i,rect,data) {
          for (let r=0;r<rect.rows;r++)
            shadow.set(data.subarray(r*rect.pitch,r*rect.pitch+rect.rowBytes),rect.start+r*rect.pitch);
        },destroy(){}};
      }
      bytes=[];
      return {texture:{layout},upload:(i,rect,data,face=0)=>{(bytes[face]??=[])[i]=data.slice();},destroy(){}};
    },
    resize(w,h) {
      if (w!==640 || h!==480) throw Error('unexpected guest dimensions');
      if (waiting) return 0;
      waiting=true;
      return {pending:'io',ready:Promise.resolve()};
    },
    clear(flags,color,z,stencil,offscreen) {
      // XCLL fog RGB in the 1.0.228 master, bytes 8..10. D3D9's
      // renderer also passes this color when clearing only depth/stencil.
      const cell=world && currentCell?.();
      // The Sanctum shares the Subterrane's RGB, but not its fog distances.
      const fog=cell===0x272f2?0x223129:cell===0x22288 || cell===0x22282?0x131c1c:cell===0x380bd?0x171814:cell===0x22ff6?0x181a15:0x121b1b;
      // The exterior has weather-driven clears instead of an XCLL RGB.
      // Only allow the exit and, on the longer route, the two adjacent cells.
      const travel=fromSewer && leavingSewer?.();
      const outside=travel && (cell===0x5e3d || cross && (cell===0x5e3e || cell===0x5e1f));
      // At the return door the guest has switched cells but the outdoor
      // pass can still clear depth. Its weather RGB may change between
      // passes. Retire this allowance on the first interior fog clear.
      const finishingSky=returning && travel && cell===0x272f2 && exteriorSky;
      if (!outside && !finishingSky) exteriorSky=false;
      if ((outside || finishingSky) && exteriorSky && !offscreen && flags===7 && color===0xff7f7f7f && z===1 && stencil===0)
        return 0;
      const sky=(outside || finishingSky && color!==fog) && Number.isInteger(color) && color>=0 && color<=0xffffff;
      const sourceFog=outside?0x223129:cell===0x272f2?(fromSewer?0x121b1b:0x131c1c):cell===0x22282 && fromSanctum?0x121b1b:cell===0x22288?(fromSubterrane?0x121b1b:0x171814):cell===0x380bd?(fromCavern?0x121b1b:0x181a15):cell===0x22ff6?0x121b1b:undefined;
      if (world && offscreen && surfaces.has(offscreen.texture)) {
        const {layout}=offscreen.texture;
        // The previous scene can finish a depth-only clear after the cell
        // pointer switches. No color attachment is written by this call.
        const depthOnly=flags===2 && (sky || color===fog || (sourceFog!==undefined && color===sourceFog)) &&
          offscreen.width===640 && offscreen.height===480;
        const level=layout.levels[offscreen.mip];
        if (!level || level.w!==offscreen.width || level.h!==offscreen.height ||
            layout.opaque!==offscreen.opaque || (!depthOnly && ![1,7].includes(flags)) || z!==1 || stencil!==0 ||
            !Number.isInteger(color) || color<0 || color>0xffffffff) unexpected();
        return 0;
      }
      if (world && !offscreen && (flags===1 || flags===6) && z===1 && stencil===0) {
        // The renderer may still be finishing the previous cell. Retire
        // its color as soon as the first destination color clear arrives.
        // Direct ladder Continue briefly clears a different color between
        // the first and third scene swaps, even after clearing the room RGB.
        const frame=fromSewer && sceneSwaps?.();
        const loading=cell===0x272f2 && frame>=1 && frame<=2 && color===0x15140b;
        if (loading || sky || color===fog || (sourceFog!==undefined && color===previousFog && color===sourceFog)) {
          if (flags===1) {
            previousFog=color;
            exteriorSky=sky;
          }
          return 0;
        }
      }
      if ((flags!==6 && !(menu && flags===7)) || color!==0xff000000 || z!==1 || stencil!==0 || offscreen) unexpected();
      return 0;
    },
    close:unexpected,present:()=>firstFrame?0:{pending:'mock presentation'},lost:()=>false
  };
  function verifyUpload(data,w,h,format,mip=0,count=1,face=0) {
    const level=bytes?.[face]?.[mip];
    if (data.length!==level?.length || level.some((v,i)=>v!==data[i]))
      throw Error('mock upload mismatch');
  }
  return {target,verifyUpload};
}

// Optional local reference. Node translates real tokens but never creates a GPU module.
export async function localShaders() {
  const {readFile}=await import('node:fs/promises');
  const {createHash}=await import('node:crypto');
  const {shaderCompiler}=await import('../web/gpu/shaders.mjs');
  const path=new URL('../../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js',import.meta.url);
  const digest=createHash('sha256').update(await readFile(path)).digest('hex');
  if (digest!=='f3b2a2bc7eca96aeb6c1ef255aa16af4a129ec781baaf9218598db051f2c4873')
    throw Error('unverified v86 translator');
  return shaderCompiler((await import(path.href)).default);
}
