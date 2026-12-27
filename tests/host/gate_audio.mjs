import {audioOutput} from '../../web/audio.mjs';

import {musicOutput} from '../../web/music.mjs';

const button=document.querySelector('button');
let live,context;
if (button) {
  await new Promise(resolve=>button.addEventListener('click',async()=>{
    context=new AudioContext();
    await context.resume();
    live=audioOutput(context);
    button.disabled=true;
    button.textContent='Audio enabled. Loading the game in a worker…';
    resolve();
  },{once:true}));
}

// Exercise the same mixer without requiring autoplay in headless Chrome.
// Render the complete Play snapshot and retain only aggregate statistics.
async function render(event) {
  const frames=event.pcm.byteLength/(event.channels*event.bits/8);
  const context=new OfflineAudioContext(2,Math.ceil((frames-event.offset)*event.rate/event.frequency),event.rate);
  audioOutput(context).receive(event);
  const clip=await context.startRendering();
  const channels=[0,1].map(c=>{
    let peak=0,energy=0,active=0;
    for (const x of clip.getChannelData(c)) {
      if (!Number.isFinite(x)) throw Error('invalid Web Audio output');
      peak=Math.max(peak,Math.abs(x));
      energy+=x*x;
      if (x!==0) active++;
    }
    return {peak,rms:Math.sqrt(energy/clip.length),active};
  });
  return {id:event.id,frames:clip.length,rate:clip.sampleRate,channels};
}
const renders=[],music=musicOutput(context);
const report=data=>fetch('/result',{method:'POST',body:JSON.stringify(data)});
const worker=new Worker('/tests/host/packed-worker.mjs',{type:'module'});
worker.onerror=event=>report({error:event.message});
worker.onmessage=async({data})=>{
  try {
    if (data.music) {
      music.receive(data.music);
      return;
    }
    if (data.audio) {
      live?.receive(data.audio);
      if (button && data.audio.type==='play')
        button.textContent='Playing game audio at '+data.audio.rate+' Hz';
      if (data.audio.type==='play') renders.push(render(data.audio));
      return;
    }
    report({...data,webAudio:await Promise.all(renders),soundtrack:await music.finish()});
  } catch (e) {worker.terminate();report({error:String(e)});}
};
