// One network scheduler per mount. No game instance, saves, handles, renderer
// or second LRU here. Every successful read gives up ownership of its page.
import {pacedReader} from './play-pacing.mjs';

export function pageMessages(send,request=fetch,engineOptions) {
  let reader,packed,canCompile=false;
  return async({data})=>{
    const {id,url,bytes,path}=data;
    try {
      if (data.init) {
        if (reader) throw Error('duplicate page worker initialization');
        canCompile=!!(data.engine && data.profile);
        if (data.packed && !canCompile) throw Error('packs require a paced engine');
        const pageCache=canCompile && data.version && !data.packed?
          import('./play-page-cache.mjs').then(m=>m.playerPageCache(data.version,engineOptions?.disk))
            .catch(()=>null):null;
        reader=data.profile?pacedReader(request,data.version,{profile:data.profile,pageCache,
          audioQuantum:data.packed?1024:4096}):{
          async readPage(url) {
            const response=await request(url,{redirect:'error',signal:AbortSignal.timeout(15000)});
            if (response.status!==200) throw Error('asset HTTP '+response.status);
            return new Uint8Array(await response.arrayBuffer());
          }
        };
        if (data.packed) {
          const base=reader;
          packed=import('./play-packed.mjs').then(m=>m.packedPages(base,data.version,data.packed,engineOptions?.packs));
          // Forward initialization failures on the first request, even if
          // messages arrive while the module is still loading.
          packed.catch(()=>{});
        }
        return;
      }
      if (packed) reader=await packed;
      if (id===-1 && reader?.flushPages) {
        await reader.flushPages();
        send({id,pace:reader.stats()});
        return;
      }
      // ID 0 is reserved for a single verified module. Structured clone
      // shares compiled code, while the game Worker owns the instance.
      if (id===0 && canCompile) {
        canCompile=false;
        reader.preparePageCache?.();
        const {compilePlayerEngine}=await import('./play-engine.mjs');
        const progress=(received,total)=>send({id,received,total});
        const result=await compilePlayerEngine(reader,progress,engineOptions);
        send({id,...result,pace:reader.stats()});
        return;
      }
      if (!reader || !Number.isSafeInteger(id) || id<1 || !Number.isSafeInteger(bytes) || bytes<1 ||
          bytes>65536 || !/^\/asset\/(?:[0-9a-f]{64}\/)?\d+\/\d+$/.test(url))
        throw Error('invalid page worker request');
      const page=await reader.readPage(url,bytes,path);
      if (page.length!==bytes || page.buffer.byteLength!==bytes) throw Error('short asset page');
      const {music}=data;
      if (music!==undefined) {
        if (!/^data[\\/]music[\\/].+\.mp3$/i.test(path) || !(music instanceof SharedArrayBuffer) ||
            music.byteLength!==4+bytes) throw Error('invalid shared music page');
        new Uint8Array(music,4).set(page);
        Atomics.store(new Int32Array(music,0,1),0,bytes);
      }
      send({id,page,pace:reader.stats?.()},[page.buffer]);
    } catch (error) {
      send({id,pace:reader?.stats?.(),error:String(error).slice(0,300)});
    }
  };
}
if (typeof self!=='undefined') self.onmessage=pageMessages(self.postMessage.bind(self));
