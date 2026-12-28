import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {constants,zstdCompress,zstdDecompressSync} from 'node:zlib';
import {promisify} from 'node:util';
import {playEngine} from '../../tools/play_engine.mjs';
import {engineAssets} from '../../web/play-engine.mjs';
import {openEngineCache} from '../../web/r2/engine_cache.mjs';
import {storageFixture} from '../r2/fixtures/storage.mjs';

const page=65536,signature=Buffer.from([0,97,115,109,1,0,0,0]);
const digest=bytes=>createHash('sha256').update(bytes).digest('hex');
function fixture() {
  // Valid custom section crossing a 1 MiB boundary. One incompressible
  // prefix forces several Range requests, then a highly compressible tail.
  const bytes=Buffer.alloc((1<<20)+4096);
  const size=bytes.length-12;
  bytes.set(signature);
  bytes.set([0,128|(size&127),128|((size>>7)&127),size>>14,0],8);
  let x=17;
  for (let i=13;i<170000;i++) {
    x^=x<<13;x^=x>>>17;x^=x<<5;
    bytes[i]=x;
  }
  return bytes;
}
function server(data) {
  const state={data,opened:0,closed:0};
  const handle=playEngine(async()=>{
    const source=state.data;
    state.opened++;
    return {size:source.length,sha:state.sha??digest(source),file:{
      async read(dst,start,n,pos) {
        return {bytesRead:source.copy(dst,start,pos,pos+Math.min(n,32768))};
      },
      async close() {state.closed++;}
    }};
  });
  return {handle,state};
}
function setup(handle,store,{profile='fast',damage=false}={}) {
  const path='Data/Test.bsa',files=[{path,bytes:page}];
  const events=[],calls=[];
  const source=engineAssets(files,'a'.repeat(64),profile,{
    openCache:jobs=>openEngineCache(jobs,store),
    decoder:()=>zstdDecompressSync,hash:()=>()=>createHash('sha256'),
    onTransfer(kind,bytes,id,at) {if (kind==='request') events.push({at,bytes,id});},
    async request(url,{headers,cache}) {
      const asset=url.startsWith('/asset/');
      assert.equal(cache,asset?'default':'no-store');
      const {bytes,range,error}=asset?{bytes:Buffer.alloc(page,7)}:await handle(url,headers.Range);
      assert.equal(error,undefined);
      calls.push({url,range,n:bytes.length});
      const data=Uint8Array.from(bytes);
      if (damage && range) data[0]^=1;
      return new Response(data,{status:range?206:200,headers:{
        'Content-Length':String(bytes.length),...(range?{'Content-Range':range}:{})}});
    }
  });
  return {source,events,calls,path};
}

test('real Range loader shares one economy budget with pages, reuses and repairs only verified blocks',async()=>{
  const bytes=fixture(),{handle,state}=server(bytes),{storage,files}=storageFixture();
  const {source,events,calls,path}=setup(handle,storage,{profile:'economy'});
  assert.equal(state.opened,0);
  const [pageData,loaded]=await Promise.all([source.readAt(path,0,1),source.loadEngine()]);
  assert.deepEqual([...pageData],[7]);
  assert.equal(loaded.wasmSha256,digest(bytes));
  assert.ok(loaded.instance instanceof WebAssembly.Instance);
  assert.ok(calls.filter(c=>c.range).length>=4);
  assert.ok(calls.every(c=>c.n<=page && c.url!=='/game.wasm'));
  const {pace}=source.stats();
  assert.equal(pace.requested,pace.engine.requested+page);
  assert.equal(pace.arrived,pace.requested);
  assert.equal(pace.engine.cached,0);
  assert.equal(pace.engine.raw,bytes.length);
  assert.equal(pace.rate,8*page);
  assert.equal(events.length,calls.length);
  assert.equal(new Set(events.map(e=>e.id)).size,calls.length);
  assert.ok(pace.peakFlight<=2*page);
  assert.ok(pace.requestPeak100ms<=page+.1*pace.rate);
  assert.equal(files.size,2);
  const warm=setup(handle,storage);
  await warm.source.loadEngine();
  assert.equal(warm.calls.length,2);
  assert.equal(warm.source.stats().pace.engine.cached,pace.engine.encoded);
  const tail=[...files.values()].sort((a,b)=>a.length-b.length)[0];
  tail[0]^=1;
  const repair=setup(handle,storage);
  await repair.source.loadEngine();
  assert.deepEqual(repair.calls.filter(c=>c.range).map(c=>c.n),[tail.length]);
  assert.equal(state.closed,state.opened);
});

test('a bad network digest stops the launch without a whole Wasm GET or cache publication',async()=>{
  const {handle}=server(signature),{storage,files}=storageFixture();
  const {source,calls}=setup(handle,storage,{damage:true});
  await assert.rejects(source.loadEngine(),/digest mismatch/);
  assert.equal(calls.length,3);
  assert.equal(files.size,0);
  assert.equal(source.stats().pace.flight,0);
});

test('a release pins its object IDs, shares packing and rejects stale builds and wide ranges',async()=>{
  const {handle,state}=server(fixture());
  const release='/stream/release.json';
  const [a,b]=await Promise.all([handle(release),handle(release)]);
  assert.equal(a.bytes.length,512);
  assert.deepEqual(b.bytes,a.bytes);
  assert.equal(state.opened,1);
  const {catalog}=JSON.parse(a.bytes);
  const index='/stream/catalog/'+catalog+'.json';
  const [id,n]=JSON.parse((await handle(index)).bytes).objects[0];
  const path='/stream/engine/'+id+'.pack';
  for (const range of [undefined,'bytes=0-','bytes=2-1','bytes=0-131072','bytes=1-2,3-4','bytes=0-'+n])
    assert.equal((await handle(path,range)).error,416);
  const part=await handle(path,'bytes=0-131071');
  assert.equal(part.range,'bytes 0-131071/'+n);
  assert.equal(part.bytes.length,131072);
  state.sha='0'.repeat(64);
  await assert.rejects(handle(release),/changed/);
  state.sha=undefined;
  state.data=signature;
  await handle(release);
  assert.equal((await handle(path,'bytes=0-1')).error,409);
  assert.equal((await handle(index)).error,409);
  assert.equal(state.opened,state.closed);
});

test('ordered pairs and the odd final block match serial level 8 encoding',async()=>{
  const block=1<<20,bytes=Buffer.concat([fixture(),fixture()]);
  const {handle,state}=server(bytes);
  const release=JSON.parse((await handle('/stream/release.json')).bytes);
  const catalog=JSON.parse((await handle('/stream/catalog/'+release.catalog+'.json')).bytes);
  assert.equal(release.wasmSha256,digest(bytes));
  const rows=catalog.objects.flatMap(o=>o[2]);
  assert.equal(rows.length,3);
  for(const [i,row] of rows.entries()) {
    const raw=bytes.subarray(i*block,(i+1)*block);
    const encoded=await promisify(zstdCompress)(raw,{params:{[constants.ZSTD_c_compressionLevel]:8}});
    assert.deepEqual(row,[encoded.length,1,digest(encoded),digest(raw)]);
  }
  assert.equal(state.opened,state.closed);
});
