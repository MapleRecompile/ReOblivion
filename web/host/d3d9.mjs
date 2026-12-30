import {deviceFactory} from './d3d_device.mjs';

// One private adapter. The display lists are virtual desktop modes, never
// host monitor identifiers. Unsupported device methods retain the guest call.
const invalid=0x8876086c, unavailable=0x8876086a;
const name='IDirect3D9';
// Fullscreen modes supported by both the engine and the playable canvas.
export const modes=[[640,480],[800,600],[1024,768]];
const abi=[['RegisterSoftwareDevice',2],['GetAdapterCount',1],['GetAdapterIdentifier',4],
  ['GetAdapterModeCount',3],['EnumAdapterModes',5],['GetAdapterDisplayMode',3],
  ['CheckDeviceType',6],['CheckDeviceFormat',7],['CheckDeviceMultiSampleType',7],
  ['CheckDepthStencilMatch',6],['CheckDeviceFormatConversion',5],['GetDeviceCaps',4],
  ['GetAdapterMonitor',2],['CreateDevice',7]];

const color=new Set([21,22,32,33]); // 8-bit BGRA/RGBA, with or without alpha
const depth=new Set([75,80]);        // D24S8 and D16
const msaa4=new Set([21,22,75]);     // BGRA back buffer and D24S8
const compressed=new Set([0x31545844,0x33545844,0x35545844]);
const texture=new Set([...color,28]); // A8 maps to coverage in R8
const adapterFormat=f=>f===22;
const pair=(fmt,back)=>fmt===22 && (back===22 || back===21);

// A constrained discovery profile, not a claim that every D3D state already
// renders. WebGPU supports 4x MSAA with one quality level on the display formats.
function caps(com,p,frame,limits,cube,enhancedShaders) {
  if (!com.span(p,304,frame)) return invalid;
  const bytes=new Uint8Array(304), view=new DataView(bytes.buffer);
  const words=(offset,...values)=>values.forEach((n,i)=>view.setUint32(offset+4*i,n,true));
  const side=Math.min(4096,limits.maxTextureDimension2D??4096);
  const streams=Math.min(8,limits.maxVertexBuffers??8);
  const samplers=Math.min(8,limits.maxSampledTexturesPerShaderStage??8);
  words(0,1,0,0,0x20000,0,1,0,0x9a400); // HAL, interval one, hardware VP and rasterization
  words(32,0x70,0x1000010,255,0x33,0x33,255,0x20208);
  words(60,cube?0x804:4,0x3030300,cube?0x3030300:0,0,7);
  words(88,side,side,0,side,side,1);
  view.setFloat32(112,1e10,true);
  words(136,0xff,8,0xe,8,samplers,0,0,0,0,0);
  view.setFloat32(176,1,true);
  words(180,0xfffff,0xffffff,streams,2048,0xfffe0200,256,0xffff0200);
  view.setFloat32(208,8,true);
  words(232,1,0,1,0);
  // TES4 tier 5 needs 32 PS 2.x temporaries and more than 96 instruction slots.
  words(248,0,1,12,1,0,0,enhancedShaders?32:12,0,enhancedShaders?512:96);
  com.guest.set(bytes,p);
  return 0;
}

export function direct3D(com,{bc=false,cube=false,enhancedShaders=false,limits={}}={},windows=new Map(),reserve) {
  com.define(name,'cacbbd81d4646d42ae8dad0147f4275c',abi);
  const devices=deviceFactory(com,windows,modes,(p,frame)=>caps(com,p,frame,limits,cube,enhancedShaders),reserve,{bc,limits});
  const {guest,span,put}=com;
  function display(p,index,frame) {
    if (!modes[index] || !span(p,16,frame)) return invalid;
    [...modes[index],60,22].forEach((v,i)=>put(p+i*4,v));
    return 0;
  }
  function run(method,[adapter,b,c,d,e,f],thread,frame,self) {
    if (method==='RegisterSoftwareDevice') return unavailable;
    if (method==='GetAdapterCount') return 1;
    if (adapter!==0) return ['GetAdapterModeCount','GetAdapterMonitor'].includes(method)?0:invalid;
    switch (method) {
      case 'GetAdapterIdentifier': {
        if ((b&~2) || !span(c,1100,frame)) return invalid;
        const data=new Uint8Array(1100);
        const text=(p,s)=>data.set(new TextEncoder().encode(s),p);
        // TES4 selects its extended SM2 shader package by driver prefix.
        // Keep the virtual adapter description independent of the host GPU.
        text(0,enhancedShaders?'nv-webgpu':'webgpu');
        text(512,'ReOblivion WebGPU');
        text(1024,'\\\\.\\DISPLAY1');
        guest.set(data,c);
        return 0;
      }
      case 'GetAdapterModeCount': return b===22?modes.length:0;
      case 'EnumAdapterModes': return b===22?display(d,c,frame):invalid;
      case 'GetAdapterDisplayMode': return display(b,modes.length-1,frame);
      case 'GetAdapterMonitor': return 0x66000000;
      case 'CreateDevice': return devices.create(self,thread,frame,b,c,d,e,f);
    }
    if (b!==1) return unavailable;
    switch (method) {
      case 'GetDeviceCaps': return caps(com,c,frame,limits,cube,enhancedShaders);
      case 'CheckDeviceType': return pair(c,d) || (e && c===22 && d===0)?0:unavailable;
      case 'CheckDeviceFormat': {
        if (e===5) return cube && adapterFormat(c) && !(d&~0x280001) && color.has(f)?0:unavailable;
        // A16B16G16R16F supports render targets, filtering and post-pixel blending.
        if (e===3 && f===113 && enhancedShaders) return adapterFormat(c) && !(d&~0xa0001)?0:unavailable;
        if (!adapterFormat(c) || ![1,3].includes(e) || (d&~0x280003)) return unavailable;
        if (d&2) return !(d&1) && e===1 && depth.has(f)?0:unavailable;
        if (e===3 && f===50) return d&1?unavailable:0;
        if (e===3 && [81,114,116].includes(f))
          return d===0 || (d===1 && f!==81)?0:unavailable;
        if (d&1) return color.has(f)?0:unavailable;
        return texture.has(f) || (bc && e===3 && compressed.has(f))?0:unavailable;
      }
      case 'CheckDeviceMultiSampleType':
        if (e===0 ? !(color.has(c) || depth.has(c)) : e!==4 || !msaa4.has(c)) return unavailable;
        if (f && !span(f,4,frame)) return invalid;
        if (f) put(f,1);
        return 0;
      case 'CheckDepthStencilMatch':
        return adapterFormat(c) && (color.has(d) || (enhancedShaders && d===113)) && depth.has(e)?0:unavailable;
      case 'CheckDeviceFormatConversion':
        return pair(c,d) || (color.has(c) && c===d)?0:unavailable;
    }
  }
  const provider={dll:'d3d9.dll',dynamic:['Direct3DCreate9'],loadRequired:true,
    words:n=>n==='Direct3DCreate9'?1:undefined,
    call:(symbol,[version])=>version===32?com.make(name,run):0};
  return {provider,attach:devices.attach,loadTexture:devices.loadTexture,copySurface:devices.copySurface,drawSnapshot:devices.drawSnapshot,stateStats:devices.stateStats,bufferStats:devices.bufferStats,textureStats:devices.textureStats,shaderStats:devices.shaderStats};
}
