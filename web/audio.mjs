// A whole decoded clip crosses the worker boundary once per Play.
// AudioContext owns the sample clock even when guest frames are expensive.
export function voiceMix({volume,pan,spatial:s}) {
  let gain=volume<=-10000?0:10**(volume/2000);
  let balance=Math.sign(pan)*(1-10**(-Math.abs(pan)/2000));
  if (s && s.Mode[0]!==2) {
    const relative=s.Mode[0]===1;
    const [x,y,z]=s.Position.map((v,i)=>relative?v:v-s.ear.Position[i]);
    const [a,b,c,u,v,w]=relative?[0,0,1,0,1,0]:s.ear.Orientation;
    const right=[v*c-w*b,w*a-u*c,u*b-v*a];
    const distance=Math.hypot(x,y,z),scale=distance*Math.hypot(...right);
    const near=s.MinDistance[0],far=s.MaxDistance[0];
    const excess=Math.max(0,Math.min(distance,far)-near);
    gain*=near/(near+s.ear.RolloffFactor[0]*excess);
    balance=scale?(x*right[0]+y*right[1]+z*right[2])/scale:0;
  }
  return {gain,pan:Math.min(1,Math.max(-1,balance))};
}

function decode(context,{bits,channels,rate,pcm}) {
  const samples=bits===16?new Int16Array(pcm.buffer,pcm.byteOffset,pcm.byteLength/2):pcm;
  const clip=context.createBuffer(channels,samples.length/channels,rate);
  // Keep signed and unsigned PCM reads in separate loops. A single
  // play can convert several hundred thousand samples on the UI thread.
  for (let c=0;c<channels;c++) {
    const data=clip.getChannelData(c);
    if (bits===16) {
      for (let i=0,k=c;i<data.length;i++,k+=channels) data[i]=samples[k]/32768;
    } else {
      for (let i=0,k=c;i<data.length;i++,k+=channels) data[i]=(samples[k]-128)/128;
    }
  }
  return clip;
}

export function audioOutput(context,destination=context.destination) {
  const voices=new Map();
  function stop(id) {
    const voice=voices.get(id);
    if (!voice) return;
    voices.delete(id);
    const t=context.currentTime;
    // A worker may deliver Play and Stop before the first audio quantum.
    // Cancelling gain automation at that instant erases the initial volume
    // and starts the fade at unity, even for a muted voice.
    if (t===voice.start) {
      voice.node.stop(t);
      return;
    }
    voice.level.gain.setTargetAtTime(0,t,0.002);
    voice.node.stop(t+0.012);
  }
  function receive(event) {
    const {id,type}=event;
    const old=voices.get(id);
    if (type==='stop' || type==='dispose') return stop(id);
    if (type==='play' || (type==='seek' && old)) {
      const clip=type==='play'?decode(context,event):old.node.buffer;
      const settings=type==='play'?event:old.settings;
      stop(id);
      const node=context.createBufferSource(),level=context.createGain(),stereo=context.createStereoPanner();
      node.buffer=clip;
      node.connect(level).connect(stereo).connect(destination);
      node.onended=()=>{
        if (voices.get(id)?.node===node) voices.delete(id);
        node.disconnect();level.disconnect();stereo.disconnect();
      };
      const voice={node,level,stereo,start:context.currentTime};
      voices.set(id,voice);
      apply(voice,settings,true);
      node.start(voice.start,event.offset/clip.sampleRate);
    } else if (type==='update' && old) apply(old,event,false);
  }
  function apply(voice,event,fresh) {
    const {node,level,stereo}=voice;
    const {gain,pan}=voiceMix(event);
    const t=fresh?voice.start:context.currentTime;
    function adjust(param,value) {
      if (fresh) param.setValueAtTime(value,t);
      else param.setTargetAtTime(value,t,0.004);
    }
    adjust(level.gain,gain);
    adjust(stereo.pan,pan);
    node.loop=event.loop;
    if (fresh || event.frequency!==voice.settings.frequency)
      node.playbackRate.setValueAtTime(event.frequency/node.buffer.sampleRate,t);
    const {pcm,...settings}=event;
    voice.settings=settings;
  }
  return {receive,close(){for (const id of voices.keys()) stop(id);}};
}
