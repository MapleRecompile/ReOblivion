import {audioOutput} from '../../web/audio.mjs';
import {musicOutput} from '../../web/music.mjs';

let done=false;
async function finish(result) {
  if (done) return;
  done=true;
  await fetch('/result',{method:'POST',body:JSON.stringify(result)});
}
try {
  // Run the production graph in real time behind a silent master.
  const context=new AudioContext(),master=context.createGain();
  master.gain.value=0;
  master.connect(context.destination);
  const audio=audioOutput(context,master),music=musicOutput(context,master);
  await context.resume();
  const start=context.currentTime;
  const worker=new Worker('/tests/host/exterior_worker.mjs',{type:'module'});
  worker.onerror=e=>finish({error:e.message||'exterior worker module import failed'});
  worker.onmessage=async({data})=>{
    try {
      if (data.soakCheckpoint!==undefined) {
        const stats=music.stats();
        if (stats.underruns) return finish({error:'music starved during soak',checkpoint:data.soakCheckpoint,music:stats});
        return;
      }
      if (data.audio) return audio.receive(data.audio);
      if (data.music) return music.receive(data.music);
      if (data.error) return finish({...data,music:music.stats()});
      const stats=await music.finish();
      const clock={state:context.state,rate:context.sampleRate,seconds:context.currentTime-start};
      audio.close();music.close();
      await context.close();
      await finish({...data.result,music:stats,clock,browser:navigator.userAgent.match(/(?:Headless)?Chrome\/[\d.]+/)?.[0]});
    } catch (error) {finish({error:String(error),stack:error.stack});}
  };
} catch (error) {finish({error:String(error)});}
