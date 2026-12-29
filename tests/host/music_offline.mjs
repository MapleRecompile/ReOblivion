import {musicFrames} from '../../web/host/media_graph.mjs';
import {musicOutput} from '../../web/music.mjs';

// Compare one continuous decode with the worker's 64 KiB page boundaries.
// Keep both renders private in memory. Only aggregate measurements leave it.
async function render(input,page,stall=false) {
  const samples=musicFrames(input,false).count*1152;
  const context=new OfflineAudioContext(2,samples+3528,44100);
  const mixer=musicOutput(context),send=(type,args)=>mixer.receive({id:1,type,...args});
  // In this disposable page only, hold native decoded frames until the
  // offline audio clock reaches two precise points around a batch boundary.
  const Native=globalThis.AudioDecoder,held=[];
  let decoder,output,delivered=0;
  if (stall) globalThis.AudioDecoder=class {
    constructor(options) {
      output=options.output;
      decoder=new Native({...options,output(frame) {
        if (delivered++<12) output(frame);
        else held.push(frame);
      }});
      return decoder;
    }
  };
  try {send('open',{volume:0});}
  finally {if (stall) globalThis.AudioDecoder=Native;}
  send('run');
  let pos=0,start=0,tail=new Uint8Array();
  while (pos<input.length) {
    const part=input.subarray(pos,pos+page);
    const all=new Uint8Array(tail.length+part.length);
    all.set(tail);all.set(part,tail.length);pos+=part.length;
    const {offset,count}=musicFrames(all,false);
    send('data',{start,last:!stall && pos===input.length,bytes:all.subarray(0,offset)});
    start+=count*1152;tail=all.slice(offset);
  }
  try {
    let rendering,release;
    if (stall) {
      await decoder.flush();
      if (held.length<2 || delivered*1152!==samples) throw Error('unexpected native frame queue');
      const end=3528+12*1152;
      const before=context.suspend((end-512)/44100);
      const after=context.suspend((end+512)/44100);
      rendering=context.startRendering();
      await before;
      const first=Math.round(context.currentTime*44100);
      output(held.shift());
      await context.resume();
      await after;
      const second=Math.round(context.currentTime*44100);
      if (!(first<end && first>end-1152 && second>end && second<end+1152))
        throw Error('missed offline release window');
      release=[first-end,second-end];
      for (const frame of held.splice(0)) output(frame);
    }
    const stats=await mixer.finish();
    if (stall) await context.resume();
    const audio=await (rendering??context.startRendering());
    if (stats.decoded!==samples || stats.underruns || !stats.nonzero)
      throw Error('decoder or scheduling gap, underruns='+stats.underruns);
    return {audio,stats,release};
  } finally {
    for (const frame of held) frame.close();
    mixer.close();
  }
}

async function check() {
  const input=new Uint8Array(await (await fetch('/input')).arrayBuffer());
  const one=await render(input,input.length),split=await render(input,65536);
  const delayed=await render(input,65536,true);
  const channels=[0,1].map(i=>{
    const a=one.audio.getChannelData(i),b=split.audio.getChannelData(i);
    const c=delayed.audio.getChannelData(i);
    let active=0,peak=0;
    for (let j=0;j<a.length;j++) {
      if (!Number.isFinite(a[j]) || a[j]!==b[j] || a[j]!==c[j]) throw Error('audio mismatch at '+j);
      if (a[j]!==0) active++;
      peak=Math.max(peak,Math.abs(a[j]));
    }
    if (!active) throw Error('silent channel');
    return {active,peak};
  });
  return {bytes:input.length,frames:split.stats.decoded,packets:split.stats.packets,channels,
    releaseOffsets:delayed.release,delayedUnderruns:delayed.stats.underruns};
}

let result;
try {result=await check();} catch (e) {result={error:String(e)};}
await fetch('/result',{method:'POST',body:JSON.stringify(result)});
