import test from 'node:test';
import assert from 'node:assert/strict';
import {playerPageCache} from '../../web/play-page-cache.mjs';
import {pacedReader} from '../../web/play-pacing.mjs';
import {pageMessages} from '../../web/page-worker.mjs';

const version='c'.repeat(64),other='d'.repeat(64),page=65536;
const url=(i,v=version)=>'/asset/'+v+'/2/'+i;
const estimate=()=>({quota:2**30,usage:0});

function fixture() {
  const rows=new Map();
  const store={
    async get(key) {return structuredClone(rows.get(key));},
    async put(row) {rows.set(row.key,structuredClone(row));return false;}
  };
  const options={open:()=>store,estimate};
  const cache=(v=version,opts)=>playerPageCache(v,{...options,...opts});
  return {rows,store,options,cache};
}

test('versioned worker pages survive restart and transfer without sharing an owned writer buffer',async()=>{
  const {rows,options}=fixture();
  const requests=[];
  function launch(v) {
    const received=[];
    const send=(data,transfer)=>received.push(structuredClone(data,{transfer}));
    const handler=pageMessages(send,async path=>{
      requests.push(path);
      return new Response(new Uint8Array(16).fill(requests.length));
    },{disk:options});
    return async data=>{
      await handler({data});
      return received.at(-1);
    };
  }
  for (const [v,value,misses] of [[version,1,1],[version,1,0],[other,2,1]]) {
    const receive=launch(v);
    await receive({init:true,profile:'fast',version:v,engine:true});
    const item=await receive({id:1,url:url(0,v),bytes:16,path:'Data/Test.bsa'});
    assert.equal(item.page[0],value);
    item.page.fill(0);
    const {pace}=await receive({id:-1});
    assert.equal(pace.requested,16*misses);
    assert.equal(pace.disk.queued,0);
    assert.equal(pace.disk.bytes,16*(1-misses));
    assert.equal(pace.disk.written,misses);
  }
  assert.equal(requests.length,2);
  assert.equal(rows.size,2);
});

test('HTTP cache wins, invalid page or misplaced payload re-enters the original rate limiter once',async()=>{
  const {cache,rows}=fixture();
  let http=true,network=0;
  function reader() {
    return pacedReader(async(path,init)=>{
      const local=init.cache==='only-if-cached';
      if (local && !http) return new Response(null,{status:504});
      if (!local) network++;
      return new Response(new Uint8Array(16).fill(local?9:network),{headers:{'Content-Length':'16'}});
    },version,{probeCache:true,pageCache:cache()});
  }
  const read=(r,i)=>r.readPage(url(i),16,'Data/Music/Test.mp3');
  const warm=reader();
  assert.equal((await read(warm,1))[0],9);
  assert.equal(warm.stats().cachedBytes,16);
  assert.equal(network,0);
  http=false;
  const cold=reader();
  await Promise.all([read(cold,1),read(cold,2)]);
  await cold.flushPages();
  assert.equal(rows.size,2);
  const [key1,key2]=[1,2].map(i=>url(i).slice(7));
  const misplaced=structuredClone(rows.get(key2));
  misplaced.key=key1;
  rows.set(key1,misplaced);
  const repair=reader();
  await read(repair,1);
  await read(repair,2);
  await repair.flushPages();
  assert.equal(repair.stats().disk.invalid,1);
  assert.equal(repair.stats().disk.hits,1);
  assert.equal(repair.stats().requests,1);
  assert.equal(network,3);
  rows.get(key1).bytes[3]^=1;
  const damaged=reader();
  await read(damaged,1);
  await damaged.flushPages();
  assert.equal(damaged.stats().disk.invalid,1);
  assert.equal(network,4);
  http=true;
  const preferred=reader();
  assert.equal((await read(preferred,1))[0],9);
  assert.equal(preferred.stats().cachedBytes,16);
  assert.equal(network,4);
});

test('quota failure, unavailable storage, clearing and a blocked background writer leave page reads usable',async()=>{
  const {cache,store,rows}=fixture();
  const pending=Promise.withResolvers(),put=store.put;
  store.put=async row=>{await pending.promise;return put(row);};
  const writer=cache();
  const data=new Uint8Array(page).fill(42);
  for (let i=0;i<65;i++) writer.write(url(i),data);
  assert.equal(writer.stats().queued,4*1024*1024);
  assert.equal(writer.stats().dropped,1);
  const waiting=await writer.read(url(0),page);
  assert.equal(waiting[0],42);
  structuredClone(waiting,{transfer:[waiting.buffer]});
  pending.resolve();
  await writer.flush();
  assert.equal(rows.size,64);
  assert.equal(writer.stats().queued,0);
  assert.equal((await cache().read(url(0),page))[0],42);
  const low=cache(version,{estimate:()=>({quota:64*1024*1024,usage:15})});
  low.write(url(90),data);
  await low.flush();
  assert.equal(low.stats().dropped,1);
  assert.equal((await low.read(url(0),page))[0],42);
  store.put=async()=>{throw Error('quota');};
  const refused=cache();
  refused.write(url(91),data);
  await refused.flush();
  assert.equal(refused.stats().dropped,1);
  assert.equal((await refused.read(url(0),page))[0],42);
  rows.clear();
  assert.equal(await refused.read(url(0),page),undefined);
  const missing=cache(version,{open:()=>{throw Error('disabled');}});
  assert.equal(await missing.read(url(0),page),undefined);
  assert.equal(missing.stats().available,false);
  assert.equal(playerPageCache(undefined),undefined);
});

test('audio can bypass stalled persistent reads and still pays for every network byte',async()=>{
  const {store,cache}=fixture();
  store.get=()=>new Promise(()=>{});
  const reader=pacedReader(async()=>new Response(Uint8Array.of(7)),version,{pageCache:cache()});
  assert.deepEqual(await reader.readPage(url(7),1,'Data/Oblivion - Sounds.bsa'),Uint8Array.of(7));
  assert.equal(reader.stats().requested,1);
  await reader.flushPages();
});

// Simulate the IndexedDB requests exercised when the slot table is full.
// Only keys are requested for eviction; never load the old page bodies.
test('admission replaces one obsolete version first, then the oldest page, with no admission on overwrite',async t=>{
  const stale=url(0,'a'.repeat(64)).slice(7),newer=url(0,other).slice(7);
  const names=new Set([stale,newer,url(5).slice(7)]);
  const evictions=[];
  function req(result) {
    const q={result};
    queueMicrotask(()=>q.onsuccess());
    return q;
  }
  const db={
    transaction(stores,mode) {
      assert.deepEqual(stores,['pages','usage']);
      assert.equal(mode,'readwrite');
      const pages={
        getKey(key) {
          if (typeof key==='string') return req(names.has(key)?key:undefined);
          return req([...names].find(key));
        },
        index(index) {
          assert.equal(index,'age');
          return {openKeyCursor:()=>req({primaryKey:names.values().next().value})};
        },
        delete(key) {evictions.push(key);names.delete(key);},
        put(record) {names.add(record.key);}
      };
      const tx={objectStore:name=>name==='pages'?pages:{get:()=>req(5120)}};
      setImmediate(()=>tx.oncomplete());
      return tx;
    }
  };
  for (const [name,value] of Object.entries({
    indexedDB:{open:()=>req(db)},
    IDBKeyRange:{upperBound:end=>key=>key<end,lowerBound:start=>key=>key>=start}
  })) {
    const saved=Object.getOwnPropertyDescriptor(globalThis,name);
    Object.defineProperty(globalThis,name,{value,configurable:true});
    t.after(()=>{if (saved) Object.defineProperty(globalThis,name,saved);else delete globalThis[name];});
  }
  const cache=playerPageCache(version,{estimate});
  for (const i of [6,7,8,8]) {
    cache.write(url(i),Uint8Array.of(i));
    await cache.flush();
  }
  assert.deepEqual(evictions,[stale,newer,url(5).slice(7)]);
  assert.equal(names.size,3);
  assert.equal(cache.stats().written,4);
  assert.equal(cache.stats().evicted,3);
});

test('explicit writer drain shares one reply, remains separate from page counters and rejects on close',async()=>{
  const {workerAssets}=await import('../../web/worker-assets.mjs');
  const sent=[],port={postMessage:m=>sent.push(m),terminate(){}};
  const source=workerAssets([],version,'balanced',3,()=>port,3,true);
  const a=source.flushPages(),b=source.flushPages();
  assert.equal(a,b);
  assert.equal(sent.length,2);
  const disk={written:3,queued:0};
  port.onmessage({data:{id:-1,pace:{disk}}});
  assert.deepEqual(await a,disk);
  assert.equal(source.stats().ioWorker.requests,0);
  const c=source.flushPages();
  port.onmessage({data:{id:-1,error:'unavailable'}});
  await assert.rejects(c,/unavailable/);
  const d=source.flushPages();
  source.close();
  await assert.rejects(d,/closed/);
});

test('audio overlaps local cache probes, waits for HTTP and charges exactly one source',async()=>{
  const {cache,store,rows}=fixture(),disk=cache();
  const get=store.get,lookups=[];
  store.get=key=>{lookups.push(key);return get(key);};
  const wait=new Map(),network=[];
  const reader=pacedReader(async(path,init)=>{
    if (init.cache==='only-if-cached') return wait.get(path)?.promise??new Response(null,{status:504});
    network.push(path);
    return new Response(Uint8Array.of(7));
  },version,{profile:'balanced-audio',probeCache:true,pageCache:Promise.resolve(disk)});
  const read=(i,path='Data/Music/Test.mp3')=>reader.readPage(url(i),1,path);
  for (const i of [1,2,3,4]) disk.write(url(i),Uint8Array.of(i));
  await disk.flush();
  await read(1);
  lookups.length=0;
  for (const i of [2,3,4,5]) wait.set(url(i),Promise.withResolvers());
  rows.get(url(3).slice(7)).bytes[0]=0; // Bad disk copy must not count against a valid HTTP hit.
  const reads=[read(2),read(3),read(4,'Data/Textures.bsa'),read(5)];
  await new Promise(resolve=>setImmediate(resolve));
  assert.deepEqual(lookups,[2,3,5].map(i=>url(i).slice(7)));
  assert.equal(disk.stats().hits,1);
  assert.deepEqual(network,[]);
  wait.get(url(3)).resolve(new Response(Uint8Array.of(9),{headers:{'Content-Length':'1'}}));
  for (const i of [2,4,5]) wait.get(url(i)).resolve(new Response(null,{status:504}));
  assert.deepEqual((await Promise.all(reads)).map(page=>page[0]),[2,9,4,7]);
  await reader.flushPages();
  assert.deepEqual(network,[url(5)]);
  const {requested,arrived,cachedBytes,disk:stats}=reader.stats();
  assert.deepEqual([requested,arrived,cachedBytes,stats.bytes,stats.invalid],[1,1,1,3,0]);
});

test('audio disk probes are bounded and a discarded rejection leaves storage enabled',async()=>{
  const {cache,store}=fixture(),disk=cache();
  const gate=Promise.withResolvers();
  store.get=()=>gate.promise;
  const resume=[0,1,2,3].map(i=>disk.probeAudio(url(i),1));
  assert.equal(typeof resume[2],'function');
  assert.equal(resume[3],undefined);
  gate.reject(Error('unavailable'));
  await new Promise(resolve=>setImmediate(resolve));
  assert.equal(disk.stats().available,true);
  assert.equal(typeof disk.probeAudio(url(4),1),'function');
  assert.equal(await resume[0](),undefined);
  assert.equal(disk.stats().available,false);
});

test('writer drain includes pages still waiting for their network reply',async()=>{
  const {workerAssets}=await import('../../web/worker-assets.mjs');
  const {options,rows}=fixture(),start=Promise.withResolvers(),network=Promise.withResolvers();
  const receive=pageMessages((data,transfer)=>port.onmessage({data:structuredClone(data,{transfer})}),
    async()=>{start.resolve();return network.promise;},{disk:options});
  const port={postMessage(data){void receive({data});},terminate(){}};
  const source=workerAssets([{path:'test',bytes:8}],version,'fast',3,()=>port,3,true);
  const pageRead=source.readAt('test',0,8);
  await start.promise;
  let done=false;
  const drain=source.flushPages().then(stats=>{done=true;return stats;});
  await new Promise(resolve=>setImmediate(resolve));
  const early=done;
  network.resolve(new Response(new Uint8Array(8).fill(7)));
  assert.deepEqual(await pageRead,new Uint8Array(8).fill(7));
  const disk=await drain;
  source.close();
  assert.equal(early,false);
  assert.equal(disk.written,1);
  assert.equal(disk.queued,0);
  assert.equal(rows.size,1);
});

test('writer drain fences the outstanding IDs and does not wait for later reads',async()=>{
  const {workerAssets}=await import('../../web/worker-assets.mjs');
  const ids=[],port={postMessage:msg=>ids.push(msg.id),terminate(){}};
  const source=workerAssets([{path:'test',bytes:3*page}],version,'fast',4,()=>port,3,true);
  const first=source.readAt('test',0,2*page);
  const drain=source.flushPages();
  assert.equal(source.flushPages(),drain);
  const later=source.readAt('test',2*page,1);
  port.onmessage({data:{id:2,page:new Uint8Array(page)}});
  assert.deepEqual(ids,[undefined,1,2,3]);
  port.onmessage({data:{id:1,page:new Uint8Array(page)}});
  assert.deepEqual(ids,[undefined,1,2,3,-1]);
  await first;
  port.onmessage({data:{id:-1,pace:{disk:{written:2}}}});
  assert.equal((await drain).written,2);
  assert.equal(source.stats().ioWorker.pending,1);
  const again=source.flushPages();
  source.close();
  await assert.rejects(later,/closed/);
  await assert.rejects(again,/closed/);
});

test('failed in-flight page releases a pending drain even if posting it throws',async()=>{
  const {workerAssets}=await import('../../web/worker-assets.mjs');
  let stopped=false;
  const port={postMessage:({id})=>{if (id===-1) throw Error('lost port');},terminate(){stopped=true;}};
  const source=workerAssets([{path:'test',bytes:1}],version,'fast',3,()=>port,3,true);
  const read=source.readAt('test',0,1);
  const drain=source.flushPages();
  port.onmessage({data:{id:1,error:'network failed'}});
  await assert.rejects(read,/network failed/);
  await assert.rejects(drain,/lost port/);
  assert.equal(stopped,true);
});
