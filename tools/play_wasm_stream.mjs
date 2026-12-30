import {once} from 'node:events';
import {createPacer} from '../web/r2/pacing.mjs';

const page=65536;

// Scope this to the HTTP server, not a request. The same queue can pace
// versioned /asset responses during a Wasm download or another tab's load.
export function createPlayStream({
  profile='balanced',maxRate,concurrency=4,clock=()=>performance.now(),onSend,onError
}={}) {
  const pacer=createPacer({profile,maxRate,concurrency,clock}),queued=new Map();
  let timer,serial=0,peakFlight=0;
  const totals={wasmBytes:0,assetBytes:0,chunks:0,completed:0,cancelled:0,errors:0};

  function notify(fn,event) {
    try {fn?.(event);} catch (error) {console.error('play stream observer failed',error);}
  }
  function pump() {
    clearTimeout(timer);
    let permit=pacer.poll();
    while (permit.id) {
      const dispatch=queued.get(permit.id);
      queued.delete(permit.id);
      peakFlight=Math.max(peakFlight,pacer.stats().flight);
      // Invoke write synchronously at grant time. Reading or waiting for a
      // drain after acquiring a permit but before write would allow catch-up.
      dispatch();
      permit=pacer.poll();
    }
    if (permit.wakeAt!==null) {
      timer=setTimeout(pump,Math.min(2147483647,Math.ceil(permit.wakeAt-clock())));
    }
  }
  function send(res,signal,kind,data,offset,priority) {
    signal.throwIfAborted();
    const id=String(++serial);
    pacer.enqueue(id,data.byteLength,{priority});
    return new Promise((resolve,reject)=>{
      function cancel() {
        if (!queued.delete(id)) return;
        pacer.cancel(id);
        reject(signal.reason);
        pump();
      }
      signal.addEventListener('abort',cancel,{once:true});
      queued.set(id,async()=>{
        signal.removeEventListener('abort',cancel);
        let draining=false;
        try {
          const at=pacer.dispatch(id)??clock();
          const ready=res.write(data);
          totals[kind+'Bytes']+=data.byteLength;
          totals.chunks++;
          notify(onSend,{kind,bytes:data.byteLength,at,offset});
          if (!ready) {
            draining=true;
            await once(res,'drain',{signal});
          }
          resolve();
        } catch(error) {reject(error);}
        finally {
          pacer.finish(id);
          // Synchronous writes are already inside the pump loop.
          if (draining) pump();
        }
      });
      pump();
    });
  }

  async function transfer(res,kind,produce,file) {
    const controller=new AbortController(),{signal}=controller;
    const stop=()=>controller.abort();
    let failure,completed=false;
    const fail=error=>{failure=error;stop();};
    res.once('close',stop);
    res.once('error',fail);
    try {
      if (res.destroyed || res.writableEnded) stop();
      signal.throwIfAborted();
      await produce(signal);
      signal.throwIfAborted();
      const finished=once(res,'finish',{signal});
      try {res.end();}
      catch (error) {fail(error);await finished.catch(()=>{});throw error;}
      await finished;
      completed=true;
    } catch(error) {
      if (!signal.aborted) failure=error;
      if (!res.destroyed) res.destroy();
    } finally {
      res.off('close',stop);
      res.off('error',fail);
      if (file) {
        try {await file.close();} catch(error) {failure??=error;}
      }
    }
    if (failure) {
      totals.errors++;
      notify(onError,{kind,error:failure});
      return false;
    }
    if (!completed) {totals.cancelled++;return false;}
    totals.completed++;
    return true;
  }

  function range(res,kind,data,priority) {
    return transfer(res,kind,async signal=>{
      if (!(data instanceof Uint8Array) || !data.length || data.length>2*page)
        throw RangeError(kind==='wasm'?'engine range':'pack range');
      if (priority!=='needed' && priority!=='blocking') throw RangeError('asset priority');
      for (let offset=0;offset<data.length;offset+=page)
        await send(res,signal,kind,data.subarray(offset,offset+page),offset,priority);
    });
  }

  return {
    // The caller has already acquired the verified handle, handled any 304
    // and written the 200 headers. This function owns and closes that handle.
    wasm(res,{file,size}) {
      return transfer(res,'wasm',async signal=>{
        if (!Number.isSafeInteger(size) || size<=0) throw RangeError('Wasm size');
        for (let offset=0;offset<size;offset+=page) {
          signal.throwIfAborted();
          const data=Buffer.allocUnsafe(Math.min(page,size-offset));
          for (let used=0;used<data.length;) {
            const {bytesRead}=await file.read(data,used,data.length-used,offset+used);
            signal.throwIfAborted();
            if (!Number.isSafeInteger(bytesRead) || bytesRead<1 || bytesRead>data.length-used)
              throw Error('short Wasm file');
            used+=bytesRead;
          }
          await send(res,signal,'wasm',data,offset,'needed');
        }
      },file);
    },
    engine(res,data) {
      return range(res,'wasm',data,'needed');
    },
    pack(res,data,{priority='needed'}={}) {
      return range(res,'asset',data,priority);
    },
    asset(res,data,{priority='needed'}={}) {
      return transfer(res,'asset',async signal=>{
        if (!(data instanceof Uint8Array) || !data.length || data.length>page) throw RangeError('asset page');
        if (priority!=='needed' && priority!=='blocking') throw RangeError('asset priority');
        await send(res,signal,'asset',data,0,priority);
      });
    },
    stats() {
      const {rate,flight}=pacer.stats();
      return {profile,rate,flight,peakFlight,queued:queued.size,...totals};
    }
  };
}
