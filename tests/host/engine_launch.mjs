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
    received:data.received,pageNetworkBytes:data.pageNetworkBytes,hits:data.hits,resident:data.resident,pace:data.pace,ioWorker:data.ioWorker,readWindow:data.readWindow});
};
const canvas=document.querySelector('canvas').transferControlToOffscreen();
const [pace,mode,format]=location.hash.slice(1).split('-');
worker.postMessage({canvas,pace,engine:true,usePacks:format==='packed',ioWorker:mode==='io3',ioWindow:mode==='io3'?3:1},[canvas]);
