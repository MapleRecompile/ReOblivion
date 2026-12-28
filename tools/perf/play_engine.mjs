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
const {sha,acquire}=await playBuild(root,process.env.REOBLIVION_PLAY_DISPATCH);
const handle=playEngine(acquire,root),profile=process.argv[2]??'balanced';
const {bytes:glue}=await handle('/vendor/zstd.mjs');
const {bytes:wasmBinary}=await handle('/vendor/zstd.wasm');
const loader=(await import('data:text/javascript;base64,'+glue.toString('base64'))).default;
const cache=storageFixture();
async function run() {
  let ranges=0,largest=0;
  const source=engineAssets([],undefined,profile,{
    async request(url,{headers,cache}) {
      assert.equal(cache,'no-store');
      const {bytes,range,error}=await handle(url,headers.Range);
      assert.equal(error,undefined);
      if (range) {ranges++;largest=Math.max(largest,bytes.length);}
      return new Response(bytes,{status:range?206:200,headers:{'Content-Length':String(bytes.length),
        ...(range?{'Content-Range':range}:{})}});
    },
    hash:()=>()=>createHash('sha256'),openCache:jobs=>openEngineCache(jobs,cache.storage),
    decoder:async()=>wasmDecoder(await loader({wasmBinary,locateFile:path=>path}),1<<20)
  });
  const start=performance.now();
  const {instance,wasmSha256}=await source.loadEngine();
  assert.equal(wasmSha256,sha);
  assert.equal(typeof instance.exports.run,'function');
  const {pace}=source.stats();
  assert.equal(pace.requested,pace.arrived);
  assert.equal(pace.flight,0);
  assert.equal(pace.engine.requested,pace.requested);
  assert.ok(largest<=(profile==='economy'?65536:131072));
  return {ms:Math.round(performance.now()-start),ranges,largest,blocks:cache.files.size,...pace};
}
const cold=await run(),warm=await run();
assert.ok(cold.ranges>0);
assert.equal(warm.ranges,0);
assert.equal(warm.engine.cached,cold.engine.encoded);
console.log(JSON.stringify({sha,bootstrap:glue.length+wasmBinary.length,cold,warm},null,2));
