import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {execFileSync} from 'node:child_process';
import {mkdtemp,readFile,rm} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {zstdDecompressSync} from 'node:zlib';
import {playPacks} from '../../tools/play_packs.mjs';
import {openAssets} from '../../web/r2/assets.mjs';
import {openPageCache} from '../../web/r2/page_cache.mjs';
import {storageFixture} from './fixtures/storage.mjs';

const make=String.raw`
from pathlib import Path
import json, sys
from random import Random
from tools.image.inventory import collect
from tools.image.source import open_source
from tools.pack import assets

def samples(length, step, seed=34):
    r = Random(seed)
    lanes = [1, 65534][:step]
    data = bytearray([221])
    for i in range((length-1)//2):
        lanes[i%step] = (lanes[i%step]+r.randrange(-8, 9)) % 65536
        data.extend(lanes[i%step].to_bytes(2,'little'))
    if len(data) < length:
        data.append(133)
    return data

root=Path(sys.argv[1])
(root/'Data').mkdir()
(root/'Oblivion.exe').write_bytes(b'MZ')
(root/'Data/Oblivion - Sounds.bsa').write_bytes(
    b''.join(samples(65536,2,i) for i in range(34,43)) if sys.argv[2]=='nine'
    else samples(65536,1)+samples(65536,2)+samples(1983,1))
with open_source(root,image=False) as source:
    lock=dict(files=collect(source))
    report=assets.run(source,lock,root/'out',delta=True,compact=sys.argv[2]=='compact')
    files=[f for f in lock['files'].values() if f['role']=='playerAssets']
    print(json.dumps(dict(files=files,release=report)))
`;

async function fixture(t,mode='mixed') {
  const dir=await mkdtemp(join(tmpdir(),'sound-pages-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const {files,release}=JSON.parse(execFileSync('python3',['-B','-c',make,dir,mode],{
    cwd:new URL('../../',import.meta.url),encoding:'utf8'}));
  assert.deepEqual(release.codecs,mode==='nine'?{delta2:9}:{delta1:2,delta2:1});
  return {dir:join(dir,'out'),files,release,raw:await readFile(join(dir,files[0].path))};
}

// Use the real local range endpoint without real-time pacing. This checks
// the decoder and cache, not the transport's timing.
async function reader({dir,files,release},extra={}) {
  const {packed,read}=await playPacks(dir,files,release);
  const seen=[];
  const transport={
    async readManifest(path) {return (await read(path)).bytes;},
    async readRange(path,start,end) {
      const result=await read(path,'bytes='+start+'-'+(end-1));
      assert.equal(result.bytes.length,end-start);
      seen.push(result.bytes.length);
      return result.bytes;
    }
  };
  const mount=await openAssets({...packed,base:'/packs',decodeZstd:zstdDecompressSync,
    session:{transport,manifests:new Map()},...extra});
  return {mount,seen};
}

test('Python sound pack decodes out of order across predictors, odd tail and OPFS restart',async t=>{
  const f=await fixture(t),{path,bytes}=f.files[0];
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  for (const warm of [false,true]) {
    const {mount,seen}=await reader(f,{pageCache:await openPageCache(storage)});
    for (const [pos,n] of [[bytes-17,17],[65534,10],[0,bytes]]) {
      const got=await mount.readAt(path,pos,n);
      assert.deepEqual(got,new Uint8Array(f.raw.subarray(pos,pos+n)));
      got.fill(0);
    }
    await mount.flush();
    assert.equal(seen.reduce((a,b)=>a+b,0),warm?0:f.release.assets.bytes);
    assert.equal(mount.stats().disk.restoredPages,warm?3:0);
    assert.equal(files.size,4);
  }
});

test('frame 1120 restores nine independent stereo pages with wrapping predictors',async t=>{
  const f=await fixture(t,'nine');
  const {mount,seen}=await reader(f);
  // Same six reads as sound_deadline.mjs, rebased to the first touched page.
  let pos=2259269-34*65536;
  for (const n of [131072,131072,131072,131072,11776,512]) {
    const got=await mount.readAt(f.files[0].path,pos,n,{priority:'blocking'});
    assert.deepEqual(got,new Uint8Array(f.raw.subarray(pos,pos+n)));
    pos+=n;
  }
  assert.equal(seen.reduce((a,b)=>a+b,0),f.release.assets.bytes);
});

test('sound packs reject wrong schema, count, truncated or corrupted decoder output',async t=>{
  const f=await fixture(t);
  for (const change of [{schema:1},{codecs:{delta1:1,delta2:2}}])
    await assert.rejects(reader({...f,release:{...f.release,...change}}),/invalid N0/);
  for (const decodeZstd of [()=>new Uint8Array(0),()=>new Uint8Array(65536)]) {
    const {mount}=await reader(f,{decodeZstd});
    await assert.rejects(mount.readAt(f.files[0].path,0,1),/length mismatch/);
    assert.equal(mount.stats().cachedBytes,3*82);
  }
});

test('compact planes retain the same decoder and page boundaries',async t=>{
  const plain=await fixture(t),compact=await fixture(t,'compact');
  assert.ok(compact.release.assets.bytes < plain.release.assets.bytes);
  assert.deepEqual(compact.raw,plain.raw);
  const {mount}=await reader(compact);
  const {path,bytes}=compact.files[0];
  for (const [pos,n] of [[65530,12],[2*65536,bytes-2*65536],[0,bytes]])
    assert.deepEqual(await mount.readAt(path,pos,n),new Uint8Array(plain.raw.subarray(pos,pos+n)));
});

for (const [manifest,dir] of [['packs-sound',process.env.REOBLIVION_DELTA_PACKS],
                              ['packs-sound-compact',process.env.REOBLIVION_COMPACT_PACKS],
                              ['packs-sound-rice',process.env.REOBLIVION_RICE_PACKS]])
test(manifest+' locked scene archive streams through Node and the browser decoder', {
  skip:!dir
}, async()=>{
  const profile='tes4-1.0.228-cb6aa2fb';
  const load=async name=>JSON.parse(await readFile(new URL('../../'+name,import.meta.url)));
  const release=await load('reports/'+profile+'/'+manifest+'.json');
  const files=Object.values((await load('profiles/'+profile+'/inputs.lock.json')).files)
    .filter(f=>f.role==='playerAssets');
  const {mount}=await reader({files,release,dir});
  const {path,bytes,sha256}=files.find(f=>f.path==='Data/Oblivion - Sounds.bsa');
  const digest=createHash('sha256');
  for (let pos=0;pos<bytes;pos+=1048576)
    digest.update(await mount.readAt(path,pos,Math.min(bytes-pos,1048576)));
  assert.equal(digest.digest('hex'),sha256);
});

test('a stale eviction candidate cannot disable persistence of a whole sound pack',async t=>{
  const f=await fixture(t),{path,bytes}=f.files[0];
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const dir=await (await storage.getDirectory()).getDirectoryHandle('reoblivion-pages-v1');
  const stale=i=>i.toString(16).padStart(64,'0')+'.65536.1.2';
  for (let i=0;i<5120;i++) files.set(stale(i),Uint8Array.of(0));
  const cache=await openPageCache(storage,{outdoor:true});
  // Another session already evicted the first entry after our scan.
  files.delete(stale(0));
  dir.removeEntry=async name=>{
    if (!files.delete(name)) throw new DOMException('already removed','NotFoundError');
  };
  const cold=await reader(f,{pageCache:cache,cacheBytes:0});
  assert.deepEqual(await cold.mount.readAt(path,0,bytes),new Uint8Array(f.raw));
  await cold.mount.flush();
  assert.equal(cache.stats().written,4);
  assert.equal(cache.stats().dropped,0);
  assert.equal(files.size,5120);
  assert.equal(cache.stats().used,[...files.values()].reduce((n,v)=>n+v.length,0));
  const warm=await reader(f,{pageCache:await openPageCache(storage,{outdoor:true})});
  assert.deepEqual(await warm.mount.readAt(path,0,bytes),new Uint8Array(f.raw));
  assert.deepEqual(warm.seen,[]);
  const {disk}=warm.mount.stats();
  assert.equal(disk.restoredBytes,f.release.assets.bytes);
  assert.equal(disk.restoredPages,3);
  assert.equal(disk.restoredIndexes,1);
});

test('a pending delta page owns its bytes independently of a merged range and reader',async()=>{
  const {storage}=storageFixture('reoblivion-pages-v1');
  const cache=await openPageCache(storage);
  const page={hash:'b'.repeat(64),raw:65536,stored:100,codec:3};
  const merged=Buffer.alloc(131072,27);
  cache.write(page,merged.subarray(65536,65536+page.stored));
  merged.fill(12);
  const pending=await cache.read(page);
  assert.equal(pending.buffer.byteLength,page.stored);
  assert.equal(pending[0],27);
  pending.fill(0);
  await cache.flush();
  assert.deepEqual(await (await openPageCache(storage)).read(page),new Uint8Array(100).fill(27));
});

test('an eviction permission error keeps the old budget and does not admit more pages',async()=>{
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const dir=await (await storage.getDirectory()).getDirectoryHandle('reoblivion-pages-v1');
  const payload=Uint8Array.of(0);
  for (let i=0;i<4096;i++) files.set(i.toString(16).padStart(64,'0')+'.65536.1.3',payload);
  const cache=await openPageCache(storage);
  let attempts=0;
  dir.removeEntry=async()=>{
    attempts++;
    throw new DOMException('denied','NotAllowedError');
  };
  for (const digit of ['a','b'])
    cache.write({hash:digit.repeat(64),raw:65536,stored:1,codec:3},payload);
  await cache.flush();
  assert.equal(attempts,1);
  assert.equal(files.size,4096);
  assert.deepEqual(cache.stats(),{written:0,dropped:2,droppedBytes:2,queued:0,used:4096});
});

test('upgrading sound compression reuses verified pages and repairs only a damaged range',async t=>{
  const old=await fixture(t),next=await fixture(t,'compact');
  const {path,bytes}=old.files[0];
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const open=async f=>reader(f,{pageCache:await openPageCache(storage),cacheBytes:0});
  const cold=await open(old);
  await cold.mount.readAt(path,0,bytes);
  await cold.mount.flush();
  const warm=await open(next);
  assert.deepEqual(await warm.mount.readAt(path,0,bytes),new Uint8Array(old.raw));
  assert.deepEqual(warm.seen,[]);
  assert.equal(warm.mount.stats().disk.restoredBytes,old.release.assets.bytes);
  await warm.mount.flush();

  // Use valid compressed content under an incorrect digest, not only a
  // truncated file. The original index and other pages must remain usable.
  const mono=[...files.keys()].find(name=>name.endsWith('.2') && name.includes('.65536.'));
  const other=[...files.keys()].find(name=>name.endsWith('.3'));
  const invalid=files.get(other);
  files.delete(mono);
  files.set(mono.split('.').slice(0,2).join('.')+'.'+invalid.length+'.2',invalid);
  const repair=await open(next);
  assert.deepEqual(await repair.mount.readAt(path,0,bytes),new Uint8Array(old.raw));
  await repair.mount.flush();
  const first=await reader(next);
  await first.mount.readAt(path,0,1);
  assert.deepEqual(repair.seen,first.seen);
  assert.equal(repair.seen.length,1);
  assert.equal(repair.mount.stats().disk.restoredPages,2);
  const recovered=await open(next);
  assert.deepEqual(await recovered.mount.readAt(path,0,bytes),new Uint8Array(old.raw));
  assert.deepEqual(recovered.seen,[]);
});

test('a damaged first sound candidate does not hide a verified second encoding',async t=>{
  const old=await fixture(t),next=await fixture(t,'compact');
  const {path}=old.files[0];
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const cold=await reader(old,{pageCache:await openPageCache(storage)});
  await cold.mount.readAt(path,0,1);
  await cold.mount.flush();
  const mono=[...files.keys()].find(name=>name.endsWith('.2'));
  const [hash,,stored]=mono.split('.');
  const current=await reader(next);
  await current.mount.readAt(path,0,1);
  const [exact]=current.seen;
  assert.notEqual(exact,+stored);

  for (const size of [exact,1]) {
    const broken=hash+'.65536.'+size+'.2';
    files.set(broken,new Uint8Array(size));
    const warm=await reader(next,{pageCache:await openPageCache(storage)});
    const [a,b]=await Promise.all([warm.mount.readAt(path,0,65536),warm.mount.readAt(path,0,1)]);
    assert.deepEqual(a,new Uint8Array(old.raw.subarray(0,65536)));
    assert.equal(b[0],a[0]);
    assert.deepEqual(warm.seen,[]);
    assert.equal(warm.mount.stats().disk.restoredPages,1);
    assert.equal(warm.mount.stats().disk.restoredBytes,+stored);
    await warm.mount.flush();
    files.delete(broken);
  }
  // With both candidates damaged, repair exactly the current catalog range.
  for (const size of [1,exact]) files.set(hash+'.65536.'+size+'.2',new Uint8Array(size));
  const repair=await reader(next,{pageCache:await openPageCache(storage)});
  assert.equal((await repair.mount.readAt(path,0,1))[0],old.raw[0]);
  await repair.mount.flush();
  assert.deepEqual(repair.seen,[exact]);
  assert.equal(repair.mount.stats().disk.restoredPages,0);
});

test('only match compressed variants with the same raw length, hash and delta stride',async()=>{
  const {storage,files}=storageFixture('reoblivion-pages-v1');
  const page={hash:'c'.repeat(64),raw:65536,codec:2,stored:22000};
  files.set(page.hash+'.65536.23000.2',new Uint8Array(23000));
  const cache=await openPageCache(storage);
  assert.equal(cache.has(page),false);
  assert.equal(cache.soundLength(page),23000);
  for (const change of [{codec:0},{codec:1},{codec:3},{raw:65535},{hash:'a'.repeat(64)}])
    assert.equal(cache.soundLength({...page,...change}),undefined);
});
