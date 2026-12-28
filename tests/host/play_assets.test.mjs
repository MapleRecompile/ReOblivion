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
