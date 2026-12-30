import { test } from 'node:test';
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { zstdDecompressSync } from 'node:zlib';
import { storageFixture } from './fixtures/storage.mjs';
import { openPageCache } from '../../web/r2/page_cache.mjs';
import { openAssets } from '../../web/r2/assets.mjs';

const PAGE = 65536;
const fixture = JSON.parse(execFileSync('python3', ['-B','-c', `
import tempfile, base64, json
from pathlib import Path
from tools.image.inventory import collect
from tools.image.source import open_source
from tools.pack import assets
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    (root/'Data').mkdir()
    (root/'Oblivion.exe').write_bytes(b'MZ')
    (root/'Data/test.esm').write_bytes(b'a'*65536 + b'b'*65536 + b'c'*65536 + b'a'*(253*65536) + b'end')
    out = root/'pack'
    with open_source(root, image=False) as source:
        summary = assets.build(source, dict(files=collect(source)), out)
    print(json.dumps(dict(summary=summary, blobs={p.relative_to(out).as_posix():
        base64.b64encode(p.read_bytes()).decode() for p in out.rglob('*') if p.is_file()})))
`], { cwd:new URL('../../',import.meta.url), encoding:'utf8' }));

function setup(options = {}) {
  const reads = [];
  let damage;
  async function fetchImpl(url, { headers }) {
    const data = Buffer.from(fixture.blobs[url.slice(1)], 'base64');
    reads.push([url,headers.Range]);
    if (damage && url.startsWith('/' + damage)) data[0] ^= 1;
    if (!headers.Range) return new Response(data);
    const span = headers.Range.slice(6);
    const [start,end] = span.split('-').map(Number);
    return new Response(data.subarray(start,end+1), {
      status:206, headers:{'Content-Range':'bytes '+span+'/'+data.length}
    });
  }
  return { reads, damage:kind => damage = kind, open: () => openAssets({
    ...fixture.summary, base:'/', transportOptions:{fetchImpl}, decodeZstd:zstdDecompressSync, ...options
  }) };
}
const file = 'DATA/test.esm';

test('Python N0 output, lazy indexes, contiguous coalescing, shared in-flight and hot reads', async () => {
  const {open,reads} = setup();
  const reader = await open();
  assert.equal(reads.length,1);
  const [both,one] = await Promise.all([reader.readAt(file,PAGE-1,2),reader.readAt(file,0,1)]);
  assert.deepEqual(both,Uint8Array.of(97,98));
  assert.equal(reads.length,3);
  one[0] = 0;
  assert.equal((await reader.readAt(file,0,1))[0],97);
  assert.equal(reads.length,3);
  assert.deepEqual(await reader.readAt(file,256*PAGE-1,4),Uint8Array.of(97,101,110,100));
  assert.equal(reads.length,5);
  assert.equal(reads.filter(([url]) => url.startsWith('/index')).length,2);
});

test('single-page reads stay private across concurrent joins, transfers and short tail hits',async()=>{
  const {open,reads}=setup();
  const mount=await open();
  const [whole,other,part]=await Promise.all([
    mount.readAt(file,0,PAGE,{priority:'blocking'}),
    mount.readAt(file,0,PAGE),
    mount.readAt(file,PAGE-2,2)
  ]);
  assert.equal(reads.length,3);
  assert.equal(part.buffer.byteLength,2);
  const moved=structuredClone(whole,{transfer:[whole.buffer]});
  assert.equal(whole.byteLength,0);
  moved.fill(0);
  assert.equal(other.at(-1),97);
  other.fill(1);
  assert.deepEqual(part,Uint8Array.of(97,97));
  const hot=await mount.readAt(file,0,PAGE);
  assert.ok(hot.every(x=>x===97));
  structuredClone(hot,{transfer:[hot.buffer]});
  assert.equal((await mount.readAt(file,PAGE-1,1))[0],97);
  assert.equal(reads.length,3);
  const tail=await mount.readAt(file,256*PAGE,3);
  assert.deepEqual(tail,Uint8Array.of(101,110,100));
  structuredClone(tail,{transfer:[tail.buffer]});
  assert.deepEqual(await mount.readAt(file,256*PAGE+1,2),Uint8Array.of(110,100));
  assert.equal(reads.length,5);
  assert.equal(mount.stats().inFlight,0);
});

test('synchronous decoder may reuse one slab across neighboring pages', async () => {
  const scratch=new Uint8Array(PAGE+32);
  let decoded=0;
  const {open}=setup({decodeZstd(input,options) {
    const out=zstdDecompressSync(input,options);
    decoded++;
    scratch.set(out,16);
    return scratch.subarray(16,16+out.length);
  }});
  const mount=await open();
  const data=await mount.readAt(file,PAGE-1,PAGE+2);
  assert.equal(decoded,3);
  assert.deepEqual([data[0],data[1],data.at(-1)],[97,98,99]);
  scratch.fill(0);
  data.fill(0);
  assert.deepEqual(await mount.readAt(file,PAGE-1,2),Uint8Array.of(97,98));
  assert.equal(decoded,3);
});

test('decoder reuse during asynchronous verification cannot change a validated page',async()=>{
  const {open}=setup({decodeZstd(input,options) {
    const out=zstdDecompressSync(input,options);
    queueMicrotask(()=>queueMicrotask(()=>out.fill(0)));
    return out;
  }});
  const mount=await open();
  assert.equal((await mount.readAt(file,0,1))[0],97);
  assert.equal((await mount.readAt(file,0,1))[0],97);
});

test('cached middle page splits requests and LRU is byte bounded', async () => {
  const {open,reads} = setup({cacheBytes:PAGE*2 + 256*82});
  const reader = await open();
  await reader.readAt(file,PAGE,1);
  await reader.readAt(file,0,PAGE*3);
  assert.equal(reads.length,5);
  const {cachedBytes,storedBytes,decodedBytes}=reader.stats();
  const wire=reads.slice(2).reduce((n,[,range])=>{
    const [start,end]=range.slice(6).split('-').map(Number);
    return n+end-start+1;
  },0);
  assert.equal(storedBytes,256*82+wire);
  assert.equal(decodedBytes,PAGE);
  assert.equal(cachedBytes,storedBytes+decodedBytes);
  assert.ok(cachedBytes<=PAGE*2+256*82);
  const spans = reads.slice(2).map(([,r]) => r.slice(6).split('-').map(Number));
  assert.equal(spans[1][1]+1,spans[0][0]);
  assert.equal(spans[0][1]+1,spans[2][0]);
});

test('cold compressed pages share a verified restore without fetching the range again', async()=>{
  let decodes=0,bad=false;
  const {open,reads}=setup({cacheBytes:256*82+1024,decodeZstd:(input,opts)=>{
    decodes++;
    const data=zstdDecompressSync(input,opts);
    if (bad) data[0]^=1;
    return data;
  }});
  const reader=await open();
  const data=await reader.readAt(file,0,3*PAGE);
  assert.equal(reader.stats().decodedBytes,0);
  assert.equal(decodes,3);
  const requests=reads.length;
  bad=true;
  await assert.rejects(reader.readAt(file,0,1),/page digest/);
  assert.equal(reader.stats().inFlight,0);
  bad=false;
  const pair=await Promise.all([reader.readAt(file,0,1),reader.readAt(file,1,1)]);
  assert.equal(decodes,5);
  assert.equal(reader.stats().restores,2);
  assert.deepEqual(pair,[Uint8Array.of(97),Uint8Array.of(97)]);
  assert.deepEqual(await reader.readAt(file,0,3*PAGE),data);
  assert.equal(reads.length,requests);
});

test('wire LRU evicts only after all decoded copies are gone',async()=>{
  const index=256*82;
  const {open,reads}=setup({cacheBytes:index+20});
  const reader=await open();
  for (const offset of [0,PAGE,0]) {
    await reader.readAt(file,offset,1);
    assert.ok(reader.stats().cachedBytes<=index+20);
  }
  assert.equal(reads.filter(([,range])=>range).length,3);
  const empty=await setup({cacheBytes:0}).open();
  await empty.readAt(file,0,1);
  assert.equal(empty.stats().cachedBytes,0);
});

test('reject catalog, index and page corruption and retry cleanly', async () => {
  for (const kind of ['catalog','index','assets']) {
    const s = setup();
    s.damage(kind);
    if (kind === 'catalog') await assert.rejects(s.open(), /catalog digest/);
    else {
      const reader = await s.open();
      await assert.rejects(reader.readAt(file,0,1));
      s.damage(null);
      assert.equal((await reader.readAt(file,0,1))[0],97);
    }
  }
});

test('bounds, empty reads, absent decoder, invalid output size and digest', async () => {
  const s = setup({decodeZstd:null});
  const reader = await s.open();
  for (const args of [[-1,1],[1,-1],[0,256*PAGE+4],[.5,1]])
    await assert.rejects(reader.readAt(file,...args),/bounds/);
  assert.equal((await reader.readAt(file,0,0)).length,0);
  assert.equal(s.reads.length,1);
  await assert.rejects(reader.readAt(file,0,1),/Zstd decoder required/);
  for (const excess of [0,1]) {
    const bad = await setup({decodeZstd:(_,opts) => {
      assert.equal(opts.maxOutputLength,PAGE);
      return new Uint8Array(PAGE+excess);
    }}).open();
    await assert.rejects(bad.readAt(file,0,1), /page digest/);
  }
});

test('mounting and enumerating verified remote files needs only the catalog',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const s=setup();
  const source=await s.open();
  const vfs=mountReadOnly([{id:'base',source}],1);
  assert.equal(vfs.stat(file).path,'Data/test.esm');
  assert.equal(vfs.list('data','*.esm').length,1);
  assert.equal(s.reads.length,1);
  const h=vfs.open(file);
  assert.deepEqual([...(await vfs.readAt(h,PAGE-1,2))],[97,98]);
  vfs.close(h);
});

test('restart restores checked wire pages, splits around gaps and repairs one damaged page', async () => {
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  async function session() {
    const {open,reads}=setup({pageCache:await openPageCache(storage)});
    const reader=await open();
    const [all,second]=await Promise.all([
      reader.readAt(file,0,3*PAGE),reader.readAt(file,PAGE,1)
    ]);
    assert.deepEqual(second,Uint8Array.of(98));
    for (let i=0;i<3;i++) assert.deepEqual(all.slice(i*PAGE,(i+1)*PAGE),new Uint8Array(PAGE).fill(97+i));
    await reader.flush();
    return {disk:reader.stats().disk,ranges:reads.filter(x=>x[1]).map(x=>x[1]),
            indexes:reads.filter(([url])=>url.startsWith('/index/')).length};
  }
  const cold=await session();
  assert.equal(cold.disk.written,4);
  assert.equal(cold.indexes,1);
  assert.equal(cold.ranges.length,1);
  assert.equal(files.size,4);
  const warm=await session();
  assert.equal(warm.disk.restoredPages,3);
  assert.equal(warm.indexes,0);
  assert.equal(warm.disk.restoredIndexes,1);
  assert.equal(warm.disk.restoredIndexBytes,256*82);
  assert.equal(warm.disk.restoredBytes+warm.disk.restoredIndexBytes,cold.disk.used);
  assert.deepEqual(warm.ranges,[]);
  const {createHash}=await import('node:crypto');
  const names=[97,98,99].map(v=>{
    const digest=createHash('sha256').update(Buffer.alloc(PAGE,v)).digest('hex');
    return [...files.keys()].find(k=>k.startsWith(digest+'.'));
  });
  const index=[...files.keys()].find(k=>!names.includes(k));
  files.get(index)[0]^=1;
  const indexRepair=await session();
  assert.equal(indexRepair.indexes,1);
  assert.deepEqual(indexRepair.ranges,[]);
  assert.equal(indexRepair.disk.written,1);
  const [a,b,c]=names.map(k=>files.get(k).length);
  files.get(names[1])[0]^=1;
  const repair=await session();
  assert.equal(repair.disk.restoredPages,2);
  assert.equal(repair.indexes,0);
  assert.deepEqual(repair.ranges,[`bytes=${a}-${a+b-1}`]);
  files.delete(names[0]);
  files.delete(names[2]);
  const gaps=await session();
  assert.equal(gaps.disk.restoredPages,1);
  assert.deepEqual(gaps.ranges,[`bytes=0-${a-1}`,`bytes=${a+b}-${a+b+c-1}`]);
});

test('unavailable storage, low quota and write errors do not break verified reads',async()=>{
  assert.equal(await openPageCache(null),null);
  for (const low of [true,false]) {
    const {storage,files,fail}=storageFixture('reoblivion-pages-v1');
    if (low) storage.estimate=async()=>({usage:0,quota:1024});
    else fail(1);
    const {open}=setup({pageCache:await openPageCache(storage)});
    const reader=await open();
    assert.deepEqual(await reader.readAt(file,PAGE-1,2),Uint8Array.of(97,98));
    await reader.flush();
    assert.equal(reader.stats().disk.dropped,3);
    assert.equal(reader.stats().disk.droppedBytes,reader.stats().storedBytes);
    assert.equal(reader.stats().disk.queued,0);
    assert.equal(files.size,0);
  }
});

test('pending page copies are bounded and available before OPFS commit',async()=>{
  const {storage}=storageFixture('reoblivion-pages-v1');
  const cache=await openPageCache(storage);
  const page=i=>({hash:i.toString(16).padStart(64,'0'),raw:PAGE,stored:PAGE,codec:0});
  const bytes=new Uint8Array(PAGE);
  for (let i=0;i<65;i++) cache.write(page(i),bytes.fill(i));
  assert.equal(cache.stats().queued,4*1024*1024);
  assert.equal(cache.stats().dropped,1);
  assert.equal(cache.stats().droppedBytes,PAGE);
  assert.equal((await cache.read(page(63)))[0],63);
  await cache.flush();
  assert.equal(cache.stats().written,64);
  assert.equal(cache.stats().queued,0);
  assert.equal((await (await openPageCache(storage)).read(page(63)))[0],63);
});

test('disk eviction respects byte and file limits, protects reads and ignores unrelated names',async()=>{
  for (const [count,size,outdoor] of [[2560,PAGE,false],[4096,1,false],[5120,PAGE,true],[5120,1,true]]) {
    const {storage,files}=storageFixture('reoblivion-pages-v1');
    const page=i=>({hash:i.toString(16).padStart(64,'0'),raw:size,stored:size,codec:0});
    const payload=new Uint8Array(size);
    files.set('unrelated',payload);
    for (let i=0;i<count;i++) files.set([page(i).hash,size,size,0].join('.'),payload);
    const cache=await openPageCache(storage,{outdoor});
    assert.equal(cache.stats().used,count*size);
    const active=cache.read(page(0));
    cache.write(page(count),payload);
    assert.equal((await active).length,size);
    await cache.flush();
    assert.equal(cache.stats().used,count*size);
    assert.ok(cache.has(page(0)));
    assert.ok(!cache.has(page(1)));
    assert.ok(cache.has(page(count)));
    assert.ok(files.has('unrelated'));
    assert.equal(files.size,count+1);
  }
});

test('cold startup survives a scene larger than 128 MiB and a memory LRU rollover',async()=>{
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const pageCache=await openPageCache(storage);
  const {open}=setup({cacheBytes:0,pageCache});
  const reader=await open();
  const cold=await reader.readAt(file,0,1);
  await reader.flush();
  assert.equal(files.size,2);
  // Populate the directory with same-sized entries, sharing just one
  // fixture buffer. Reopen so the directory scan includes these pages.
  const payload=new Uint8Array(PAGE);
  for (let i=0;i<2048;i++) files.set([i.toString(16).padStart(64,'0'),PAGE,PAGE,0].join('.'),payload);
  const next=setup({cacheBytes:0,pageCache:await openPageCache(storage)});
  const reopened=await next.open();
  await reopened.readAt(file,PAGE,1);
  await reopened.flush();
  assert.ok(reopened.stats().disk.used>128*1024*1024);
  assert.equal(reopened.stats().cachedBytes,0);
  const before=next.reads.length;
  assert.deepEqual(await reopened.readAt(file,0,1),cold);
  assert.equal(next.reads.length,before);
  assert.equal(reopened.stats().disk.restoredPages,1);
  assert.equal(reopened.stats().disk.restoredIndexes,2);
});

test('a transient OPFS backlog does not force an index and pack download after restart', async()=>{
  const {storage}=storageFixture('reoblivion-pages-v1');
  const root=await storage.getDirectory(),dir=await root.getDirectoryHandle('reoblivion-pages-v1');
  const get=dir.getFileHandle.bind(dir);
  let resume;
  const busy=new Promise(resolve=>{resume=resolve;});
  dir.getFileHandle=async name=>{await busy;return get(name);};
  const cache=await openPageCache(storage);
  const payload=new Uint8Array(PAGE);
  for (let i=0;i<64;i++)
    cache.write({hash:i.toString(16).padStart(64,'0'),raw:PAGE,stored:PAGE,codec:0},payload);
  const cold=setup({pageCache:cache});
  const reader=await cold.open();
  const result=await reader.readAt(file,PAGE-1,2);
  assert.deepEqual(result,Uint8Array.of(97,98));
  assert.equal(reader.stats().disk.queued,4*1024*1024);
  resume();
  await reader.flush();
  const warm=setup({pageCache:await openPageCache(storage)});
  const next=await warm.open();
  const before=warm.reads.length;
  assert.deepEqual(await next.readAt(file,PAGE-1,2),result);
  assert.deepEqual(warm.reads.slice(before),[]);
  assert.equal(reader.stats().disk.dropped,0);
  assert.equal(reader.stats().disk.written,67);
});

test('bounded retries skip evicted wire pages and never read them back from the network',async()=>{
  const {storage}=storageFixture('reoblivion-pages-v1');
  const cache=await openPageCache(storage);
  const page=i=>({hash:i.toString(16).padStart(64,'0'),raw:PAGE,stored:PAGE,codec:0});
  const bytes=new Uint8Array(PAGE);
  for (let i=0;i<64;i++) cache.write(page(i),bytes);
  let lookups=0;
  const resident=new Map([[64,bytes],[65,bytes]]);
  for (let i=64;i<193;i++) cache.write(page(i),bytes,()=>{lookups++;return resident.get(i);});
  resident.delete(64);
  assert.equal(lookups,0);
  assert.equal(cache.stats().dropped,1);
  assert.equal(cache.stats().queued,4*1024*1024);
  await cache.flush();
  assert.equal(lookups,128);
  assert.ok(!cache.has(page(64)));
  assert.ok(cache.has(page(65)));
  assert.deepEqual(cache.stats(),{queued:0,written:65,dropped:128,droppedBytes:128*PAGE,used:65*PAGE});
});

test('player worker binds versioned page IDs to the locked N0 catalog and denies raw fallback',async()=>{
  const {packedPages}=await import('../../web/play-packed.mjs');
  const {createHash}=await import('node:crypto');
  const version='1'.repeat(64),base='/asset/'+version+'/0/';
  const meta=JSON.parse(Buffer.from(fixture.blobs['catalog/'+fixture.summary.catalog+'.json'],'base64'));
  // Keep the fixture hashes while naming the test file like an audio BSA.
  const path=meta.files[0].path='Data/Oblivion - Sounds.bsa';
  const catalog=Buffer.from(JSON.stringify(meta));
  const release={catalog:createHash('sha256').update(catalog).digest('hex'),catalogBytes:catalog.length};
  const calls=[];
  const session={manifests:new Map(),transport:{
    async readManifest(url,options) {
      calls.push([url,options?.priority]);
      if (url==='/packs/catalog/'+release.catalog+'.json') return catalog;
      assert.match(url,/^\/packs\/index\//);
      return Buffer.from(fixture.blobs[url.slice(7)],'base64');
    },
    async readRange(url,start,end,total,options) {
      calls.push([url,options.priority]);
      assert.equal(options.pageGroup,meta.files[0].indexes[0]);
      assert.match(url,/^\/packs\/assets\//);
      const bytes=Buffer.from(fixture.blobs[url.slice(7)],'base64');
      assert.equal(bytes.length,total);
      return bytes.subarray(start,end);
    }
  }};
  const reader={session,stats:()=>({arrived:123}),readPage:assert.fail};
  const open=files=>packedPages(reader,version,{files,release},{decoder:()=>zstdDecompressSync,openCache:()=>null});
  const pages=open(meta.files);
  for (const args of [[base+1,PAGE,'other'],[base+256,PAGE,path],[base+'01',PAGE,path],
                      [base.replace(version,'0'.repeat(64))+'0',PAGE,path]])
    await assert.rejects(pages.readPage(...args),/invalid packed page/);
  assert.equal(calls.length,0);
  const reads=await Promise.all([0,1,2].map(i=>pages.readPage(base+i,PAGE,path)));
  assert.deepEqual(reads.map(b=>b[0]),[97,98,99]);
  assert.equal(calls.length,5);
  assert.ok(calls.slice(1).every(([,p])=>p==='blocking'));
  structuredClone(reads[0],{transfer:[reads[0].buffer]});
  assert.equal((await pages.readPage(base+0,PAGE,path))[0],97);
  assert.equal(calls.length,5);
  assert.equal(pages.stats().arrived,123);
  assert.equal(pages.stats().packed.inFlight,0);
  await pages.flushPages();
  for (const change of [{sha256:'a'.repeat(64)},{bytes:PAGE+123},{fatTime:42}])
    await assert.rejects(open([{...meta.files[0],...change}]).readPage(base+0,PAGE,path),/file identity/);
});
