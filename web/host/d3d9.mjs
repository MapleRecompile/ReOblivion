// One private adapter. The display lists are virtual desktop modes, never
// host monitor identifiers. Unsupported device methods retain the guest call.
const invalid=0x8876086c, unavailable=0x8876086a;
const name='IDirect3D9';
const modes=[[800,600],[1024,768]];
const abi=[['RegisterSoftwareDevice',2],['GetAdapterCount',1],['GetAdapterIdentifier',4],
  ['GetAdapterModeCount',3],['EnumAdapterModes',5],['GetAdapterDisplayMode',3],
  ['CheckDeviceType',6],['CheckDeviceFormat',7],['CheckDeviceMultiSampleType',7],
  ['CheckDepthStencilMatch',6],['CheckDeviceFormatConversion',5],['GetDeviceCaps',4],
  ['GetAdapterMonitor',2],['CreateDevice',7]];

export function direct3D(com) {
  com.define(name,'cacbbd81d4646d42ae8dad0147f4275c',abi);
  const {guest,span,put}=com;
  function display(p,index,frame) {
    if (!modes[index] || !span(p,16,frame)) return invalid;
    [...modes[index],60,22].forEach((v,i)=>put(p+i*4,v));
    return 0;
  }
  function run(method,[adapter,b,c,d,e,f],thread,frame) {
    if (method==='RegisterSoftwareDevice') return unavailable;
    if (method==='GetAdapterCount') return 1;
    if (adapter!==0) return ['GetAdapterModeCount','GetAdapterMonitor'].includes(method)?0:invalid;
    switch (method) {
      case 'GetAdapterIdentifier': {
        if ((b&~2) || !span(c,1100,frame)) return invalid;
        const data=new Uint8Array(1100);
        const text=(p,s)=>data.set(new TextEncoder().encode(s),p);
        text(0,'webgpu');
        text(512,'ReOblivion WebGPU');
        text(1024,'\\\\.\\DISPLAY1');
        guest.set(data,c);
        return 0;
      }
      case 'GetAdapterModeCount': return b===22?modes.length:0;
      case 'EnumAdapterModes': return b===22?display(d,c,frame):invalid;
      case 'GetAdapterDisplayMode': return display(b,1,frame);
      case 'GetAdapterMonitor': return 0x66000000;
    }
  }
  const provider={dll:'d3d9.dll',dynamic:['Direct3DCreate9'],loadRequired:true,
    words:n=>n==='Direct3DCreate9'?1:undefined,
    call:(symbol,[version])=>version===32?com.make(name,run):0};
  return {provider};
}
