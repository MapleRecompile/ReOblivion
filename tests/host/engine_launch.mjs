// Real player Worker and WebGPU. Report once the first Present succeeds.
const start=performance.now(),worker=new Worker('/web/play-worker.mjs',{type:'module'});
let sent=false,first;
async function finish(result) {
  if (sent) return;
  sent=true;
  worker.terminate();
  await fetch('/result',{method:'POST',body:JSON.stringify(result)});
}
worker.onerror=e=>finish({error:e.message});
worker.onmessage=({data})=>{
  if (data.error) return finish({error:data.error,stack:data.stack});
  const ms=Math.round(performance.now()-start);
  if (data.pagesFlushed) {
    if (!first || !data.pace || first.pace.arrived!==data.pace.arrived)
      return finish({error:'invalid page-cache drain or network activity after Present'});
    return finish({...first,flushMs:ms-first.ms,pace:data.pace});
  }
  if (data.frames>0 && !first) {
    first={ms,frames:data.frames,received:data.received,pageNetworkBytes:data.pageNetworkBytes,
      hits:data.hits,resident:data.resident,pace:data.pace,ioWorker:data.ioWorker,readWindow:data.readWindow};
    if (mode!=='io3') finish(first);
  }
};
const canvas=document.querySelector('canvas').transferControlToOffscreen();
const [pace,mode,format]=location.hash.slice(1).split('-');
worker.postMessage({canvas,pace,engine:true,usePacks:format==='packed',ioWorker:mode==='io3',ioWindow:mode==='io3'?3:1},[canvas]);
