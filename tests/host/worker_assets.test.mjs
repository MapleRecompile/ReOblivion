import assert from 'node:assert/strict';
import test from 'node:test';
import {workerAssets} from '../../web/worker-assets.mjs';

function setup() {
  const sent=[];
  const port={postMessage:row=>sent.push(row),terminate(){this.dead=true;}};
  const source=workerAssets([{path:'assets',bytes:65540}],'e'.repeat(64),'balanced',2,()=>port);
  const reply=(id,page,pace)=>port.onmessage({data:{id,page,pace}});
  assert.equal(sent[0].profile,'balanced');
  return {sent,port,source,reply};
}

test('only misses cross the boundary, out of order replies join the correct read',async()=>{
  const {source,sent,reply}=setup();
  const a=source.readAt('assets',65534,6),b=source.readAt('assets',65535,1),c=source.readAt('assets',65536,3);
  assert.equal(sent.length,3);
  assert.deepEqual(sent.slice(1).map(m=>m.bytes),[65536,4]);
  assert.equal(sent[1].url,'/asset/'+'e'.repeat(64)+'/0/0');
  reply(2,new Uint8Array(4).fill(2));
  reply(1,new Uint8Array(65536).fill(1),{rate:2097152});
  assert.deepEqual([...(await a)],[1,1,2,2,2,2]);
  assert.deepEqual([...(await b)],[1]);
  assert.deepEqual([...(await c)],[2,2,2]);
  assert.equal(sent.length,3);
  assert.deepEqual(source.stats(),{pages:2,hits:2,received:65540,pace:{rate:2097152},
    ioWorker:{requests:2,responses:2,transferred:65540,errors:0,cancelled:0,pending:0,peak:2}});
});

test('a failed or short page is evicted and can be retried',async()=>{
  const {source,reply,port}=setup();
  const a=source.readAt('assets',0,3);
  port.onmessage({data:{id:1,error:'HTTP 500',pace:{requests:1}}});
  assert.equal(source.stats().pace.requests,1);
  await assert.rejects(a,/HTTP 500/);
  const b=source.readAt('assets',0,3);
  reply(2,new Uint8Array(3));
  await assert.rejects(b,/invalid transferred/);
  const c=source.readAt('assets',0,3);
  reply(3,new Uint8Array(65536));
  assert.equal((await c).length,3);
  assert.equal(source.stats().ioWorker.errors,2);
});

test('worker termination rejects outstanding and subsequent misses',async()=>{
  const {source,port}=setup();
  const a=source.readAt('assets',0,1),b=source.readAt('assets',65536,2);
  port.onerror({message:'failed to start'});
  await Promise.all([a,b].map(job=>assert.rejects(job,/failed to start/)));
  assert.equal(port.dead,true);
  assert.equal(source.stats().ioWorker.pending,0);
  assert.equal(source.stats().ioWorker.errors,2);
  await assert.rejects(source.readAt('assets',0,1),/failed to start/);
});

test('closing the mount explicitly accounts for cancellations separately',async()=>{
  const {source,port}=setup();
  const job=source.readAt('assets',0,2);
  source.close();
  source.close();
  await assert.rejects(job,/closed/);
  assert.equal(port.dead,true);
  const {requests,responses,errors,cancelled,pending}=source.stats().ioWorker;
  assert.deepEqual([requests,responses,errors,cancelled,pending],[1,0,0,1,0]);
});

test('an unaligned 128 KiB read overlaps exactly three demanded pages and joins a second reader',async()=>{
  const sent=[],port={postMessage:m=>sent.push(m),terminate(){}};
  const page=65536,source=workerAssets([{path:'Data/test',bytes:page*5}],undefined,undefined,3,()=>port,3);
  const first=source.readAt('Data/test',page*2-1,page*2);
  const second=source.readAt('Data/test',page*2,1);
  assert.deepEqual(sent.slice(1).map(m=>m.url),['/asset/0/1','/asset/0/2','/asset/0/3']);
  for(const id of [2,3,1]) port.onmessage({data:{id,page:new Uint8Array(page).fill(id)}});
  const data=await first;
  assert.equal((await second)[0],2);
  assert.deepEqual([data.length,data[0],data[1],data[page],data[page+1],data.at(-1)],[2*page,1,2,2,3,3]);
  assert.equal(source.stats().received,3*page);
  assert.equal(source.stats().ioWorker.peak,3);
  assert.equal(source.stats().hits,1);
  assert.deepEqual(source.stats().readWindow,{width:3,batches:1,overlapped:1});
  await source.readAt('Data/test',page*2-1,page*2);
  assert.deepEqual(source.stats().readWindow,{width:3,batches:2,overlapped:1});
  source.close();
});

test('a bad middle page fails the whole read and only that page needs retrying',async()=>{
  const sent=[],port={postMessage:m=>sent.push(m),terminate(){}};
  const page=65536,source=workerAssets([{path:'a',bytes:page*3+5}],undefined,undefined,4,()=>port,3);
  const read=()=>source.readAt('a',0,page*3+5);
  const job=read();
  assert.equal(sent.length,4);
  port.onmessage({data:{id:2,error:'HTTP 500'}});
  for (const id of [1,3]) port.onmessage({data:{id,page:new Uint8Array(page)}});
  await assert.rejects(job,/HTTP 500/);
  const retry=read();
  assert.equal(sent.length,5);
  assert.equal(sent[4].url,'/asset/0/1');
  port.onmessage({data:{id:4,page:new Uint8Array(page)}});
  await new Promise(resolve=>setImmediate(resolve));
  assert.equal(sent[5].bytes,5);
  port.onmessage({data:{id:5,page:new Uint8Array(5).fill(9)}});
  assert.equal((await retry).at(-1),9);
  assert.equal(source.stats().ioWorker.pending,0);
  assert.equal(source.stats().ioWorker.errors,1);
  assert.equal(source.stats().ioWorker.peak,3);
  source.close();
});
