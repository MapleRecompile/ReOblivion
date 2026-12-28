import {assets} from './play-assets.mjs';

// The engine owns cache hits and coalesces misses. Only a 64 KiB miss
// crosses the boundary, using a transferred buffer instead of a clone.
export function workerAssets(files,version,profile,capacity=2048,spawn=()=>
    new Worker(new URL('./page-worker.mjs',import.meta.url),{type:'module',name:'ReOblivion pages'}),windowPages=1) {
  const pending=new Map();
  let serial=0,peak=0,pace,failed,responses=0,transferred=0,errors=0,cancelled=0;
  const reader={
    windowPages,
    readPage(url,bytes,path) {
      if (failed) return Promise.reject(failed);
      const id=++serial;
      return new Promise((resolve,reject)=>{
        pending.set(id,{resolve,reject,bytes});
        peak=Math.max(peak,pending.size);
        try {worker.postMessage({id,url,bytes,path});}
        catch (e) {stop(e);}
      });
    },
    stats:()=>pace
  };
  const source=assets(files,fetch,capacity,version,reader);
  const worker=spawn();
  function stop(error,aborted=false) {
    if (failed) return;
    failed=error;
    if (aborted) cancelled+=pending.size;
    else errors+=pending.size;
    worker.terminate();
    for (const row of pending.values()) row.reject(error);
    pending.clear();
  }
  worker.onerror=event=>stop(Error(event.message||'page worker failed'));
  worker.onmessageerror=()=>stop(Error('invalid page worker message'));
  worker.onmessage=({data})=>{
    const job=pending.get(data?.id);
    if (!job) return stop(Error(data?.error||'unexpected page worker response'));
    pending.delete(data.id);
    if (data.pace) pace=data.pace;
    if (data.error || !(data.page instanceof Uint8Array) || data.page.byteLength!==job.bytes) {
      errors++;
      return job.reject(Error(data.error||'invalid transferred page'));
    }
    transferred+=job.bytes;
    responses++;
    job.resolve(data.page);
  };
  try {worker.postMessage({init:true,profile,version});}
  catch (e) {stop(e);throw e;}
  return {...source,close:()=>stop(Error('page worker closed'),true),stats:()=>({...source.stats(),
    ioWorker:{requests:serial,responses,transferred,errors,cancelled,pending:pending.size,peak}})};
}
