// End-to-end local packing, pacing, verified Zstd and Wasm instantiation.
// No listening socket, game API, browser, disk cache or active service.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {playBuild} from '../play_build.mjs';
import {playEngine} from '../play_engine.mjs';
import {engineAssets} from '../../web/play-engine.mjs';
import {openEngineCache} from '../../web/r2/engine_cache.mjs';
import {wasmDecoder} from '../../web/r2/zstd.mjs';
import {storageFixture} from '../../tests/r2/fixtures/storage.mjs';

const root=fileURLToPath(new URL('../../',import.meta.url));

export async function verifyEngine({sha,acquire},prior,profile='balanced',sharedAnchor,currentAnchor) {
  // Two compact player versions can both use the same stack-single
  // boundary map, even when neither is itself stack-single.
  const handle=playEngine(acquire,root,currentAnchor??sharedAnchor??prior?.acquire);
  const {bytes:glue}=await handle('/vendor/zstd.mjs');
  const {bytes:wasmBinary}=await handle('/vendor/zstd.wasm');
  const loader=(await import('data:text/javascript;base64,'+glue.toString('base64'))).default;
  const cache=storageFixture();
  async function run(read=handle,expected=sha,store=cache) {
    let ranges=0,largest=0;
    const source=engineAssets([],undefined,profile,{
      async request(url,{headers,cache}) {
        assert.equal(cache,'no-store');
        const {bytes,range,error}=await read(url,headers.Range);
        assert.equal(error,undefined);
        if (range) {ranges++;largest=Math.max(largest,bytes.length);}
        return new Response(bytes,{status:range?206:200,headers:{'Content-Length':String(bytes.length),
          ...(range?{'Content-Range':range}:{})}});
      },
      hash:()=>()=>createHash('sha256'),openCache:jobs=>openEngineCache(jobs,store.storage),
      decoder:async()=>wasmDecoder(await loader({wasmBinary,locateFile:path=>path}),1<<20)
    });
    const start=performance.now();
    const {instance,wasmSha256}=await source.loadEngine();
    assert.equal(wasmSha256,expected);
    assert.equal(typeof instance.exports.run,'function');
    const {pace}=source.stats();
    assert.equal(pace.requested,pace.arrived);
    assert.equal(pace.flight,0);
    assert.equal(pace.engine.requested,pace.requested);
    assert.ok(largest<=(profile==='economy'?65536:131072));
    return {ms:Math.round(performance.now()-start),ranges,largest,blocks:store.files.size,...pace};
  }
  let upgrade;
  if (prior) {
    const old=await run(playEngine(prior.acquire,root,sharedAnchor),prior.sha);
    const changed=await run();
    upgrade={previous:prior.sha,old,changed};
  }
  const cold=await run(handle,sha,prior?storageFixture():cache),warm=await run();
  assert.ok(cold.ranges>0);
  assert.equal(warm.ranges,0);
  assert.equal(warm.engine.cached,cold.engine.encoded);
  return {sha,bootstrap:glue.length+wasmBinary.length,cold,warm,upgrade};
}

if (import.meta.main) {
  const current=await playBuild(root,process.env.REOBLIVION_PLAY_DISPATCH);
  const previous=process.env.REOBLIVION_PREVIOUS_DISPATCH;
  const prior=previous===undefined?null:await playBuild(root,previous);
  console.log(JSON.stringify(await verifyEngine(current,prior,process.argv[2]),null,2));
}
