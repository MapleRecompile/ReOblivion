// One network scheduler per mount. No Wasm memory, saves, handles, renderer
// or second LRU here. Every successful read gives up ownership of its page.
import {pacedReader} from './play-pacing.mjs';

let reader;
self.onmessage=async({data})=>{
  const {id,url,bytes,path}=data;
  try {
    if (data.init) {
      if (reader) throw Error('duplicate page worker initialization');
      reader=data.profile?pacedReader(fetch,data.version,{profile:data.profile}):{
        async readPage(url) {
          const response=await fetch(url,{redirect:'error',signal:AbortSignal.timeout(15000)});
          if (response.status!==200) throw Error('asset HTTP '+response.status);
          return new Uint8Array(await response.arrayBuffer());
        }
      };
      return;
    }
    if (!reader || !Number.isSafeInteger(id) || id<1 || !Number.isSafeInteger(bytes) || bytes<1 ||
        bytes>65536 || !/^\/asset\/(?:[0-9a-f]{64}\/)?\d+\/\d+$/.test(url))
      throw Error('invalid page worker request');
    const page=await reader.readPage(url,bytes,path);
    if (page.length!==bytes || page.buffer.byteLength!==bytes) throw Error('short asset page');
    postMessage({id,page,pace:reader.stats?.()},[page.buffer]);
  } catch (error) {
    postMessage({id,pace:reader?.stats?.(),error:String(error).slice(0,300)});
  }
};
