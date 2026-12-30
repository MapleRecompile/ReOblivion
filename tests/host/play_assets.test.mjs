import test from 'node:test';
import assert from 'node:assert/strict';
import {assets} from '../../web/play-assets.mjs';

const files=[{path:'Data/test.bsa',bytes:2*65536+3}];
const path=files[0].path;
const response=n=>new Response(new Uint8Array(n===2?3:65536).fill(n));

test('local play fetches only touched pages, coalesces readers and copies out across EOF page',async()=>{
  const reads=[];
  const src=assets(files,async url=>{
    reads.push(url);
    return response(Number(url.split('/').at(-1)));
  },2);
  const [a,b]=await Promise.all([src.readAt(path,131071,4),src.readAt(path,65536,1)]);
  assert.deepEqual([...a],[1,2,2,2]);
  b.fill(3);
  assert.deepEqual([...await src.readAt(path,65536,1)],[1]);
  assert.deepEqual(reads,['/asset/0/1','/asset/0/2']);
  assert.equal(src.receivedBytes(),65539);
  assert.deepEqual(src.stats(),{received:65539,hits:2,pages:2});
  await src.readAt(path,0,1);
  await src.readAt(path,65536,1);
  await src.readAt(path,131072,1);
  assert.deepEqual(reads.slice(2),['/asset/0/0','/asset/0/2']);
});

test('local play rejects bad ranges before fetch and does not cache failed pages',async()=>{
  let count=0;
  const src=assets(files,async()=>++count===1?new Response(null,{status:500}):
    count===2?new Response(new Uint8Array(3)):response(0));
  for (const args of [[path,0,-1],[path,0.5,1],[path,131075,1],['missing',0,1]])
    await assert.rejects(src.readAt(...args),/invalid asset range/);
  assert.equal(count,0);
  await assert.rejects(src.readAt(path,0,1),/HTTP 500/);
  await assert.rejects(src.readAt(path,0,1),/short page/);
  assert.equal((await src.readAt(path,0,1)).length,1);
  assert.equal(count,3);
  assert.deepEqual(src.stats(),{received:65536,hits:0,pages:1});
});

test('play pages are isolated by mount version and keep legacy requests unversioned',async()=>{
  const reads=[];
  const read=async url=>{reads.push(url);return response(0);};
  const a='a'.repeat(64),b='b'.repeat(64);
  for (const version of [undefined,a,b]) await assets(files,read,2,version).readAt(path,0,4);
  assert.deepEqual(reads,['/asset/0/0','/asset/'+a+'/0/0','/asset/'+b+'/0/0']);
  for (const bad of [null,{},'../',a+'/0',a.slice(1)]) assert.throws(()=>assets(files,read,2,bad),/version/);
});

test('synchronous range probes require every page and leave incomplete LRU entries alone',async()=>{
  let resume;
  const wait=new Promise(ok=>{resume=ok;});
  const src=assets(files,async url=>{
    const index=Number(url.split('/').at(-1));
    if (index===1) await wait;
    return response(index);
  },2);
  assert.throws(()=>src.readCachedAt(path,131072,4),/invalid asset range/);
  await src.readAt(path,0,1);
  const pending=src.readAt(path,65536,1);
  assert.equal(src.readCachedAt(path,65535,2),undefined);
  assert.equal(src.stats().hits,0);
  await src.readAt(path,131072,1);
  resume();
  await pending;
  assert.equal(src.readCachedAt(path,0,1),undefined);
  const out=src.readCachedAt(path,131071,4);
  assert.deepEqual([...out],[1,2,2,2]);
  out.fill(99);
  assert.deepEqual([...src.readCachedAt(path,131071,4)],[1,2,2,2]);
  assert.deepEqual(src.stats(),{received:131075,hits:4,pages:2,resident:{reads:2,bytes:8}});
});

test('a resolved but evicted promise stays evicted and three-page copies stop at the requested byte',async()=>{
  let resume;
  const wait=new Promise(ok=>{resume=ok;});
  const src=assets(files,async url=>{
    const i=Number(url.split('/').at(-1));
    if (i===0) await wait;
    return response(i);
  },1);
  const first=src.readAt(path,0,1);
  await src.readAt(path,65536,1);
  resume();
  await first;
  assert.equal(src.readCachedAt(path,0,1),undefined);
  assert.deepEqual([...src.readCachedAt(path,65536,1)],[1]);
  const bulk=assets(files,async url=>response(Number(url.split('/').at(-1))),3);
  const expected=await bulk.readAt(path,1,131072);
  assert.deepEqual(bulk.readCachedAt(path,1,131072),expected);
  assert.equal(bulk.readCachedAt(path,0,131073),undefined);
  assert.equal(bulk.stats().hits,3);
});

for (const windowPages of [1,3]) test('a range cannot evict its own later hits, window '+windowPages,async()=>{
  const page=65536,reads=[];
  const source=assets([{path,bytes:4*page}],null,3,undefined,{
    windowPages,stats:()=>({}),
    async readPage(url,n) {
      const i=Number(url.split('/').at(-1));
      reads.push(i);
      return new Uint8Array(n).fill(i);
    }
  });
  // The two pages we need next are also the oldest in the full LRU.
  for (const i of [1,2,3]) await source.readAt(path,i*page,1);
  const bytes=await source.readAt(path,1,2*page);
  assert.deepEqual([bytes[0],bytes[page-1],bytes.at(-1)],[0,1,2]);
  assert.deepEqual(reads,[1,2,3,0]);
  const {hits,received,pages,readWindow}=source.stats();
  assert.deepEqual([hits,received,pages],[2,4*page,3]);
  if (windowPages===3) assert.deepEqual(readWindow,{width:3,batches:1,overlapped:0});
  bytes.fill(99);
  assert.equal(source.readCachedAt(path,3*page,1),undefined);
  await source.readAt(path,3*page,1);
  assert.equal(source.readCachedAt(path,0,1),undefined);
  assert.deepEqual([...source.readCachedAt(path,2*page-1,2)],[1,2]);
});

test('a serial read keeps its resolved tail across another read without scheduling it early',async()=>{
  const reads=[],gate=Promise.withResolvers();
  const source=assets(files,async url=>{
    const i=Number(url.split('/').at(-1));
    reads.push(i);
    if (i===0) await gate.promise;
    return response(i);
  },2);
  await source.readAt(path,65536,1);
  const first=source.readAt(path,65535,2);
  await source.readAt(path,131072,1);
  assert.equal(source.readCachedAt(path,65536,1),undefined);
  gate.resolve();
  assert.deepEqual([...await first],[0,1]);
  assert.deepEqual(reads,[1,0,2]);
  assert.equal(source.stats().hits,1);
});

for (const failure of [false,true]) test('serial tail settles while evicted, failure '+failure,async()=>{
  const head=Promise.withResolvers(),tail=Promise.withResolvers(),reads=[];
  const src=assets(files,async url=>{
    const i=Number(url.split('/').at(-1));
    reads.push(i);
    if (i===0) await head.promise;
    if (i===1 && reads.length===1) {
      await tail.promise;
      if (failure) return new Response(null,{status:503});
    }
    return response(i);
  },1);
  const earlier=src.readAt(path,65536,1);
  const range=src.readAt(path,65535,2);
  assert.deepEqual(reads,[1,0]);
  tail.resolve();
  if (failure) await assert.rejects(earlier,/HTTP 503/);
  else assert.deepEqual([...await earlier],[1]);
  assert.equal(src.readCachedAt(path,65536,1),undefined);
  head.resolve();
  assert.deepEqual([...await range],[0,1]);
  assert.deepEqual(reads,failure?[1,0,1]:[1,0]);
  assert.deepEqual(src.stats(),{received:131072,hits:failure?0:1,pages:1});
  assert.deepEqual([...src.readCachedAt(path,65536,1)],[1]);
});

for (const windowPages of [1,3]) test('warm sound reads settle without extra page turns, window '+windowPages,async()=>{
  const path='Data/Oblivion - Sounds.bsa',page=65536,reads=[];
  const source=assets([{path,bytes:3*page}],null,3,undefined,{
    windowPages,stats:()=>({}),
    async readPage(url,n) {
      const i=Number(url.split('/').at(-1));
      reads.push(i);
      return new Uint8Array(n).fill(i);
    }
  });
  const expected=await source.readAt(path,1,2*page);
  let warm;
  const read=source.readAt(path,1,2*page).then(data=>{warm=data;});
  assert.equal(warm,undefined);
  await Promise.resolve();
  assert.deepEqual(warm,expected);
  await read;
  warm.fill(99);
  assert.deepEqual(await source.readAt(path,1,2*page),expected);
  assert.deepEqual(reads,[0,1,2]);
  assert.equal(source.stats().hits,6);
  assert.equal(source.receivedBytes(),3*page);
});

for (const Type of [Uint8Array,Buffer,class Alias extends Uint8Array {
  slice(start,end) {return this.subarray(start,end);}
}]) test('single-page resident copies and LRU order for '+Type.name,async()=>{
  const page=65536,reads=[];
  const source=assets(files,null,2,undefined,{
    windowPages:3,stats:()=>({}),
    async readPage(url,n) {
      const i=Number(url.split('/').at(-1));
      reads.push(i);
      const bytes=new Type(new ArrayBuffer(n+8),4,n);
      bytes.fill(29);
      bytes[n-1]=73;
      return bytes;
    }
  });
  await source.readAt(path,0,2*page);
  const out=source.readCachedAt(path,page-2,2);
  assert.equal(out.constructor,Uint8Array);
  assert.deepEqual([...out],[29,73]);
  out.fill(0);
  await source.readAt(path,2*page,3);
  assert.equal(source.readCachedAt(path,page,1),undefined);
  assert.deepEqual([...source.readCachedAt(path,page-2,2)],[29,73]);
  assert.deepEqual([...source.readCachedAt(path,2*page,3)],[29,29,73]);
  assert.deepEqual(source.readCachedAt(path,2*page+3,0),new Uint8Array());
  assert.throws(()=>source.readCachedAt(path,2*page+2,2),/invalid asset range/);
  assert.deepEqual(reads,[0,1,2]);
  assert.deepEqual(source.stats().resident,{reads:3,bytes:7});
  assert.equal(source.stats().hits,3);
  assert.equal(source.stats().readWindow.batches,1);
});

test('a failed resident copy does not count a hit or promote a detached page',async()=>{
  const pages=[];
  const source=assets(files,null,2,undefined,{
    windowPages:3,stats:()=>({}),
    async readPage(url,n) {
      const page=new Uint8Array(n);
      pages.push(page);
      return page;
    }
  });
  await source.readAt(path,0,131072);
  structuredClone(pages[0],{transfer:[pages[0].buffer]});
  assert.throws(()=>source.readCachedAt(path,0,4),TypeError);
  assert.equal(source.stats().hits,0);
  assert.equal(source.stats().resident,undefined);
  await source.readAt(path,131072,3);
  assert.equal(source.readCachedAt(path,0,4),undefined);
  assert.equal(source.readCachedAt(path,65536,4).length,4);
});

test('a shorter window releases only its own share of the common pages',async()=>{
  const page=65536,reads=[],middle=Promise.withResolvers(),tail=Promise.withResolvers();
  const src=assets(files,null,1,undefined,{
    windowPages:3,stats:()=>({}),
    async readPage(url,n) {
      const i=Number(url.at(-1));
      reads.push(i);
      if (i===1) await middle.promise;
      if (i===2) await tail.promise;
      return new Uint8Array(n).fill(i+1);
    }
  });
  await src.readAt(path,0,1);
  const long=src.readAt(path,1,2*page),short=src.readAt(path,page-1,2);
  middle.resolve();
  assert.deepEqual([...await short],[1,2]);
  assert.equal(src.readCachedAt(path,0,1),undefined);
  assert.deepEqual([...await src.readAt(path,0,1)],[1]);
  tail.resolve();
  assert.equal((await long).at(-1),3);
  assert.deepEqual(reads,[0,1,2]);
  await src.readAt(path,page,1);
  assert.deepEqual(reads,[0,1,2,1]);
});

test('the default LRU can evict a finished BSA page while a sibling waits across unrelated files',async()=>{
  const page=65536,third=Promise.withResolvers(),archiveReads=[];
  // Use real default capacity with small unrelated files, avoiding a 128 MiB fixture.
  const small=Array.from({length:2048},(_,i)=>({path:'Data/Textures/'+i+'.dds',bytes:1}));
  const archive={path:'Data/Oblivion - Sounds.bsa',bytes:3*page};
  const src=assets([archive,...small],null,undefined,undefined,{
    windowPages:3,stats:()=>({}),
    async readPage(url,bytes,name) {
      if (name!==archive.path) return Uint8Array.of(41);
      const index=Number(url.split('/').at(-1));
      archiveReads.push(index);
      if (index===2) await third.promise;
      return new Uint8Array(bytes).fill(index+7);
    }
  });
  const pending=src.readAt(archive.path,1,2*page);
  for (const file of small) await src.readAt(file.path,0,1);
  assert.equal(src.stats().pages,2048);
  assert.equal(src.readCachedAt(archive.path,0,1),undefined);
  const copy=await src.readAt(archive.path,page-1,2);
  assert.deepEqual([...copy],[7,8]);
  copy.fill(0);
  assert.equal(src.receivedBytes(),2*page+small.length);
  third.resolve();
  const original=await pending;
  assert.deepEqual([original[0],original[page-1],original.at(-1)],[7,8,9]);
  assert.deepEqual(archiveReads,[0,1,2]);
  assert.equal(src.receivedBytes(),3*page+small.length);
  assert.equal(src.stats().pages,2048);
  // Completing the slow response must not resurrect the evicted third page.
  assert.equal(src.readCachedAt(archive.path,2*page,1),undefined);
  assert.deepEqual([...await src.readAt(archive.path,2*page,1)],[9]);
  assert.deepEqual(archiveReads,[0,1,2,2]);
});

test('whole interior and EOF pages copy directly without retaining a cache view',async()=>{
  let slices=0;
  const src=assets(files,null,3,undefined,{windowPages:3,stats:()=>({}),
    async readPage(url,n) {
      const bytes=new Uint8Array(n+8).subarray(4,4+n);
      bytes.fill(1+Number(url.split('/').at(-1)));
      bytes.subarray=function(...args) {
        slices++;
        return Uint8Array.prototype.subarray.apply(this,args);
      };
      return bytes;
    }
  });
  const all=await src.readAt(path,0,files[0].bytes);
  assert.deepEqual([all[0],all[65536],all.at(-1)],[1,2,3]);
  assert.equal(slices,0);
  structuredClone(all,{transfer:[all.buffer]});
  const tail=src.readCachedAt(path,65535,65540);
  assert.deepEqual([tail[0],tail[1],tail.at(-1)],[1,2,3]);
  assert.equal(slices,1);
  tail.fill(0);
  assert.equal((await src.readAt(path,65536,65536))[0],2);
  assert.equal(slices,1);
});
