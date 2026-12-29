import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {pageMessages} from '../../web/page-worker.mjs';
import {packedPages} from '../../web/play-packed.mjs';

const version='1'.repeat(64),path='Data/test.esm',url='/asset/'+version+'/0/0';
const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
const bytes=Uint8Array.of(7);
const index=Buffer.alloc(82);
index.write(hash(bytes),0,'hex');
for (const field of [64,72,76]) index.writeUInt32LE(1,field);
const files=[{path,bytes:1,indexes:[hash(index)]}];
const catalog=Buffer.from(JSON.stringify({schema:1,pageBytes:65536,indexPages:256,
  groups:['shared','menu','esm','meshes','textures','sounds','voices','video','misc'],files}));
const packed={files,release:{catalog:hash(catalog),catalogBytes:catalog.length}};

test('engine startup overlaps a local scan without demanding any packed bytes',async()=>{
  const scan=Promise.withResolvers(),requests=[],messages=[];
  let scans=0,decoders=0;
  const receive=pageMessages(data=>messages.push(data),async url=>{
    requests.push(url);
    throw Error('engine unavailable');
  },{packs:{openCache(){scans++;return scan.promise;},decoder(){decoders++;}}});
  await receive({data:{init:true,engine:true,profile:'balanced',version,packed}});
  await receive({data:{id:-1}});
  assert.equal(scans,0);
  await receive({data:{id:0}});
  assert.equal(scans,1);
  assert.match(messages.at(-1).error,/engine unavailable/);
  // An unused preparation may fail after the engine has already stopped.
  scan.reject(Error('storage unavailable'));
  await new Promise(resolve=>setImmediate(resolve));
  assert.equal(decoders,0);
  assert.deepEqual(requests,['/stream/release.json']);
});

test('overlapping first reads start one decoder while OPFS is pending and tolerate scan failure',async()=>{
  const scan=Promise.withResolvers(),calls=[];
  const reader={session:{manifests:new Map(),transport:{
    readManifest(url){calls.push(url);return url.includes('/catalog/')?catalog:index;},
    async readRange(url){calls.push(url);return bytes;}
  }}};
  let scans=0,decoders=0;
  const pages=packedPages(reader,version,packed,{
    openCache(){scans++;return scan.promise;},decoder(){decoders++;}
  });
  await assert.rejects(pages.readPage(url,2,path),/invalid packed page/);
  assert.deepEqual([scans,decoders],[0,0]);
  const read=()=>pages.readPage(url,1,path);
  const pending=Promise.all([read(),read(),read()]);
  await new Promise(resolve=>setImmediate(resolve));
  assert.deepEqual([scans,decoders,calls.length],[1,1,0]);
  scan.reject(Error('storage unavailable'));
  assert.deepEqual(await pending,[bytes,bytes,bytes]);
  assert.deepEqual(await read(),bytes);
  await pages.flushPages();
  assert.deepEqual([scans,decoders,calls.length],[1,1,3]);
});

test('first demand reuses the prepared cache and keeps decoder failures fatal',async()=>{
  const calls=[];
  const reader={session:{manifests:new Map(),transport:{
    readManifest(url){calls.push(url);return catalog;},
    readRange:assert.fail
  }}};
  let scans=0,flushes=0;
  const openCache=()=>{
    scans++;
    return {
      has:()=>true,
      read:page=>page.hash===hash(index)?index:page.hash===hash(catalog)?catalog:bytes,
      flush(){flushes++;}
    };
  };
  const pages=packedPages(reader,version,packed,{openCache,decoder:()=>null});
  pages.preparePageCache();
  assert.deepEqual(await pages.readPage(url,1,path),bytes);
  await pages.flushPages();
  assert.deepEqual([scans,flushes,calls.length],[1,1,0]);
  const broken=packedPages(reader,version,packed,{
    openCache(){throw Error('storage unavailable');},
    async decoder(){throw Error('decoder unavailable');}
  });
  await assert.rejects(broken.readPage(url,1,path),/decoder unavailable/);
  assert.equal(calls.length,0);
});

test('restart reuses only the pinned catalog and refetches corrupt or changed metadata',async()=>{
  const stored=new Map(),calls=[];
  async function mount(data) {
    const release={catalog:hash(data),catalogBytes:data.length};
    const reader={
      stats:()=>({}),
      session:{manifests:new Map(),transport:{
        readManifest(url){calls.push(url);return url.includes('/catalog/')?data:index;},
        async readRange(url){calls.push(url);return bytes;}
      }}
    };
    const pages=packedPages(reader,version,{files,release},{
      openCache:()=>({
        has:page=>stored.has(page.hash),
        read:page=>stored.get(page.hash),
        write(page,data){stored.set(page.hash,Uint8Array.from(data));},
        flush(){},stats:()=>({})
      }),
      decoder:()=>null
    });
    assert.deepEqual(await pages.readPage(url,1,path),bytes);
    await pages.flushPages();
    return pages.stats().packed.disk;
  }
  assert.equal((await mount(catalog)).restoredCatalogBytes,0);
  assert.equal(calls.length,3);
  calls.length=0;
  const warm=await mount(catalog);
  assert.equal(warm.restoredCatalogBytes,catalog.length);
  assert.equal(warm.restoredIndexes,1);
  assert.equal(warm.restoredPages,1);
  assert.deepEqual(calls,[]);
  for (const bad of [new Uint8Array(catalog.length),catalog.subarray(1)]) {
    stored.set(hash(catalog),bad);
    assert.equal((await mount(catalog)).restoredCatalogBytes,0);
    assert.deepEqual(calls.splice(0),['/packs/catalog/'+hash(catalog)+'.json']);
    assert.equal((await mount(catalog)).restoredCatalogBytes,catalog.length);
  }
  const updated=Buffer.concat([catalog,Buffer.from(' ')]);
  assert.equal((await mount(updated)).restoredCatalogBytes,0);
  assert.deepEqual(calls,['/packs/catalog/'+hash(updated)+'.json']);
});
