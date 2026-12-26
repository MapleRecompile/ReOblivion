import {sha256} from '/vendor/sha2.js';
import {bytesToHex} from '/vendor/utils.js';
import {streamedClient} from '../../web/r2/client.mjs';
import {verifyWinMain} from './winmain.mjs';
import {ioMetrics} from '../../tools/perf/metrics.mjs';

try {
  const {layout,imports,file,engine,assets}=await (await fetch('/profile')).json();
  const events=[];
  const start=performance.now();
  const {instance,mount,assetsStats}=await streamedClient({
    base:location.origin,engine,assets,
    loadZstd:async()=> (await import('/vendor/zstd.mjs')).default(),
    createHash() {
      const hash=sha256.create();
      return {update:bytes=>hash.update(bytes),digest:()=>bytesToHex(hash.digest())};
    },
    transportOptions:{pacing:{profile:'balanced'},
      onTransfer(kind,bytes){events.push({at:performance.now(),kind,bytes});}}
  });
  const compiled=performance.now();
  if (assetsStats().cachedBytes!==0) throw Error('eager data fetch');
  const result=await verifyWinMain(instance.exports,layout,imports,{mount},file.sha256);
  const end=performance.now();
  const {arrived,requested,peakInFlightBytes,inFlightBytes}=ioMetrics({io:{events,dropped:0},start,end});
  if (inFlightBytes || requested.bytes!==arrived.bytes) throw Error('transfer accounting');
  const before=events.length;
  const handle=mount.open(file.path);
  try { await mount.readAt(handle,0,file.bytes); } finally { mount.close(handle); }
  if (events.length!==before) throw Error('repeated transfer');
  postMessage({result,io:{arrived,peakInFlightBytes,engineMs:Math.round(compiled-start),
    startupMs:Math.round(end-compiled),warmReadBytes:0}});
} catch (e) { postMessage({error:String(e).slice(0,500)}); }
