import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {zstdCompressSync,zstdDecompressSync} from 'node:zlib';
import {openAssets} from '../../web/r2/assets.mjs';
import {openPageCache} from '../../web/r2/page_cache.mjs';
import {storageFixture} from './fixtures/storage.mjs';

const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
const groups=['shared','menu','esm','meshes','textures','sounds','voices','video','misc'];
const path='Data/Oblivion - Sounds.bsa';
const raw=new Uint8Array(65);
raw[0]=42;
// One block of 32 zero words, k=0, with the leading byte preserved.
const rice=Uint8Array.of(42,0,255,255,255,255);

async function fixture({schema=3,group='sounds',codec=4,wire=rice,storage,decodeZstd}={}) {
  const index=Buffer.alloc(82);
  index.write(hash(raw),0,'hex');
  index.write(hash(wire),32,'hex');
  index.writeUInt32LE(wire.length,64);
  index.writeUInt32LE(wire.length,72);
  index.writeUInt32LE(raw.length,76);
  index[80]=groups.indexOf(group);
  index[81]=codec;
  const catalog=Buffer.from(JSON.stringify({schema,groups,indexPages:256,pageBytes:65536,
    files:[{path,bytes:raw.length,indexes:[hash(index)]}]}));
  const requests=[];
  const transport={
    async readManifest(url) {return url.includes('/index/')?index:catalog;},
    async readRange(url,start,end,total) {
      requests.push([start,end,total]);
      return wire.slice();
    }
  };
  const mount=await openAssets({base:'/',catalog:hash(catalog),catalogBytes:catalog.length,
    session:{manifests:new Map(),transport},decodeZstd,pageCache:storage && await openPageCache(storage)});
  return {mount,requests,read:()=>mount.readAt(path,0,raw.length)};
}

test('Rice descriptors require catalog 3 and the sounds group before issuing a range',async()=>{
  for (const options of [{schema:1},{schema:2},{codec:5},{group:'voices'},{group:'shared'}]) {
    const {requests,read}=await fixture(options);
    await assert.rejects(read(),/invalid page descriptor/);
    assert.deepEqual(requests,[]);
  }
  await assert.rejects(fixture({schema:4}),/unsupported catalog/);
});

test('catalog 3 continues to read raw, Zstd and both delta encodings',async()=>{
  for (const codec of [0,1,2,3]) {
    // All words are zero, so either delta predictor yields the same planes.
    const wire=codec?zstdCompressSync(raw):raw;
    const {read}=await fixture({codec,wire,decodeZstd:zstdDecompressSync});
    assert.deepEqual(await read(),raw);
  }
});

test('Rice needs no Zstd decoder, joins reads and restores only an exact OPFS key',async()=>{
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const key=hash(raw)+'.65.6.4';
  files.set(hash(raw)+'.65.6.3',rice.slice());
  files.set(hash(raw)+'.65.7.4',new Uint8Array(7));
  const cold=await fixture({storage});
  const [a,b]=await Promise.all([cold.read(),cold.read()]);
  a.fill(1);
  assert.deepEqual(b,raw);
  assert.deepEqual(await cold.read(),raw);
  assert.deepEqual(cold.requests,[[0,6,6]]);
  await cold.mount.flush();
  assert.deepEqual(files.get(key),rice);
  const warm=await fixture({storage});
  assert.deepEqual(await warm.read(),raw);
  assert.deepEqual(warm.requests,[]);
  assert.equal(warm.mount.stats().disk.restoredBytes,6);

  files.get(key)[0]^=1;
  const repair=await fixture({storage});
  assert.deepEqual(await repair.read(),raw);
  assert.deepEqual(repair.requests,[[0,6,6]]);
  await repair.mount.flush();
  assert.deepEqual(files.get(key),rice);
});

test('Rice output must match the decoded digest before caching',async()=>{
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const wire=rice.slice();
  wire[0]^=1;
  const {mount,read,requests}=await fixture({wire,storage});
  await assert.rejects(read(),/page digest/);
  await mount.flush();
  assert.equal(mount.stats().inFlight,0);
  assert.equal(files.has(hash(raw)+'.65.6.4'),false);
  wire[0]^=1;
  assert.deepEqual(await read(),raw);
  assert.equal(requests.length,2);
  await mount.flush();
});
