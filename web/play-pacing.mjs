import {assets} from './play-assets.mjs';
import {createSession} from './r2/transport.mjs';

// Local pages are whole, identity-encoded objects of at most 64 KiB. Give
// queued audio (including the original sound/voice BSAs) the next permit.
export const audio=/\.(?:wav|mp3|lip)$|[\\/]oblivion - (?:sounds|voices[12])\.bsa$/i;

// Exact event windows (now - width, now], matching tools/perf/metrics.mjs.
// Keep recent events only, even during long play sessions.
function peaks() {
  const rows=[];
  const windows=[100,1000,5000,30000].map(width=>({width,head:0,sum:0,peak:0}));
  return {
    push(at,bytes) {
      if (rows.at(-1)?.at===at) rows.at(-1).bytes+=bytes;
      else rows.push({at,bytes});
      for (const w of windows) {
        w.sum+=bytes;
        while (rows[w.head].at<=at-w.width) w.sum-=rows[w.head++].bytes;
        w.peak=Math.max(w.peak,w.sum);
      }
      const expired=windows.at(-1).head;
      if (expired>=512 && expired>=rows.length/2) {
        rows.splice(0,expired);
        for (const w of windows) w.head-=expired;
      }
    },
    stats(prefix) {
      return {[prefix+'Peak100ms']:windows[0].peak,[prefix+'Peak1s']:windows[1].peak,
        [prefix+'Peak5s']:windows[2].peak,[prefix+'Peak30s']:windows[3].peak};
    }
  };
}

function canProbe() {
  try {
    return new Request(location.href,{cache:'only-if-cached',mode:'same-origin'}).cache==='only-if-cached';
  } catch {return false;}
}

async function cachedPage(requestPage,url,bytes,timeoutMs) {
  // Never probe with force-cache, which may start a real unpaced download.
  try {
    const response=await requestPage(url,{cache:'only-if-cached',mode:'same-origin',redirect:'error',
      signal:AbortSignal.timeout(timeoutMs)});
    if (response.status!==200 || response.headers.get('content-length')!==String(bytes) ||
        response.headers.has('content-range') || !/^(identity)?$/i.test(response.headers.get('content-encoding')??'')) {
      await response.body?.cancel();
      return;
    }
    const data=new Uint8Array(await response.arrayBuffer());
    if (data.length===bytes) return data;
  } catch {
    // Cache misses may reject instead of returning HTTP 504.
  }
}

// Opt in by importing this module instead of loading the R2 dependencies
// into unpaced sessions. Share one scheduler across all files of the mount.
export function pacedAssets(files,requestPage=fetch,capacity=2048,version,options) {
  return assets(files,requestPage,capacity,version,pacedReader(requestPage,version,options));
}

export function pacedReader(requestPage,version,{
  profile='balanced',maxRate,concurrency=4,retries=0,timeoutMs=15000,
  clock=()=>performance.now(),probeCache=requestPage===globalThis.fetch && canProbe(),
  onTransfer,pageCache,audioQuantum
}={}) {
  const issued=peaks(),delivered=peaks();
  let requests=0,requested=0,arrived=0,cancelled=0,peakFlight=0,cacheHits=0,cachedBytes=0;
  const {manifests,transport}=createSession({
    pacing:{profile,maxRate,concurrency,clock,audioQuantum},retries,timeoutMs,
    // Local versioned URLs support browser-private caching. Keep the
    // transport's redirect, timeout, cancellation and response checks.
    fetchImpl:(url,init)=>requestPage(url,url.startsWith('/stream/') || url.startsWith('/packs/')?init:{...init,cache:'default'}),
    onTransfer(kind,bytes,id,dispatchTime) {
      const at=dispatchTime??clock();
      if (kind==='request') {
        requests++;
        requested+=bytes;
        peakFlight=Math.max(peakFlight,transport.stats().flight);
        issued.push(at,bytes);
      } else if (kind==='arrival') {
        arrived+=bytes;
        delivered.push(at,bytes);
      } else if (kind==='cancel') cancelled+=bytes;
      onTransfer?.(kind,bytes,id,at);
    }
  });
  let disk;
  return {
    session:{manifests,transport},
    async flushPages() {await disk?.flush();},
    async readPage(url,bytes,path) {
      const urgent=audio.test(path);
      let resume;
      if (version && probeCache) {
        // After the first HTTP miss the disk reader is already available.
        // Start local work only. The browser cache still has first refusal
        // and the disk timeout only starts when we actually need its result.
        if (urgent && profile==='balanced-audio') resume=disk?.probeAudio?.(url,bytes);
        const cached=await cachedPage(requestPage,url,bytes,timeoutMs);
        if (cached) {
          cacheHits++;
          cachedBytes+=cached.length;
          return cached;
        }
      }
      if (pageCache) {
        disk??=await pageCache;
        const local=await (resume?resume():disk?.read(url,bytes,urgent));
        if (local) return local;
      }
      // readManifest performs a bounded HTTP 200 GET with a known length.
      // Register only the requested page and drop its URL on settlement.
      manifests.set(url,bytes);
      try {
        const page=await transport.readManifest(url,{priority:urgent?'blocking':'needed'});
        disk?.write(url,page);
        return page;
      } finally {manifests.delete(url);}
    },
    stats() {
      const {rate,flight}=transport.stats();
      return {profile,rate,flight,peakFlight,requests,requested,arrived,cancelled,cacheHits,cachedBytes,
        ...(profile==='balanced-audio' && audioQuantum?{audioQuantum}:{}),
        ...(disk?{disk:disk.stats()}:{}),...issued.stats('request'),...delivered.stats('arrival')};
    }
  };
}
