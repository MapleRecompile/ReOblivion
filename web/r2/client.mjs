import {createSession} from './transport.mjs';
import {openEngineCache} from './engine_cache.mjs';
import {compileEngine} from './engine.mjs';
import {openPageCache} from './page_cache.mjs';
import {openAssets} from './assets.mjs';
import {browserDecoder} from './zstd.mjs';
import {mountReadOnly} from '../vfs/readonly.mjs';

// Load the engine and file catalog through one rate limiter. Index and data
// pages remain demand-loaded. Releases are supplied by the trusted launcher.
export async function streamedClient({base,engine,assets,loadZstd,createHash,
  transportOptions,signal,generation=1,layers=[]}) {
  const session=createSession(transportOptions);
  const decodeZstd=await browserDecoder(loadZstd,engine.blockBytes);
  const module=await compileEngine({base,release:engine,session,decodeZstd,createHash,signal,openCache:openEngineCache});
  signal?.throwIfAborted();
  const source=await openAssets({base,catalog:assets.catalog,catalogBytes:assets.catalogBytes,
    session,decodeZstd,pageCache:await openPageCache()});
  signal?.throwIfAborted();
  const mount=mountReadOnly([{id:'base',source},...layers],generation);
  const instance=await WebAssembly.instantiate(module,{});
  return {instance,mount,session,assetsStats:source.stats,flushAssets:source.flush};
}
