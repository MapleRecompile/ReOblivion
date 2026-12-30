import {declarationFactory} from './d3d_declaration.mjs';
import {indexedDraw} from './d3d_draw.mjs';
import {bufferFactory} from './d3d_buffer.mjs';
import {shaderFactory} from './d3d_shader.mjs';
import {deviceState} from './d3d_state.mjs';
import {textureFactory} from './d3d_texture.mjs';

// Only implemented slots can return to the guest. A reserved slot reads the
// receiver alone, reports its index and leaves the full guest frame pending.
const invalid=0x8876086c, lost=0x88760868;
const device='IDirect3DDevice9', chain='IDirect3DSwapChain9';
function slots(count,known) {
  return Array.from({length:count-3},(_,i)=>known[i+3]??['reserved'+(i+3),1]);
}
const deviceSlots=slots(119,{
  3:['TestCooperativeLevel',1],4:['GetAvailableTextureMem',1],5:['EvictManagedResources',1],
  6:['GetDirect3D',2],7:['GetDeviceCaps',2],8:['GetDisplayMode',3],9:['GetCreationParameters',2],
  13:['CreateAdditionalSwapChain',3],14:['GetSwapChain',3],15:['GetNumberOfSwapChains',1],
  16:['Reset',2],17:['Present',5],18:['GetBackBuffer',5],
  21:['SetGammaRamp',4],22:['GetGammaRamp',3],
  23:['CreateTexture',9],25:['CreateCubeTexture',8],26:['CreateVertexBuffer',7],27:['CreateIndexBuffer',7],
  28:['CreateRenderTarget',9],29:['CreateDepthStencilSurface',9],
  32:['GetRenderTargetData',3],34:['StretchRect',6],36:['CreateOffscreenPlainSurface',7],
  37:['SetRenderTarget',3],38:['GetRenderTarget',3],39:['SetDepthStencilSurface',2],
  40:['GetDepthStencilSurface',2],41:['BeginScene',1],42:['EndScene',1],43:['Clear',7],
  44:['SetTransform',3],45:['GetTransform',3],46:['MultiplyTransform',3],
  47:['SetViewport',2],48:['GetViewport',2],49:['SetMaterial',2],50:['GetMaterial',2],
  51:['SetLight',3],52:['GetLight',3],53:['LightEnable',3],54:['GetLightEnable',3],
  55:['SetClipPlane',3],56:['GetClipPlane',3],
  57:['SetRenderState',3],58:['GetRenderState',3],
  65:['SetTexture',3],66:['GetTextureStageState',4],67:['SetTextureStageState',4],
  68:['GetSamplerState',4],69:['SetSamplerState',4],
  75:['SetScissorRect',2],76:['GetScissorRect',2],
  81:['DrawPrimitive',4],82:['DrawIndexedPrimitive',7],
  86:['CreateVertexDeclaration',3],87:['SetVertexDeclaration',2],88:['GetVertexDeclaration',2],
  89:['SetFVF',2],90:['GetFVF',2],91:['CreateVertexShader',3],
  92:['SetVertexShader',2],93:['GetVertexShader',2],
  94:['SetVertexShaderConstantF',4],95:['GetVertexShaderConstantF',4],
  96:['SetVertexShaderConstantI',4],97:['GetVertexShaderConstantI',4],
  98:['SetVertexShaderConstantB',4],99:['GetVertexShaderConstantB',4],
  100:['SetStreamSource',5],101:['GetStreamSource',5],104:['SetIndices',2],105:['GetIndices',2],
  106:['CreatePixelShader',3],
  107:['SetPixelShader',2],108:['GetPixelShader',2],
  109:['SetPixelShaderConstantF',4],110:['GetPixelShaderConstantF',4],
  111:['SetPixelShaderConstantI',4],112:['GetPixelShaderConstantI',4],
  113:['SetPixelShaderConstantB',4],114:['GetPixelShaderConstantB',4],
  118:['CreateQuery',3]
});
const chainSlots=slots(10,{3:['Present',6],4:['GetFrontBufferData',2],5:['GetBackBuffer',4],
  6:['GetRasterStatus',2],7:['GetDisplayMode',2],8:['GetDevice',2],9:['GetPresentParameters',2]});
const surface='IDirect3DSurface9';
const surfaceSlots=slots(17,{3:['GetDevice',2],10:['GetType',1],11:['GetContainer',3],
  12:['GetDesc',2],13:['LockRect',4],14:['UnlockRect',1]});
const bits=new DataView(new ArrayBuffer(4));

export function deviceFactory(com,windows,modes,caps,reserve,profile) {
  const textures=textureFactory(com,reserve,profile);
  com.define(device,'963b22d07abffd4392bda43b0d82b9eb',deviceSlots);
  com.define(chain,'f2504979fcad8a45905e10a10b0b503b',chainSlots);
  com.define(surface,'3aaffb0cf69f9a4299b3a2796af8b89b',surfaceSlots,'IDirect3DResource9');
  const shaders=shaderFactory(com);
  const buffers=bufferFactory(com,reserve,profile);
  const {get,put,span,retain,drop}=com;
  const declarations=declarationFactory(com,profile);
  let target,state,live=0;
  function attach(display) {
    if (target || !['resize','clear','present','lost','close'].every(k=>typeof display?.[k]==='function'))
      throw Error('invalid display attachment');
    target=display;
  }
  function read(p,hwnd,frame) {
    if (!span(p,56,frame)) return;
    const params=Array.from({length:14},(_,i)=>get(p+4*i));
    const [w,h]=params;
    if (!modes.some(([x,y])=>x===w && y===h)) return;
    // Fullscreen DISCARD, X8R8G8B8 + D24S8, quality index zero.
    const samples=params[4];
    if ((samples!==0 && samples!==4) || params.slice(2).join()!==[22,1,samples,0,1,hwnd,0,1,75,0,0,1].join()) return;
    return params;
  }
  function write(p,data,frame,ref) {
    if (!span(p,data.length*4,frame)) return invalid;
    if (ref) retain(ref);
    data.forEach((n,i)=>put(p+4*i,n));
    return 0;
  }
  function create(owner,thread,frame,type,hwnd,flags,p,out) {
    if (!target) return {pending:'D3D9 device creation'};
    if (live || !windows.has(hwnd) || !span(out,4,frame) || (out<p+56 && p<out+4)) return invalid;
    if (type!==1 || flags!==0x54) return {pending:'unsupported D3D9 device flags'};
    let params=read(p,hwnd,frame);
    if (!params) return invalid;
    const resize=target.resize(params[0],params[1],params[4] || 1);
    if (resize!==0) return resize;
    let scene=false,swap=0,color,depth=true,scratchColor,explicit;
    // D3DGAMMARAMP is three consecutive arrays of 256 little-endian WORDs.
    const gamma=Uint16Array.from({length:768},(_,i)=>(i&255)*257);
    const gammaBytes=new Uint8Array(gamma.buffer);
    const depthSurfaces=new Map();
    function createDepth([width,height,format,samples,quality,discard,out,shared],frame) {
      if (!span(out,4,frame) || !width || !height || width>4096 || height>4096 ||
          format!==75 || (samples!==0 && samples!==4) || quality || shared) return invalid;
      if (target.lost()) return lost;
      if (!target.createDepthSurface || !target.bindDepthSurface)
        return {pending:'D3D9 explicit depth surface'};
      const gpu=target.createDepthSurface(width,height,samples || 1);
      if (gpu?.pending) return gpu;
      if (!gpu) return 0x8876017c;
      function query(method,[p],t,callFrame) {
        switch (method) {
          case 'GetDevice': return write(p,[live],callFrame,live);
          case 'GetType': return 1;
          case 'GetDesc': return write(p,[format,1,2,0,samples,quality,width,height],callFrame);
          case 'LockRect': case 'UnlockRect': return invalid;
        }
      }
      const ptr=com.make(surface,query,()=>{
        depthSurfaces.delete(ptr);
        gpu.destroy();
        drop(live);
      });
      retain(live);
      depthSurfaces.set(ptr,{ptr,width,height,samples,gpu});
      put(out,ptr);
      return 0;
    }
    // TES4 may bind a full-size single-sample depth surface to a smaller
    // texture during MSAA rendering. A full clear starts a private depth
    // interval for that exact extent. A rebind invalidates the interval.
    function depthCompatible(flags=0) {
      if (!color) return !explicit || (explicit.width===params[0] && explicit.height===params[1] &&
        explicit.samples===params[4]);
      if (explicit?.samples) return false;
      if (scratchColor===color) return true;
      const width=explicit?.width??params[0],height=explicit?.height??params[1];
      if (color.width===width && color.height===height) return true;
      if (color.mip || color.width>width || color.height>height) return false;
      return color.face===undefined?flags===7:
        color.width===256 && color.height===256 && (flags&6)===6;
    }
    state=deviceState(com,params[0],params[1]);
    // Change only the implicit chain between frames. Keep textures, COM
    // handles, shaders and the rest of the guest's render state alive.
    target.setOutputSize=async (width,height)=>{
      if (scene || color || explicit || !modes.some(([w,h])=>w===width && h===height))
        throw Error('invalid display mode change');
      if (width===params[0] && height===params[1]) return;
      const allocate=()=>target.resize(width,height,params[4] || 1);
      let result=allocate();
      if (result?.ready) {
        await result.ready;
        result=allocate();
      }
      if (result!==0) throw Error('display mode change failed');
      params[0]=width;
      params[1]=height;
      state.resetViewport(width,height);
    };
    // Each implicit attachment has one live COM view while externally held.
    // Device and swap-chain queries for the back buffer alias that same view.
    const attachments=[0,0];
    function getSurface(index,out,frame) {
      if (!span(out,4,frame)) return invalid;
      const existing=attachments[index];
      if (existing) return write(out,[existing],frame,existing);
      function query(method,[p],t,callFrame) {
        switch (method) {
          case 'GetDevice': return write(p,[live],callFrame,live);
          case 'GetType': return 1;
          case 'GetDesc': return write(p,[params[index?10:2],1,index?2:1,0,
            params[4],params[5],params[0],params[1]],callFrame);
        }
      }
      const ptr=com.make(surface,query,()=>{attachments[index]=0;drop(live);});
      retain(live);
      attachments[index]=ptr;
      put(out,ptr);
      return 0;
    }
    function setColor(index,ptr) {
      if (index || !ptr) return invalid;
      const next=ptr===attachments[0]?undefined:textures.renderView(ptr);
      if (!next && ptr!==attachments[0]) return invalid;
      if (target.lost()) return lost;
      // The implicit back buffer belongs to the swap chain. Hold a separate
      // reference only for a bound texture level, including across rebinds.
      if (next) retain(ptr);
      const previous=color;
      if (next!==color) scratchColor=undefined;
      color=next;
      state.resetViewport(next?.width??params[0],next?.height??params[1]);
      if (previous) drop(previous.ptr);
      return 0;
    }
    function displayMode(p,frame) {
      return write(p,[params[0],params[1],60,params[2]],frame);
    }
    function present(args) {
      if (scene || args.some(Boolean)) return invalid;
      return target.lost()?lost:target.present();
    }
    function runChain(method,args,t,frame) {
      const [p]=args;
      switch (method) {
        case 'Present': return present(args);
        case 'GetBackBuffer': return p || args[1]?invalid:getSurface(0,args[2],frame);
        case 'GetDevice': return write(p,[live],frame,live);
        case 'GetDisplayMode': return displayMode(p,frame);
        case 'GetPresentParameters': return write(p,params,frame);
      }
    }
    function run(method,args,t,frame) {
      // indexedDraw already unpacks the complete six-word draw frame.
      // State writes remain valid even while the display is lost.
      switch (method) {
        case 'SetVertexShaderConstantF':
        case 'SetPixelShaderConstantF':
          return target.lost()?lost:shaders.transfer(method,args[0],args[1],args[2],frame);
        case 'SetTexture':
          return target.lost()?lost:textures.bind(args[0],args[1]);
        case 'SetSamplerState':
        case 'SetRenderState':
        case 'SetTextureStageState':
          return state.call(method,args[0],args[1],args[2],frame);
        case 'DrawIndexedPrimitive':
          if (!scene) return invalid;
          if (target.lost()) return lost;
          if (depth && !depthCompatible())
            return {pending:'D3D9 depth draw extent'};
          if (shaders.bound.vs || shaders.bound.ps) {
            const elements=declarations.elements();
            if (!target.drawProgrammable || !shaders.bound.vs || !shaders.bound.ps || !elements)
              return {pending:'D3D9 indexed draw: programmable pipeline'};
            return indexedDraw(target,buffers,textures,state,0,depth,color,args,{
              vs:shaders.bound.vs.compiled,ps:shaders.bound.ps.compiled,
              elements,constants:shaders.constants
            });
          }
          return indexedDraw(target,buffers,textures,state,declarations.layout(),depth,color,args,undefined,declarations);
      }
      const [a,b,c,d,e,f]=args;
      switch (method) {
        case 'SetGammaRamp':
          if (a || b>1 || !span(c,gammaBytes.length,frame)) return invalid;
          gammaBytes.set(com.guest.subarray(c,c+gammaBytes.length));
          target.setGammaRamp?.(gamma);
          return 0;
        case 'GetGammaRamp':
          if (a || !span(b,gammaBytes.length,frame)) return invalid;
          com.guest.set(gammaBytes,b);
          return 0;
        case 'CreateQuery':
          // No sample-count readback on this adapter. The guest checks
          // the output pointer at 00859617 and handles unavailable queries.
          if (a!==9) return;
          if (b && !span(b,4,frame)) return invalid;
          if (b) put(b,0);
          return 0x8876086a; // D3DERR_NOTAVAILABLE, also for capability probes
        case 'CreateVertexShader': return shaders.create(live,target,'vs',a,b,frame);
        case 'CreatePixelShader': return shaders.create(live,target,'ps',a,b,frame);
        case 'SetVertexShader': return target.lost()?lost:shaders.bind('vs',a);
        case 'SetPixelShader': return target.lost()?lost:shaders.bind('ps',a);
        case 'GetVertexShader': return shaders.read('vs',a,frame);
        case 'GetPixelShader': return shaders.read('ps',a,frame);
        case 'GetVertexShaderConstantF':
        case 'GetPixelShaderConstantF':
        case 'SetVertexShaderConstantI': case 'GetVertexShaderConstantI':
        case 'SetPixelShaderConstantI': case 'GetPixelShaderConstantI':
        case 'SetVertexShaderConstantB': case 'GetVertexShaderConstantB':
        case 'SetPixelShaderConstantB': case 'GetPixelShaderConstantB':
          return target.lost()?lost:shaders.transfer(method,a,b,c,frame);
        case 'SetStreamSource': return target.lost()?lost:buffers.bind(a,b,c,d);
        case 'SetIndices': return target.lost()?lost:buffers.bind(-1,a);
        case 'CreateVertexDeclaration': return target.lost()?lost:declarations.create(live,a,b,frame);
        case 'SetVertexDeclaration': return target.lost()?lost:declarations.bind(a);
        case 'GetVertexDeclaration': return declarations.read(live,a,frame);
        case 'SetFVF': return target.lost()?lost:declarations.setFVF(a);
        case 'GetFVF': return write(a,[declarations.fvf()],frame);
        case 'GetStreamSource': case 'GetIndices': return invalid;
        case 'CreateVertexBuffer': return buffers.create(live,target,false,args,frame);
        case 'CreateIndexBuffer': return buffers.create(live,target,true,args,frame);
        case 'CreateTexture': return textures.create(live,target,args,frame);
        case 'CreateCubeTexture': return textures.createCube(live,target,args,frame);
        case 'EvictManagedResources': buffers.evict(); return textures.evict();
        case 'TestCooperativeLevel': return target.lost()?lost:0;
        case 'GetDirect3D': return write(a,[owner],frame,owner);
        case 'GetDeviceCaps': return caps(a,frame);
        case 'GetDisplayMode': return a?invalid:displayMode(b,frame);
        case 'GetCreationParameters': return write(a,[0,type,hwnd,flags],frame);
        case 'GetNumberOfSwapChains': return 1;
        case 'SetRenderTarget': return setColor(a,b);
        case 'GetRenderTarget':
          if (a) return invalid;
          return color?write(b,[color.ptr],frame,color.ptr):getSurface(0,b,frame);
        case 'GetBackBuffer': return a || b || c?invalid:getSurface(0,d,frame);
        case 'CreateOffscreenPlainSurface': return textures.createOffscreen(live,target,args,frame);
        case 'GetRenderTargetData': return textures.readTarget(target,a,b,t);
        case 'StretchRect': {
          // TES4 resolves the multisampled scene to a texture before its
          // image-space passes. Only full-surface, unscaled resolves apply.
          const dst=textures.renderView(c);
          const full=p=>!p || (span(p,16,frame) && !get(p) && !get(p+4) &&
            get(p+8)===params[0] && get(p+12)===params[1]);
          if (!a || a!==attachments[0] || params[4]!==4 || !dst ||
              dst.width!==params[0] || dst.height!==params[1] || ![21,22].includes(dst.format) ||
              !full(b) || !full(d) || e>2 || !target.resolveBackBuffer)
            return {pending:'D3D9 unsupported StretchRect'};
          return target.lost()?lost:target.resolveBackBuffer(dst);
        }
        case 'CreateDepthStencilSurface': return createDepth(args,frame);
        case 'SetDepthStencilSurface': {
          const next=depthSurfaces.get(a);
          if (a && a!==attachments[1] && !next) return invalid;
          if (target.lost()) return lost;
          if (next!==explicit) {
            if (next) retain(a);
            target.bindDepthSurface(next?.gpu);
            const previous=explicit;
            explicit=next;
            if (previous) drop(previous.ptr);
            scratchColor=undefined;
          }
          if (!a) scratchColor=undefined;
          depth=!!a;
          return 0;
        }
        case 'GetDepthStencilSurface':
          if (explicit) return write(a,[explicit.ptr],frame,explicit.ptr);
          if (depth) return getSurface(1,a,frame);
          if (!span(a,4,frame)) return invalid;
          put(a,0);
          return 0x88760866; // D3DERR_NOTFOUND
        case 'GetSwapChain':
          if (a || !span(b,4,frame)) return invalid;
          if (swap) retain(swap);
          else {
            swap=com.make(chain,runChain,()=>{swap=0;drop(live);});
            retain(live);
          }
          put(b,swap);
          return 0;
        case 'Reset': {
          if (scene || swap || depthSurfaces.size || buffers.hasDefault() || textures.hasTargets() || attachments.some(Boolean) || t!==thread) return invalid;
          const next=read(a,hwnd,frame);
          if (!next) return invalid;
          const result=target.resize(next[0],next[1],next[4] || 1);
          if (result!==0) return result;
          state=deviceState(com,next[0],next[1]);
          textures.clearBindings();
          buffers.clearBindings();
          declarations.bind(0);
          shaders.reset();
          buffers.evict();
          textures.evict();
          params=next;
          depth=true;
          for (const offset of [0,4,12]) put(a+offset,0);
          return 0;
        }
        case 'Present': return present(args);
        case 'BeginScene':
          if (scene) return invalid;
          if (target.lost()) return lost;
          scene=true;
          return 0;
        case 'EndScene':
          if (!scene) return invalid;
          scene=false;
          return 0;
        case 'Clear': {
          if (!c || (c&~7)) return invalid;
          const coverage=state.clearCoverage(a,b,frame);
          if (coverage==='invalid') return invalid;
          bits.setUint32(0,e,true);
          const z=bits.getFloat32(0,true);
          if ((c&2) && !(z>=0 && z<=1)) return invalid;
          if ((c&6) && !depth) return invalid;
          if (coverage==='empty') return target.lost()?lost:0;
          if (coverage==='partial') return {pending:'D3D9 partial clear'};
          if ((c&6) && !depthCompatible(c))
            return {pending:'D3D9 depth clear extent',width:color?.width,height:color?.height,mip:color?.mip,face:color?.face};
          if (target.lost()) return lost;
          const result=color?target.clear(c,d,z,f,color):target.clear(c,d,z,f);
          if (!result && color && (c&6)===6) scratchColor=color;
          return result;
        }
        default: return state.call(method,a,b,c,frame);
      }
    }
    live=com.make(device,run,()=>{
      textures.clearBindings();
      buffers.clearBindings();
      declarations.bind(0);
      shaders.reset();
      live=0;
      state=undefined;
      target.close();
      drop(owner);
    });
    retain(owner);
    put(out,live);
    return 0;
  }
  function loadTexture(device,args,frame,initialize) {
    if (!live || live!==device || !target || target.lost()) return invalid;
    return textures.create(live,target,args,frame,initialize);
  }
  return {create,attach,loadTexture,copySurface:textures.copySurface,drawSnapshot:()=>state && ({
    ...state.snapshot(),declaration:declarations.snapshot(),streams:buffers.bound(),
    programs:Object.fromEntries(Object.entries(shaders.bound).map(([stage,row])=>[stage,row && {
      bytes:row.bytes.slice(),reflection:row.compiled.result.reflection
    }]))
  }),stateStats:()=>state && {...state.stats(),...state.lighting(),fvf:declarations.fvf(),bindings:buffers.bound()},bufferStats:buffers.stats,textureStats:textures.stats,shaderStats:shaders.stats};
}
