import {audioOutput} from '../../web/audio.mjs';

// Compare the worker mixer with the browser's native resampling of a
// single mono reference. Only aggregate errors leave this page.
async function render(pcm,rate) {
  const samples=new Int16Array(pcm.buffer,pcm.byteOffset,pcm.byteLength/2);
  const frames=Math.ceil(samples.length*rate/44100);
  const context=new OfflineAudioContext(3,frames+512,rate);
  const out=context.createChannelMerger(3),split=context.createChannelSplitter(2);
  out.connect(context.destination);
  for (let c=0;c<2;c++) split.connect(out,c,c);
  const source=context.createBufferSource();
  source.buffer=context.createBuffer(1,samples.length,44100);
  const raw=source.buffer.getChannelData(0);
  for (let i=0;i<samples.length;i++) raw[i]=samples[i]/32768;
  source.connect(out,0,2);
  source.start();
  const sink=audioOutput(context,split);
  sink.receive({type:'play',id:1,pcm,bits:16,channels:1,rate:44100,frequency:44100,
    offset:0,loop:false,pan:0,volume:0});
  const rendered=await context.startRendering();
  const ref=rendered.getChannelData(2);
  const channels=[0,1].map(c=>{
    const data=rendered.getChannelData(c);
    let maxError=0,tailPeak=0,active=0,missing=0;
    for (let i=0;i<data.length;i++) {
      if (!Number.isFinite(data[i]) || !Number.isFinite(ref[i])) throw Error('non-finite sample');
      maxError=Math.max(maxError,Math.abs(data[i]-ref[i]*Math.SQRT1_2));
      if (i>=frames+128) tailPeak=Math.max(tailPeak,Math.abs(data[i]));
      if (data[i]!==0) active++;
      if (ref[i]!==0 && data[i]===0) missing++;
    }
    return {active,missing,maxError,tailPeak};
  });
  return {rate,frames,channels};
}

let result;
try {
  const pcm=new Uint8Array(await (await fetch('/gate.pcm')).arrayBuffer());
  result={renders:[]};
  for (const rate of [44100,48000]) result.renders.push(await render(pcm,rate));
} catch (error) {result={error:String(error)};}
await fetch('/result',{method:'POST',body:JSON.stringify(result)});
