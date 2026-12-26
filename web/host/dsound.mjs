// DirectSound8 initialization and listener state. Mixing is separate from
// these COM contracts; the device makes no claim of hardware acceleration.
const invalid=0x80070057, noAggregation=0x80040110;
const sound='IDirectSound8', buffer='IDirectSoundBuffer', listener='IDirectSound3DListener';
const soundSlots=[['CreateSoundBuffer',4],['GetCaps',2],['DuplicateSoundBuffer',3],
  ['SetCooperativeLevel',3],['Compact',1],['GetSpeakerConfig',2],['SetSpeakerConfig',2],
  ['Initialize',2],['VerifyCertification',2]];
const bufferSlots=[['GetCaps',2],['GetCurrentPosition',3],['GetFormat',4],['GetVolume',2],
  ['GetPan',2],['GetFrequency',2],['GetStatus',2],['Initialize',3],['Lock',8],['Play',4],
  ['SetCurrentPosition',2],['SetFormat',2],['SetVolume',2],['SetPan',2],['SetFrequency',2],
  ['Stop',1],['Unlock',5],['Restore',1]];
const listenerSlots=[['GetAllParameters',2],['GetDistanceFactor',2],['GetDopplerFactor',2],
  ['GetOrientation',3],['GetPosition',2],['GetRolloffFactor',2],['GetVelocity',2],
  ['SetAllParameters',3],['SetDistanceFactor',3],['SetDopplerFactor',3],
  ['SetOrientation',8],['SetPosition',5],['SetRolloffFactor',3],['SetVelocity',5],
  ['CommitDeferredSettings',1]];
const converter=new DataView(new ArrayBuffer(4));
function float(word) {
  converter.setUint32(0,word,true);
  return converter.getFloat32(0,true);
}

function listenerState({span,view}) {
  const current={Position:[0,0,0],Velocity:[0,0,0],Orientation:[0,0,1,0,1,0],
    DistanceFactor:[1],RolloffFactor:[1],DopplerFactor:[1]};
  const pending=new Map();
  function call(name,args,thread,frame) {
    if (name==='CommitDeferredSettings') {
      for (const [key,data] of pending) current[key]=data;
      pending.clear();
      return 0;
    }
    const key=name.slice(3);
    if (!Object.hasOwn(current,key)) return;
    if (name.startsWith('Set')) {
      const mode=args.at(-1), data=args.slice(0,-1).map(float);
      if (mode>1 || !data.every(Number.isFinite) ||
          (key==='DistanceFactor' && data[0]<=0) ||
          (['DopplerFactor','RolloffFactor'].includes(key) && (data[0]<0 || data[0]>10)))
        return invalid;
      if (mode) pending.set(key,data);
      else { current[key]=data; pending.delete(key); }
      return 0;
    }
    const data=current[key], n=data.length/args.length;
    if (!args.every(p=>span(p,n*4,frame))) return invalid;
    data.forEach((x,i)=>view.setFloat32(args[Math.floor(i/n)]+4*(i%n),x,true));
    return 0;
  }
  return {call,stats:()=>structuredClone(current)};
}

export function directSound(com,windows) {
  com.define(sound,'937e0ac595f334489ef67fa99de50966',soundSlots);
  com.define(buffer,'85fa9a278149ce11a5210020af0be560',bufferSlots);
  com.define(listener,'84fa9a278149ce11a5210020af0be560',listenerSlots);
  const {guest,put,get,span}=com;
  const devices=new Map();
  function create() {
    const state={window:0,level:1,primary:0,flags:0,volume:0};
    const spatial=listenerState(com);
    function primary(name,[a],thread,frame) {
      if (name==='GetVolume' || name==='SetVolume') {
        if (!(state.flags&0x80)) return 0x8878001e;
        if (name==='SetVolume') {
          if ((a|0)<-10000 || (a|0)>0) return invalid;
          state.volume=a|0;
        } else {
          if (!span(a,4,frame)) return invalid;
          put(a,state.volume);
        }
        return 0;
      }
    }
    function run(name,[a,b,c],thread,frame) {
      if (name==='SetCooperativeLevel') {
        if (!windows.has(a) || ![1,2].includes(b)) return invalid;
        state.window=a;
        state.level=b;
        return 0;
      }
      if (name==='GetCaps') {
        if (!span(a,96,frame) || get(a)!==96) return invalid;
        guest.fill(0,a+4,a+96);
        put(a+4,0xf1f); // mono/stereo 8/16 bit PCM, continuous rates
        put(a+8,100);
        put(a+12,200000);
        put(a+16,1);
        return 0;
      }
      if (name==='CreateSoundBuffer') {
        if (!span(a,36,frame) || !span(b,4,frame) || get(a)!==36 || get(a+12)) return invalid;
        if (c) return noAggregation;
        const flags=get(a+4);
        if (!(flags&1)) return {pending:'secondary sound buffer'};
        if (get(a+8) || get(a+16) || (flags&~0xf1) || (flags&0x50)===0x50) return invalid;
        if (state.primary) return 0x8878000a;
        state.flags=flags;
        const ptr=com.make(buffer,primary,()=>{state.primary=0;});
        state.primary=ptr;
        if (flags&0x10) com.make(listener,spatial.call,undefined,ptr);
        put(b,ptr);
        return 0;
      }
    }
    const ptr=com.make(sound,run,()=>devices.delete(ptr));
    devices.set(ptr,()=>({...state,listener:spatial.stats()}));
    return ptr;
  }
  const provider={dll:'dsound.dll',words:n=>n==='#11'?3:undefined,
    call(name,[guid,out,outer],thread,frame) {
      if (!span(out,4,frame)) return invalid;
      if (outer) return noAggregation;
      if (guid) return {pending:'non-default sound device'};
      put(out,create());
      return 0;
    }};
  return {provider,stats:()=>[...devices.values()].map(snapshot=>snapshot())};
}
