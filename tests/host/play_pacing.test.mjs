import test from 'node:test';
import assert from 'node:assert/strict';
import {setImmediate as flush} from 'node:timers/promises';
import {assets} from '../../web/play-assets.mjs';
import {pacedAssets,pacedReader} from '../../web/play-pacing.mjs';
import {ioMetrics} from '../../tools/perf/metrics.mjs';

const page=65536,version='c'.repeat(64),path='Data/Oblivion - Meshes.bsa';
const files=[{path,bytes:page*8+3},{path:'Data/Music/Explore/test.mp3',bytes:page},
  {path:'Data/Oblivion - Voices2.bsa',bytes:page},{path:'Data/Oblivion - Sounds.bsa',bytes:page}];
const body=(n=page,fill=0)=>new Response(new Uint8Array(n).fill(fill),{headers:{'Content-Length':String(n)}});

// Timers and pacer must agree. Flush native Response stream jobs at each tick.
function setup(t,request,options={},capacity=8,v=version) {
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const events=[];
  const source=pacedAssets(files,request,capacity,v,{clock:Date.now,
    onTransfer:(kind,bytes,id,at)=>events.push({kind,bytes,id,at}),...options});
  const read=(index,file=0)=>source.readAt(files[file].path,index*page,1);
  async function tick(ms=0) {await flush();t.mock.timers.tick(ms);await flush();}
  return {source,read,events,tick};
}

test('all files share the paced queue, audio first, no catch-up burst or double-charge after LRU eviction',async t=>{
  const calls=[];
  const {source,read,tick,events}=setup(t,async(url,init)=>{
    assert.equal(init.cache,'default');
    assert.equal(init.redirect,'error');
    calls.push([Date.now(),url.slice(-3)]);
    return body();
  },{profile:'economy'},1);
  const all=Promise.all([read(0),read(1),read(0,1),read(0,2),read(0,3),read(1)]);
  await tick(124);
  assert.deepEqual(calls,[[0,'0/0']]);
  await tick(1);
  await tick(5000);
  await tick(124);
  assert.equal(calls.length,3);
  await tick(1);
  await tick(125);
  await all;
  assert.deepEqual(calls,[[0,'0/0'],[125,'1/0'],[5125,'2/0'],[5250,'3/0'],[5375,'0/1']]);
  await read(1);
  const {hits,received,pages,pace}=source.stats();
  assert.deepEqual({hits,received,pages},{hits:2,received:5*page,pages:1});
  assert.equal(pace.requested,5*page);
  assert.equal(pace.arrived,5*page);
  assert.equal(pace.rate,8*page);
  assert.equal(pace.flight,0);
  assert.equal(pace.peakFlight,page);
  assert.equal(pace.requestPeak100ms,page);
  const metrics=ioMetrics({io:{events,dropped:0},start:0,end:Date.now()});
  for (const [w,label] of [[100,'100ms'],[1000,'1s'],[5000,'5s'],[30000,'30s']]) {
    assert.equal(pace['requestPeak'+label],metrics.requested.windowsMs[w].peakBytes);
    assert.equal(pace['arrivalPeak'+label],metrics.arrived.windowsMs[w].peakBytes);
  }
});

test('outstanding pages respect the byte limit and delayed arrivals remain visible as bursts',async t=>{
  const pending=[];
  const {read,tick,source}=setup(t,()=>new Promise(resolve=>pending.push(()=>resolve(body()))),{profile:'economy'});
  const all=Promise.all([read(0),read(1),read(2)]);
  await tick(125);
  await tick(125);
  assert.equal(pending.length,2);
  assert.equal(source.stats().pace.flight,2*page);
  pending[0]();
  pending[1]();
  await tick();
  assert.equal(pending.length,3);
  pending[2]();
  await all;
  assert.equal(source.stats().pace.peakFlight,2*page);
  assert.equal(source.stats().pace.requestPeak100ms,page);
  assert.equal(source.stats().pace.arrivalPeak100ms,3*page);
});

test('versioned cache probes bypass debt only for valid hits and never launch an unbudgeted network request',async t=>{
  const calls=[];
  const {read,tick,source}=setup(t,async(url,init)=>{
    assert.ok(url.startsWith('/asset/'+version+'/'));
    const n=Number(url.at(-1));
    calls.push([n,init.cache,Date.now()]);
    if (init.cache==='only-if-cached') {
      assert.ok(init.signal instanceof AbortSignal);
      assert.equal(init.mode,'same-origin');
      if (n===0) return new Response(null,{status:504});
      if (n===1) return body(page,7);
      if (n===2) return body(1);
      throw TypeError('cache miss');
    }
    return body(page,n);
  },{probeCache:true});
  await read(0);
  const bad=read(2);
  assert.deepEqual([...await read(1)],[7]);
  await read(1);
  assert.deepEqual(calls.map(row=>row[1]),['only-if-cached','default','only-if-cached','only-if-cached']);
  await tick(32);
  assert.deepEqual([...await bad],[2]);
  const miss=read(3);
  await tick(32);
  await miss;
  assert.deepEqual(calls.filter(row=>row[1]==='default'),[[0,'default',0],[2,'default',32],[3,'default',64]]);
  const {received,hits,pace}=source.stats();
  assert.equal(received,4*page);
  assert.equal(hits,1);
  assert.equal(pace.cachedBytes,page);
  assert.equal(pace.cacheHits,1);
  assert.equal(pace.requests,3);
  assert.equal(pace.requested,3*page);
});

test('short final page, failures and every retry spend only the expected payload',async t=>{
  let attempts=0;
  const {read,tick,source}=setup(t,async url=>{
    if (url.endsWith('/8')) return body(3,8);
    attempts++;
    if (attempts===1) return new Response(null,{status:503});
    if (attempts===2) return new Response(new Uint8Array(10));
    return body(page,7);
  },{retries:1});
  const failed=assert.rejects(read(7),/truncated/);
  await tick(32);
  await failed;
  assert.equal(source.stats().pages,0);
  const retry=source.readAt(path,8*page-1,4);
  await tick(32);
  await tick(32);
  assert.deepEqual([...await retry],[7,8,8,8]);
  const {received,pace}=source.stats();
  assert.equal(received,page+3);
  assert.equal(pace.requests,4);
  assert.equal(pace.requested,3*page+3);
  assert.equal(pace.arrived,page+3+10);
  assert.equal(pace.cancelled,2*page-10);
  assert.equal(pace.flight,0);
});

test('bad policy and range fail before fetch, unversioned URLs never use cache-only probes',async()=>{
  for (const [key,value] of [['profile','bad'],['maxRate',0],['concurrency',7],['retries',-1]])
    assert.throws(()=>pacedAssets(files,fetch,1,version,{[key]:value}),new RegExp(key));
  const calls=[];
  const source=pacedAssets(files,async(url,init)=>{calls.push([url,init.cache]);return body();},2,undefined,{probeCache:true});
  await assert.rejects(source.readAt(path,files[0].bytes,1),/invalid asset range/);
  await source.readAt(path,0,0);
  assert.equal(calls.length,0);
  await source.readAt(path,0,1);
  assert.deepEqual(calls,[['/asset/0/0','default']]);
});

test('sustained mixed-file demand obeys every balanced start window without speculative reads',async t=>{
  const rows=[{path,bytes:page*128},{path:'Data/Oblivion.esm',bytes:page*128}];
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const starts=[];
  const source=pacedAssets(rows,async()=>{starts.push(Date.now());return body();},4,version,{clock:Date.now});
  const all=Promise.all(Array.from({length:192},(_,i)=>source.readAt(rows[i%2].path,(i>>1)*page,1)));
  for (let i=1;i<192;i++) {
    await flush();
    t.mock.timers.tick(32);
  }
  await all;
  assert.equal(starts.length,192);
  const {pace}=source.stats();
  assert.equal(pace.rate,2*1024*1024);
  assert.equal(pace.requestPeak100ms,4*page);
  assert.equal(pace.requestPeak1s,32*page);
  assert.equal(pace.requestPeak5s,157*page);
  for (let i=0;i<starts.length;i++) for (let j=i;j<starts.length;j++) {
    const credit=pace.rate*(starts[j]-starts[i])/1000;
    assert.ok((j-i+1)*page<=credit+page);
  }
});

test('three-page demand keeps audio priority and does not bypass the shared budget',async t=>{
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const starts=[];
  const reader=pacedReader(async url=>{
    starts.push([Date.now(),url.slice(-3)]);
    return body(page,Number(url.at(-1)));
  },version,{profile:'economy',clock:Date.now});
  const source=assets(files,fetch,8,version,{...reader,windowPages:3});
  const read=source.readAt(path,page-1,2*page);
  const music=source.readAt(files[1].path,0,1);
  await flush();
  for(let i=0;i<3;i++) {
    t.mock.timers.tick(125);
    await flush();
  }
  await music;
  const data=await read;
  assert.deepEqual([data[0],data[1],data.at(-1)],[0,1,2]);
  assert.deepEqual(starts,[[0,'0/0'],[125,'1/0'],[250,'0/1'],[375,'0/2']]);
  assert.equal(source.stats().pace.requestPeak100ms,page);
  assert.equal(source.stats().pace.requested,4*page);
});

test('under 80 ms latency a three-page window cuts stalls without reading extra bytes',async t=>{
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  async function trial(windowPages) {
    const at=Date.now(),starts=[];
    const reader=pacedReader(async url=>{
      starts.push([Date.now()-at,url.slice(-3)]);
      await new Promise(resolve=>setTimeout(resolve,80));
      return body(page,Number(url.at(-1)));
    },version,{profile:'balanced',clock:Date.now});
    const source=assets(files,fetch,8,version,{...reader,windowPages});
    const job=source.readAt(path,1,page*2);
    await flush();
    for(let n=0;n<250 && source.receivedBytes()<3*page;n++) {
      t.mock.timers.tick(1);
      await flush();
    }
    const duration=Date.now()-at;
    assert.equal(source.receivedBytes(),3*page);
    const data=await job;
    assert.deepEqual([data[0],data[page],data.at(-1)],[0,1,2]);
    const {pace}=source.stats();
    assert.equal(pace.requested,pace.arrived);
    assert.equal(pace.arrived,page*3);
    assert.deepEqual(starts.map(r=>r[1]),['0/0','0/1','0/2']);
    return {duration,starts:starts.map(r=>r[0])};
  }
  assert.deepEqual(await trial(1),{duration:240,starts:[0,80,160]});
  assert.deepEqual(await trial(3),{duration:144,starts:[0,32,64]});
});

test('a single large Sounds.bsa ReadFile fills each paced window without extra pages',async t=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const {readFiles}=await import('../../web/vfs/read_files.mjs');
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  async function trial(soundWindow) {
    const name='Data/Oblivion - Sounds.bsa',size=5*page,at=Date.now(),starts=[];
    const reader=pacedReader(async url=>{
      const index=Number(url.at(-1));
      starts.push(index);
      await new Promise(resolve=>setTimeout(resolve,80));
      return body(page,index);
    },version,{profile:'balanced-audio',clock:Date.now});
    const source=assets([{path:name,bytes:9*page}],fetch,8,version,{...reader,windowPages:3});
    const mount=mountReadOnly([{id:'base',source}],1);
    const out=70000,guest=new Uint8Array(out+size);
    const {call}=readFiles(guest,{mount,cachedReads:true,soundWindow});
    guest.set(Buffer.from(name+'\0'),65536);
    const h=call('CreateFileA',[65536,0x80000000,3,0,3,128,0]).eax;
    assert.equal(call('SetFilePointer',[h,page+1,0,0]).eax,page+1);
    const read=()=>call('ReadFile',[h,out,size,66000,0]);
    const job=read();
    await flush();
    for (let n=0;n<500 && source.receivedBytes()<6*page;n++) {
      t.mock.timers.tick(1);
      await flush();
    }
    assert.equal(source.receivedBytes(),6*page);
    await job.ready;
    assert.equal(read().eax,1);
    assert.deepEqual(starts,[1,2,3,4,5,6]);
    assert.ok(guest.subarray(out).every((v,i)=>v===1+Math.floor((i+1)/page)));
    const {pace}=source.stats();
    assert.equal(pace.requested,6*page);
    assert.equal(pace.arrived,6*page);
    assert.ok(pace.requestPeak100ms<=4*page);
    return Date.now()-at;
  }
  const before=await trial(false),after=await trial(true);
  assert.deepEqual([before,after],[303,237]);
});

for (const failure of [false,true]) test('a live window shares an evicted reply until settlement, failure '+failure,async t=>{
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const calls=[],tail=Promise.withResolvers();
  const reader=pacedReader(async url=>{
    const i=Number(url.at(-1));
    calls.push(i);
    return i===2?tail.promise:body(page,i+1);
  },version,{clock:Date.now,profile:'economy'});
  const source=assets(files,fetch,3,version,{...reader,windowPages:3});
  const tick=async()=>{t.mock.timers.tick(125);await flush();};
  const window=source.readAt(path,1,2*page);
  const other=source.readAt(path,3*page,1);
  await flush();
  for (let i=0;i<3;i++) await tick();
  await other;
  assert.equal(source.readCachedAt(path,0,1),undefined);
  const again=source.readAt(path,0,1);
  await tick();
  assert.deepEqual([...(await again)],[1]);
  assert.deepEqual(calls,[0,1,2,3]);
  assert.equal(source.stats().pace.requested,4*page);
  assert.equal(source.stats().pages,3);
  if (failure) {
    tail.resolve(new Response(null,{status:503}));
    await assert.rejects(window,/503/);
  } else {
    tail.resolve(body(page,3));
    const data=await window;
    assert.deepEqual([data[0],data[page-1],data.at(-1)],[1,2,3]);
  }
  // Page 1 was evicted on the second demand for page 0. The settled
  // window no longer owns it, so it must pass through the queue again.
  assert.equal(source.readCachedAt(path,page,1),undefined);
  const next=source.readAt(path,page,1);
  await flush();
  await tick();
  assert.deepEqual([...await next],[2]);
  assert.deepEqual(calls,[0,1,2,3,1]);
});

test('audio permits and measured request windows include interrupted setup',async t=>{
  // Inject a one-time interruption after selection, while the pacer is
  // constructing its first controller. No real timer or network delay.
  const original=globalThis.AbortController;
  let delay=0;
  const {read,events,tick,source}=setup(t,async()=>body(),{
    profile:'balanced-audio',clock:()=>Date.now()+delay
  });
  await tick(1000);
  globalThis.AbortController=class extends original {
    constructor(){super();delay=3;}
  };
  let first;
  try {first=read(0,1);}
  finally {globalThis.AbortController=original;}
  await first;
  const warm=Promise.all([read(0,2),read(0,3),read(0)]);
  await tick(32);
  await warm;
  // The next page fits 101 ms from the original selection but only
  // 98 ms from dispatch. It cannot be handed to fetch yet.
  await tick(66);
  const next=read(1);
  await tick(0);
  const starts=()=>events.filter(e=>e.kind==='request').map(e=>e.at);
  assert.deepEqual(starts(),[1003,1003,1003,1035]);
  await tick(3);
  await next;
  assert.deepEqual(starts(),[1003,1003,1003,1035,1104]);
  assert.equal(source.stats().pace.requestPeak100ms,4*page);
});
