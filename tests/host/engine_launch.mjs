// Real player Worker and WebGPU. Report once the first Present succeeds.
const start=performance.now(),worker=new Worker('/web/play-worker.mjs',{type:'module'});
let sent=false;
async function finish(result) {
  if (sent) return;
  sent=true;
  worker.terminate();
  await fetch('/result',{method:'POST',body:JSON.stringify(result)});
}
worker.onerror=e=>finish({error:e.message});
worker.onmessage=({data})=>{
  if (data.error) return finish({error:data.error,stack:data.stack});
  if (data.frames>0) finish({ms:Math.round(performance.now()-start),frames:data.frames,
    received:data.received,pace:data.pace});
};
const canvas=document.querySelector('canvas').transferControlToOffscreen();
worker.postMessage({canvas,pace:location.hash.slice(1),engine:true},[canvas]);
