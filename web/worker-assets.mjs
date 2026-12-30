import {assets} from './play-assets.mjs';

// The game owns cache hits and coalesces misses. Keep the one-time engine
// handoff independent of the 64 KiB page IDs, buffers and counters.
export function workerAssets(files,version,profile,capacity=2048,spawn=()=>
    new Worker(new URL('./page-worker.mjs',import.meta.url),{type:'module',name:'ReOblivion pages'}),
    windowPages=1,engine=false,release,sharedMusic=false) {
  if (release && (!engine || !profile || windowPages!==3)) throw Error('packs require a paced engine and three-page I/O');
  const pending=new Map();
  const mailboxes=sharedMusic && globalThis.crossOriginIsolated===true &&
    typeof SharedArrayBuffer==='function' && typeof globalThis.Atomics?.load==='function' &&
    typeof Atomics.store==='function'?new Map():null;
  let issued=0,early=0;
  let loading,summary,flushing,started=false;
  let serial=0,peak=0,pace,failed,responses=0,transferred=0,errors=0,cancelled=0;
  const reader={
    windowPages,
    readPage(url,bytes,path) {
      if (failed) return Promise.reject(failed);
      const id=++serial;
      return new Promise((resolve,reject)=>{
        const job={resolve,reject,bytes};
        pending.set(id,job);
        peak=Math.max(peak,pending.size);
        if (mailboxes && mailboxes.size<2 && /^data[\\/]music[\\/].+\.mp3$/i.test(path)) {
          try {
            const music=new SharedArrayBuffer(4+bytes);
            job.state=new Int32Array(music,0,1);
            mailboxes.set(id,job);
            worker.postMessage({id,url,bytes,path,music});
            issued++;
            return;
          } catch {
            // Some worker boundaries cannot clone shared memory.
            mailboxes.delete(id);
          }
        }
        try {worker.postMessage({id,url,bytes,path});}
        catch (e) {stop(e);}
      });
    },
    // The engine summary never changes. Send it once with the module.
    stats:()=>summary?{...pace,engine:summary}:pace
  };
  const source=assets(files,fetch,capacity,version,reader);
  const worker=spawn();
  if (mailboxes) {
    source.sharedMusicStats=()=>({issued,early,pending:mailboxes.size});
    source.pollMusicPage=()=>{
      // Only the transfer reply retires the request and advances the drain.
      let reading=false;
      for (const job of mailboxes.values()) {
        if (job.delivered) continue;
        reading=true;
        if (Atomics.load(job.state,0)!==job.bytes) continue;
        const page=new Uint8Array(job.state.buffer,4).slice();
        job.delivered=true;
        early++;
        transferred+=job.bytes;
        job.resolve(page);
      }
      // A late acknowledgement for a previous read must not suppress
      // ordinary tasks for an unrelated request with no shared page.
      return reading;
    };
  }
  function stop(error,aborted=false) {
    if (failed) return;
    failed=error;
    if (aborted) cancelled+=pending.size;
    else errors+=pending.size;
    worker.terminate();
    loading?.reject(error);
    loading=undefined;
    flushing?.reject(error);
    flushing=undefined;
    for (const row of pending.values()) row.reject(error);
    pending.clear();
    mailboxes?.clear();
  }
  function requestDrain() {
    try {worker.postMessage({id:-1});}
    catch (error) {stop(error);}
  }
  worker.onerror=event=>stop(Error(event.message||'page worker failed'));
  worker.onmessageerror=()=>stop(Error('invalid page worker message'));
  worker.onmessage=({data})=>{
    if (data?.id===-1 && flushing && !flushing.remaining) {
      if (data.error || !data.pace) flushing.reject(Error(data.error||'missing page cache statistics'));
      else {
        pace=data.pace;
        flushing.resolve(pace.disk);
      }
      flushing=undefined;
      return;
    }
    if (data?.id===0 && loading) {
      if (data.error) return stop(Error(data.error));
      if (data.received!==undefined) {
        try {loading.progress?.(data.received,data.total);}
        catch (error) {stop(error);}
        return;
      }
      if (!(data.module instanceof WebAssembly.Module) || !/^[a-f0-9]{64}$/.test(data.wasmSha256))
        return stop(Error('invalid compiled engine'));
      pace=data.pace;
      summary=data.engine;
      loading.resolve(data);
      loading=undefined;
      return;
    }
    const job=pending.get(data?.id);
    if (!job) return stop(Error(data?.error||'unexpected page worker response'));
    pending.delete(data.id);
    mailboxes?.delete(data.id);
    if (data.pace) pace=data.pace;
    if (data.error || !(data.page instanceof Uint8Array) || data.page.byteLength!==job.bytes) {
      errors++;
      job.reject(Error(data.error||'invalid transferred page'));
    } else {
      responses++;
      if (!job.delivered) {
        transferred+=job.bytes;
        job.resolve(data.page);
      }
    }
    if (flushing && data.id<=flushing.through && --flushing.remaining===0) requestDrain();
  };
  async function loadEngine(progress) {
    if (failed) throw failed;
    if (started) throw Error('engine already requested');
    started=true;
    const {module,wasmSha256}=await new Promise((resolve,reject)=>{
      loading={resolve,reject,progress};
      try {worker.postMessage({id:0});}
      catch (error) {stop(error);}
    });
    if (failed) throw failed;
    return {instance:await WebAssembly.instantiate(module,{}),wasmSha256};
  }
  if (engine) {
    source.loadEngine=loadEngine;
    source.flushPages=()=>{
      if (failed) return Promise.reject(failed);
      if (flushing) return flushing.promise;
      const job=flushing=Promise.withResolvers();
      // The page worker starts the write before posting each reply. A drain
      // sent earlier could overtake an in-flight download and report a stale
      // queue. Wait only for the requests issued at this call, in any order.
      job.through=serial;
      job.remaining=pending.size;
      if (!job.remaining) requestDrain();
      return job.promise;
    };
  }
  try {worker.postMessage({init:true,profile,version,engine,...(release?{packed:{release,files}}:{})});}
  catch (e) {stop(e);throw e;}
  return {...source,close:()=>stop(Error('page worker closed'),true),stats:()=>({...source.stats(),
    ioWorker:{requests:serial,responses,transferred,errors,cancelled,pending:pending.size,peak}})};
}
