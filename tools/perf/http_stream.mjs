// Replay a three-page read during compressed engine delivery. The two
// page-message handlers share cache storage only, never the game's LRU.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {zstdDecompressSync} from 'node:zlib';
import {pageMessages} from '../../web/page-worker.mjs';
import {workerAssets} from '../../web/worker-assets.mjs';
import {openEngineCache} from '../../web/r2/engine_cache.mjs';
import {storageFixture} from '../../tests/r2/fixtures/storage.mjs';

const page=65536,profile='balanced-audio';

export async function checkStream({files,assetVersion,serverBudget},expected,request) {
  assert.equal(serverBudget,profile);
  assert.match(assetVersion,/^[a-f0-9]{64}$/);
  const audio=files.find(f=>/oblivion - sounds\.bsa$/i.test(f.path) && f.bytes>=3*page);
  assert.ok(audio,'expected original sound archive');
  const cache=storageFixture(),rows=new Map();
  const disk={estimate:()=>({quota:2**30,usage:0}),open:()=>({
    async get(key) {return structuredClone(rows.get(key));},
    async put(row) {rows.set(row.key,structuredClone(row));return false;}
  })};
  let reference;
  async function load(warm) {
    let ranges=0,largest=0,pages=0;
    async function fetchPart(url,init) {
      assert.ok(url.startsWith('/stream/') || url.startsWith('/asset/'));
      const response=await request(url,init);
      const size=Number(response.headers.get('content-length'));
      assert.ok(Number.isSafeInteger(size) && size>0);
      if (url.startsWith('/asset/')) {
        assert.equal(size,page);
        pages++;
      } else if (response.status===206) {
        largest=Math.max(largest,size);
        ranges++;
      }
      return response;
    }
    function spawn() {
      const port={terminate(){}};
      const receive=pageMessages((result,transfer)=>{
        const data=structuredClone(result,{transfer});
        queueMicrotask(()=>port.onmessage({data}));
      },fetchPart,{disk,decoder:()=>zstdDecompressSync,hash:()=>()=>createHash('sha256'),
        openCache:jobs=>openEngineCache(jobs,cache.storage)});
      port.postMessage=data=>{void receive({data});};
      return port;
    }
    const source=workerAssets(files,assetVersion,profile,8,spawn,3,true);
    try {
      const [{instance,wasmSha256},bytes]=await Promise.all([
        source.loadEngine(),source.readAt(audio.path,1,2*page)]);
      assert.equal(wasmSha256,expected);
      assert.equal(typeof instance.exports.run,'function');
      assert.deepEqual(source.readCachedAt(audio.path,1,2*page),bytes);
      if (warm) assert.deepEqual(bytes,reference);
      else reference=bytes;
      await source.flushPages();
      const {pace,ioWorker,readWindow}=source.stats();
      assert.equal(ioWorker.peak,3);
      assert.equal(readWindow.overlapped,1);
      assert.equal(pace.flight,0);
      assert.equal(pace.requested,pace.arrived);
      assert.equal(pace.requested,pace.engine.requested+pages*page);
      assert.equal(pages,warm?0:3);
      assert.equal(ranges===0,warm);
      assert.ok(largest<=131072);
      assert.equal(pace.engine.cached,warm?pace.engine.encoded:0);
      return {pages,ranges,largest,requested:pace.requested,engine:pace.engine,
        requestPeak100ms:pace.requestPeak100ms,requestPeak1s:pace.requestPeak1s};
    } finally {source.close();}
  }
  return {profile,cold:await load(false),warm:await load(true)};
}

if (import.meta.main) {
  const [address,expected]=process.argv.slice(2);
  assert.match(address,/^127\.0\.0\.1:[1-9]\d{0,4}$/);
  assert.match(expected,/^[a-f0-9]{64}$/);
  const request=(path,init)=>fetch('http://'+address+path,{...init,redirect:'error'});
  const config=await (await request('/profile')).json();
  console.log(JSON.stringify(await checkStream(config,expected,request)));
}
