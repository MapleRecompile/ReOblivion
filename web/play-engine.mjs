import {assets} from './play-assets.mjs';
import {pacedReader} from './play-pacing.mjs';
import {compileEngine} from './r2/engine.mjs';
import {openEngineCache} from './r2/engine_cache.mjs';
import {browserDecoder} from './r2/zstd.mjs';

// All engine reads and game pages use this one transport, including the
// fixed-size bootstrap. Keep local Wasm cache hits out of the network budget.
export async function compilePlayerEngine(reader,progress,{openCache=openEngineCache,
    decoder=()=>browserDecoder(async()=> (await import('/vendor/zstd.mjs')).default(),1<<20),
    hash=async()=> (await import('./mods/hash.mjs')).createHash}={}) {
  if (!['balanced','balanced-audio','economy','fast'].includes(reader.stats().profile)) throw RangeError('engine profile');
  const {transport,manifests}=reader.session;
  const url='/stream/release.json';
  manifests.set(url,512);
  const data=await transport.readManifest(url,{priority:'blocking'});
  const release=JSON.parse(new TextDecoder().decode(data));
  if (release.blockBytes!==1<<20 || !Number.isSafeInteger(release.wasmBytes) ||
      release.wasmBytes>400<<20) throw Error('invalid local engine release');
  let received=0,encoded=0,last=0;
  const session={manifests,transport:{
    readManifest:transport.readManifest,
    async readRange(...args) {
      const bytes=await transport.readRange(...args);
      received+=bytes.length;
      if (received-last>=1048576 || received===encoded) {
        last=received;
        progress?.(received,encoded);
      }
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
  const engine={raw:release.wasmBytes,encoded,requested:received+512+release.catalogBytes,
    cached:encoded-received};
  return {module,wasmSha256:release.wasmSha256,engine};
}

export function engineAssets(files,version,profile,{request=fetch,...options}={}) {
  const reader=pacedReader(request,version,{...options,profile});
  let engine;
  const source=assets(files,request,2048,version,{
    readPage:reader.readPage,stats:()=>({...reader.stats(),engine})
  });
  async function loadEngine(progress) {
    const {module,wasmSha256,engine:summary}=await compilePlayerEngine(reader,progress,options);
    engine=summary;
    return {instance:await WebAssembly.instantiate(module,{}),wasmSha256};
  }
  return {...source,loadEngine};
}
