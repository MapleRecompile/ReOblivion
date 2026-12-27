import {audioOutput} from '../../web/audio.mjs';

// A synthetic constant signal makes even a single leaked sample observable.
// With no render quantum between Play and Stop there is nothing to fade.
async function probe(volume,end,delayed=false) {
  const context=new OfflineAudioContext(2,2048,44100);
  const sink=audioOutput(context);
  const event={type:'play',id:1,pcm:new Uint8Array(4096).fill(255),bits:8,channels:1,
    offset:0,volume,pan:0,frequency:44100,rate:44100,loop:false};
  sink.receive(event);
  let output;
  if (delayed) {
    const pause=context.suspend(512/44100);
    output=context.startRendering();
    await pause;
  }
  sink.receive({type:end,id:1});
  if (delayed) await context.resume();
  const samples=(await (output??context.startRendering())).getChannelData(0);
  const peak=part=>Math.max(...part.map(Math.abs));
  return {peak:peak(samples),fade:peak(samples.slice(640,768)),tail:peak(samples.slice(1152))};
}

let result;
try {
  result={muted:await probe(-10000,'stop'),quiet:await probe(-3318,'dispose'),
          playing:await probe(-3318,'stop',true)};
} catch (error) {result={error:String(error)};}
await fetch('/result',{method:'POST',body:JSON.stringify(result)});
