import {deviceState} from './device_state.mjs';
// ANSI DirectInput 8. Interface method arities include the COM receiver.
export const inputIID='308079bf3a48a24daa995d64ed369700';
export const deviceIID='8010d45415dc3348a41b748f73a38179';
const root='IDirectInput8A', device='IDirectInputDevice8A';
const system=[
  {kind:'mouse',id:'602b1d6fa0d5cf11bfc7444553540000',type:0x212,category:2},
  {kind:'keyboard',id:'612b1d6fa0d5cf11bfc7444553540000',type:0x413,category:3}
];
const invalid=0x80070057, noInterface=0x80004002, acquired=0x800700aa;
const rootABI=[['CreateDevice',4],['EnumDevices',5],['GetDeviceStatus',2],['RunControlPanel',3],
  ['Initialize',3],['FindDevice',4],['EnumDevicesBySemantics',6],['ConfigureDevices',5]];
const deviceABI=[['GetCapabilities',2],['EnumObjects',4],['GetProperty',3],['SetProperty',3],
  ['Acquire',1],['Unacquire',1],['GetDeviceState',3],['GetDeviceData',5],['SetDataFormat',2],
  ['SetEventNotification',2],['SetCooperativeLevel',3],['GetObjectInfo',4],['GetDeviceInfo',2],
  ['RunControlPanel',3],['Initialize',4],['CreateEffect',5],['EnumEffects',4],['GetEffectInfo',3],
  ['GetForceFeedbackState',2],['SendForceFeedbackCommand',2],['EnumCreatedEffectObjects',4],
  ['Escape',2],['Poll',1],['SendDeviceData',5],['EnumEffectsInFile',5],['WriteEffectToFile',5],
  ['BuildActionMap',4],['SetActionMap',4],['GetImageInfo',2]];

function instance(info,n=580) {
  const bytes=new Uint8Array(n), view=new DataView(bytes.buffer);
  view.setUint32(0,n,true);
  for (let i=0;i<16;i++) bytes[i+4]=bytes[i+20]=parseInt(info.id.slice(i*2,i*2+2),16);
  view.setUint32(36,info.type,true);
  const label=new TextEncoder().encode('System '+info.kind);
  bytes.set(label,40);
  bytes.set(label,300);
  return bytes;
}

function standardFormat(com,p,keyboard,frame) {
  const {get,guid,span}=com;
  if (!span(p,24,frame) || get(p)!==24 || get(p+4)!==16 || get(p+8)!==2) return 0;
  const bytes=get(p+12), count=get(p+16), start=get(p+20);
  if (!(keyboard?bytes===256 && count===256:[16,20].includes(bytes) && count===bytes-9) ||
      !span(start,count*16,frame)) return 0;
  for (let i=0;i<count;i++) {
    const q=start+16*i, id=get(q), offset=get(q+4), type=get(q+8);
    if (get(q+12)) return 0;
    if (keyboard) {
      if (offset!==i || type!==0x8000000c+i*256 || guid(id)!=='208272553cd3cf11bfc7444553540000') return 0;
    } else if (i<3) {
      if (offset!==4*i || type!==(i===2?0x80ffff03:0xffff03) ||
          guid(id)!=='e'+i+'026da3f3c9cf11bfc7444553540000') return 0;
    } else if (offset!==9+i || id || type!==(i<5?0xffff0c:0x80ffff0c)) return 0;
  }
  return bytes;
}

export function directInput(com,windows,events) {
  const {get,put,span,guid,guest}=com;
  com.define(root,inputIID,rootABI);
  com.define(device,deviceIID,deviceABI);
  const live=new Map();
  function create(info) {
    const kb=info.kind==='keyboard';
    const state={kind:info.kind,active:false,format:0,capacity:0,flags:0,hwnd:0};
    const data=deviceState(com,info,state,events.focused);
    let detach;
    const ptr=com.make(device,(name,args,thread,frame)=>{
      const [a,b]=args;
      switch(name) {
        case 'Acquire': case 'Unacquire': case 'Poll':
        case 'GetDeviceState': case 'GetDeviceData':
          return data.call(name,args,frame);
        case 'GetDeviceInfo': {
          if (!span(a,4,frame)) return invalid;
          const n=get(a);
          if (![580,560].includes(n) || !span(a,n,frame)) return invalid;
          guest.set(instance(info,n),a);
          return 0;
        }
        case 'GetCapabilities': {
          if (!span(a,4,frame)) return invalid;
          const n=get(a);
          if (![44,24].includes(n) || !span(a,n,frame)) return invalid;
          guest.fill(0,a+4,a+n);
          put(a+4,1);
          put(a+8,info.type);
          put(a+12,kb?0:3);
          put(a+16,kb?256:5);
          return 0;
        }
        case 'SetDataFormat': {
          if (state.active) return acquired;
          const bytes=standardFormat(com,a,kb,frame);
          if (!bytes) return invalid;
          state.format=bytes;
          return 0;
        }
        case 'SetCooperativeLevel':
          if (state.active) return acquired;
          if (!windows.has(a) || ![1,2].includes(b&3) || ![4,8].includes(b&12) ||
              b & ~(kb?31:15) || (b&9)===9) return invalid;
          state.flags=b;
          state.hwnd=a;
          return 0;
        case 'SetProperty': case 'GetProperty': {
          if (a!==1 && !(a===2 && !kb)) return {pending:'unsupported input property'};
          if (!span(b,20,frame) || get(b)!==20 || get(b+4)!==16 || get(b+8) || get(b+12))
            return invalid;
          if (name==='GetProperty') { put(b+16,a===1?state.capacity:1); return 0; }
          if (state.active) return acquired;
          const value=get(b+16);
          if (a===2) return value===1?0:invalid;
          if (value>65536) return invalid;
          state.capacity=value;
          return 0;
        }
      }
    },()=>{detach(); live.delete(ptr);});
    detach=events.subscribe(data.receive);
    live.set(ptr,data);
    return ptr;
  }
  function* enumerate(category,callback,context) {
    for (const info of system) {
      if (category && category!==info.category && category!==(info.type&255)) continue;
      const result=yield {target:callback,args:[null,context],data:instance(info)};
      if (!result.eax) break;
    }
    return 0;
  }
  function rootCall(name,[a,b,c,d],thread,frame) {
    if (name==='EnumDevices') {
      if (!b || (d&~1)) return invalid;
      return {sequence:enumerate(a,b,c)};
    }
    if (name==='CreateDevice' || name==='GetDeviceStatus') {
      const id=guid(a), info=system.find(row=>row.id===id);
      if (!id) return invalid;
      if (name==='GetDeviceStatus') return info?0:1;
      if (!span(b,4,frame)) return invalid;
      if (c || !info) { put(b,0); return c?0x80040110:0x80040154; }
      put(b,create(info));
      return 0;
    }
  }
  const provider={dll:'dinput8.dll',words:n=>n==='DirectInput8Create'?5:undefined,
    call(name,[instance,version,iid,out,outer],thread,frame) {
      if (!span(out,4,frame)) return invalid;
      const id=guid(iid);
      if (outer || instance!==0x400000 || version!==0x800 || id!==inputIID) {
        put(out,0);
        return outer?0x80040110:id!==inputIID?noInterface:invalid;
      }
      put(out,com.make(root,rootCall));
      return 0;
    }};
  return {provider,stats:()=>Array.from(live,([ptr,s])=>({ptr,...s.stats()}))};
}
