import {assets} from './play-assets.mjs';
import {pacedReader} from './play-pacing.mjs';
import {compileEngine} from './r2/engine.mjs';
import {openEngineCache} from './r2/engine_cache.mjs';
import {browserDecoder} from './r2/zstd.mjs';

// All engine reads and game pages use this one transport, including the
// fixed-size bootstrap. Keep local Wasm cache hits out of the network budget.
export function engineAssets(files,version,profile,{request=fetch,openCache=openEngineCache,
    decoder=()=>browserDecoder(async()=> (await import('/vendor/zstd.mjs')).default(),1<<20),
    hash=async()=> (await import('./mods/hash.mjs')).createHash,...options}={}) {
  if (!['balanced','economy','fast'].includes(profile)) throw RangeError('engine profile');
  const reader=pacedReader(request,version,{...options,profile});
  const {transport,manifests}=reader.session;
  const stats=reader.stats;
  let engine;
  reader.stats=()=>({...stats(),engine});
  const source=assets(files,request,2048,version,reader);
  async function loadEngine(progress) {
    const url='/stream/release.json';
    manifests.set(url,512);
    const data=await transport.readManifest(url,{priority:'blocking'});
    const release=JSON.parse(new TextDecoder().decode(data));
    if (release.blockBytes!==1<<20 || !Number.isSafeInteger(release.wasmBytes) ||
        release.wasmBytes>400<<20) throw Error('invalid local engine release');
    let received=0,encoded=0;
    const session={manifests,transport:{
      readManifest:transport.readManifest,
      async readRange(...args) {
        const bytes=await transport.readRange(...args);
        received+=bytes.length;
        progress?.(received,encoded);
        return bytes;
      }
    }};
    const module=await compileEngine({session,base:'/stream',release,
      decodeZstd:await decoder(),createHash:await hash(),
      openCache(jobs) {
        encoded=jobs.reduce((n,job)=>n+job.size,0);
        return openCache(jobs);
      }
    });
    engine={raw:release.wasmBytes,encoded,requested:received+512+release.catalogBytes,
      cached:encoded-received};
    return {instance:await WebAssembly.instantiate(module,{}),wasmSha256:release.wasmSha256};
  }
  return {...source,loadEngine};
}
