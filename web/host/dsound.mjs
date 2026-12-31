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
// The final DWORD selects immediate or deferred application. Decode
// directly into the owned vector so a rejected setter cannot partially
// overwrite a pending change. SetMode is the only integer property.
function spatialValues(args,integer=false) {
  const data=new Array(args.length-1);
  for (let i=0;i<data.length;i++) {
    let value=args[i];
    if (!integer) {
      converter.setUint32(0,value,true);
      value=converter.getFloat32(0,true);
    }
    if (!Number.isFinite(value)) return null;
    data[i]=value;
  }
  return data;
}

function replaceVector(state,key,data) {
  if (data.every((v,i)=>v===state[key][i])) return false;
  state[key]=data;
  return true;
}

function applyDeferred(state,pending) {
  let changed=false;
  for (const [key,data] of pending) if (replaceVector(state,key,data)) changed=true;
  pending.clear();
  return changed;
}

function listenerState({span,view},notify) {
  const current={Position:[0,0,0],Velocity:[0,0,0],Orientation:[0,0,1,0,1,0],
    DistanceFactor:[1],RolloffFactor:[1],DopplerFactor:[1]};
  const pending=new Map();
  function call(name,args,thread,frame) {
    if (name==='CommitDeferredSettings') {
      // Flush pending sources even if the listener itself did not move.
      notify(true,applyDeferred(current,pending));
      return 0;
    }
    const key=name.slice(3);
    if (!Object.hasOwn(current,key)) return;
    if (name.startsWith('Set')) {
      const mode=args[args.length-1],data=spatialValues(args);
      if (mode>1 || !data ||
          (key==='DistanceFactor' && data[0]<=0) ||
          (['DopplerFactor','RolloffFactor'].includes(key) && (data[0]<0 || data[0]>10)))
        return invalid;
      if (mode) pending.set(key,data);
      else {
        pending.delete(key);
        if (replaceVector(current,key,data)) notify(false,true);
      }
      return 0;
    }
    const data=current[key], n=data.length/args.length;
    if (!args.every(p=>span(p,n*4,frame))) return invalid;
    data.forEach((x,i)=>view.setFloat32(args[Math.floor(i/n)]+4*(i%n),x,true));
    return 0;
  }
  return {call,current,stats:()=>structuredClone(current)};
}

export function directSound(com,windows,options={}) {
  com.define(sound,'937e0ac595f334489ef67fa99de50966',soundSlots);
  com.define(buffer,'85fa9a278149ce11a5210020af0be560',bufferSlots);
  com.define(listener,'84fa9a278149ce11a5210020af0be560',listenerSlots);
  com.define('IDirectSoundBuffer8','49a425682475824d920f50e36ab3ab1e',
    [...bufferSlots,['SetFX',4],['AcquireResources',4],['GetObjectInPath',5]],buffer);
  com.define(source,'86fa9a278149ce11a5210020af0be560',sourceSlots);
  const {guest,put,get,span}=com;
  const devices=new Map();
  function create() {
    const state={window:0,level:1,primary:0,flags:0,volume:0};
    const voices=new Set();
    const notify=(commit,moved)=>{for (const update of voices) update(commit,moved);};
    const spatial=listenerState(com,notify);
    function primary(name,[a],thread,frame) {
      if (name==='GetVolume' || name==='SetVolume') {
        if (!(state.flags&0x80)) return 0x8878001e;
        if (name==='SetVolume') {
          if ((a|0)<-10000 || (a|0)>0) return invalid;
          if (state.volume===(a|0)) return 0;
          state.volume=a|0;
          notify(false);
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
        if (!(flags&1)) return secondary(com,options,state,spatial.current,voices,a,b,flags,frame);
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

const source='IDirectSound3DBuffer';
const sourceSlots=[['GetAllParameters',2],['GetConeAngles',3],['GetConeOrientation',2],
  ['GetConeOutsideVolume',2],['GetMaxDistance',2],['GetMinDistance',2],['GetMode',2],
  ['GetPosition',2],['GetVelocity',2],['SetAllParameters',3],['SetConeAngles',4],
  ['SetConeOrientation',5],['SetConeOutsideVolume',3],['SetMaxDistance',3],
  ['SetMinDistance',3],['SetMode',3],['SetPosition',5],['SetVelocity',5]];

function secondary(com,{reserve,now=()=>performance.now(),emit,lateVoiceReturnVA,traceEnds,onNaturalEnd,onVoiceLock},device,ear,voices,desc,out,flags,frame) {
  const {get,put,span,view,guest}=com;
  const bytes=get(desc+8),fmt=get(desc+16);
  if (!span(fmt,16,frame) || bytes<4 || bytes>0xfffffff || (flags&0x50)===0x50) return invalid;
  const u16=i=>view.getUint16(fmt+i,true);
  const channels=u16(2),rate=get(fmt+4),align=u16(12),bits=u16(14);
  if (u16(0)!==1 || ![1,2].includes(channels) || ![8,16].includes(bits) ||
      rate<100 || rate>200000 || align!==channels*bits/8 || get(fmt+8)!==rate*align ||
      bytes%align || ((flags&16) && channels!==1)) return 0x88780064;
  const backing=reserve?.(bytes);
  if (!backing) return 0x8007000e;
  const base=backing.ptr,frames=bytes/align;
  guest.fill(bits===8?128:0,base,base+bytes);
  const format=guest.slice(fmt,fmt+16);
  const params={Position:[0,0,0],Velocity:[0,0,0],MinDistance:[1],MaxDistance:[1e9],Mode:[0]};
  const deferred=new Map();
  const controls={Volume:0,Pan:0,Frequency:rate};
  let locked,playing=false,loop=false,stamp=0,index=0,positionOrigin,started=false;
  function rememberPosition(method,frame) {
    if (emit || lateVoiceReturnVA) positionOrigin={method,returnVA:frame?.start?get(frame.start):undefined};
  }
  function advance() {
    if (!playing) return;
    const t=now();
    index+=(t-stamp)*controls.Frequency/1000;
    stamp=t;
    if (index>=frames) {
      if (loop) index%=frames;
      else {
        playing=false;
        index=0;
        // The game may retain the buffer indefinitely after GetStatus
        // observes completion. This optional observer sends no mixer command.
        onNaturalEnd?.(id);
      }
    }
  }
  // Measure outstanding source frames at a guest Stop or final Release.
  // Never send additional playback commands when collecting diagnostics.
  function endEvent(type) {
    const event={type,id};
    if (traceEnds && started && !loop) {
      if (type==='dispose') advance();
      event.remainingFrames=playing?frames-Math.floor(index):0;
    }
    return event;
  }
  // The mixer owns each event. Copy the small, fixed set of vectors
  // directly instead of serializing them before the worker posts them.
  function spatialSnapshot() {
    return {
      ear:{Position:ear.Position.slice(),Velocity:ear.Velocity.slice(),Orientation:ear.Orientation.slice(),
        DistanceFactor:ear.DistanceFactor.slice(),RolloffFactor:ear.RolloffFactor.slice(),
        DopplerFactor:ear.DopplerFactor.slice()},
      Position:params.Position.slice(),Velocity:params.Velocity.slice(),
      MinDistance:params.MinDistance.slice(),MaxDistance:params.MaxDistance.slice(),Mode:params.Mode.slice()
    };
  }
  function settings() {
    return {id,volume:controls.Volume+device.volume,pan:controls.Pan,frequency:controls.Frequency,
      loop,spatial:flags&16?spatialSnapshot():undefined};
  }
  function update(commit=false,listenerMoved) {
    const changed=commit && deferred.size && applyDeferred(params,deferred);
    if (!playing || !emit) return;
    if (listenerMoved!==undefined && !changed && (!listenerMoved || !(flags&16))) return;
    advance();
    if (playing) emit?.({type:'update',...settings()});
  }
  function spatial(name,args,thread,frame) {
    const key=name.slice(3);
    if (!Object.hasOwn(params,key)) return;
    if (name.startsWith('Set')) {
      const mode=args[args.length-1],data=spatialValues(args,key==='Mode');
      if (mode>1 || !data || (key==='Mode' && data[0]>2) ||
          (key.endsWith('Distance') && data[0]<=0)) return invalid;
      if (mode) deferred.set(key,data);
      else {
        deferred.delete(key);
        if (replaceVector(params,key,data)) update();
      }
    } else {
      if (!span(args[0],params[key].length*4,frame)) return invalid;
      if (key==='Mode') put(args[0],params[key][0]);
      else params[key].forEach((x,i)=>view.setFloat32(args[0]+4*i,x,true));
    }
    return 0;
  }
  function run(name,args,thread,frame) {
    advance();
    // Status polls take one output pointer. Advance even on an invalid
    // pointer so natural completion is observed at the same instant.
    if (name==='GetStatus') {
      if (!span(args[0],4,frame)) return invalid;
      put(args[0],playing?(loop?5:1):0);
      return 0;
    }
    const [a,b,c,d,e,f,g]=args;
    const valid=p=>span(p,4,frame);
    if (name==='Lock') {
      if (locked || (g&~3) || !valid(c) || !valid(d) || ((e||f) && !(valid(e)&&valid(f)))) return invalid;
      const start=g&1?cursor():a,length=g&2?bytes:b;
      if (start>=bytes || !length || length>bytes) return invalid;
      const n=Math.min(bytes-start,length);
      if (length>n && !e) return invalid;
      locked=[base+start,n,length>n?base:0,length-n];
      put(c,locked[0]);put(d,n);
      if (e) {put(e,locked[2]);put(f,length-n);}
      if (onVoiceLock && frame && get(frame.start)===0x692255 && g===2 &&
          !a && !b && !e && !f && c===frame.end+20 && d===frame.end+32 &&
          channels===1 && bits===16 && rate===44100 && !started)
        onVoiceLock({sp:frame.end,id,base,bytes});
      return 0;
    }
    if (name==='Unlock') {
      if (!locked || locked.some((x,i)=>x!==args[i])) return invalid;
      locked=null;
      return 0;
    }
    if (name==='Play') {
      if (a || b || c>1 || locked) return invalid;
      if (playing && loop===!!c) return 0;
      loop=!!c;
      if (playing) update();
      else {
        // Opt-in for the game's late-start compensation only. Keep the
        // DirectSound cursor and Web Audio on the same timeline.
        const restore=!started && !loop && lateVoiceReturnVA && channels===1 &&
          bits===16 && rate===44100 && frames%1152===0 && index>=126*44 && index%44===0 &&
          positionOrigin?.method==='SetCurrentPosition' && positionOrigin.returnVA===lateVoiceReturnVA;
        const restoredFrames=restore?index:0;
        if (restore) index=0;
        started=playing=true;
        stamp=now();
        emit?.({type:'play',...settings(),channels,rate,bits,offset:Math.floor(index),
          ...(restoredFrames?{positionOrigin,restoredFrames}:index>=1?{positionOrigin}:{}),pcm:guest.slice(base,base+bytes)});
      }
      return 0;
    }
    if (name==='Stop') {
      if (playing) rememberPosition(name,frame);
      const event=emit && endEvent('stop');
      playing=false;
      emit?.(event);
      return 0;
    }
    if (name==='SetCurrentPosition') {
      if (a>=bytes) return invalid;
      index=Math.floor(a/align);
      rememberPosition(name,frame);
      if (playing) emit?.({type:'seek',id,offset:index});
      return 0;
    }
    function cursor() {return Math.floor(index)*align;}
    if (name==='GetCurrentPosition') {
      if (!(a||b) || (a && !valid(a)) || (b && !valid(b))) return invalid;
      if (a) put(a,cursor());
      if (b) put(b,cursor());
      return 0;
    }
    if (name==='GetFormat') {
      if ((c && !valid(c)) || (!a && !c) || (a && (b<18 || !span(a,18,frame)))) return invalid;
      if (a) {guest.set(format,a);view.setUint16(a+16,0,true);}
      if (c) put(c,18);
      return 0;
    }
    if (name==='GetCaps') {
      if (!span(a,20,frame) || get(a)!==20) return invalid;
      put(a+4,flags);put(a+8,bytes);put(a+12,0);put(a+16,0);
      return 0;
    }
    const key=name.slice(3);
    if (!Object.hasOwn(controls,key)) return;
    if (!(flags&({Volume:128,Pan:64,Frequency:32})[key])) return 0x8878001e;
    if (name.startsWith('Set')) {
      const value=key==='Frequency'?(a||rate):a|0;
      if (key==='Frequency'?(value<100 || value>200000):
          (value< -10000 || value>(key==='Pan'?10000:0))) return invalid;
      if (controls[key]===value) return 0;
      controls[key]=value;
      update();
    } else {
      if (!valid(a)) return invalid;
      put(a,controls[key]);
    }
    return 0;
  }
  const id=com.make(buffer,run,()=>{
    voices.delete(update);
    emit?.(endEvent('dispose'));
    backing.dispose();
  });
  com.make('IDirectSoundBuffer8',run,undefined,id);
  if (flags&16) com.make(source,spatial,undefined,id,{separateCount:true});
  voices.add(update);
  put(out,id);
  return 0;
}
