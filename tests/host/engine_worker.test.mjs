import assert from 'node:assert/strict';
import test from 'node:test';
import {createHash} from 'node:crypto';
import {Worker,isMainThread,parentPort} from 'node:worker_threads';
import {zstdDecompressSync} from 'node:zlib';
import {playEngine} from '../../tools/play_engine.mjs';
import {pageMessages} from '../../web/page-worker.mjs';
import {workerAssets} from '../../web/worker-assets.mjs';

const page=65536,version='e'.repeat(64),files=[{path:'Data/test',bytes:page*4}];
// Valid module with an exported memory. Detect any attempt to instantiate
// the game in the page worker before cloning the verified module.
const bytes=Buffer.from('0061736d010000000503010001070501016d0200','hex');
const sha=createHash('sha256').update(bytes).digest('hex');

if (!isMainThread) {
  const route=playEngine(async()=>({sha,size:bytes.length,file:{
    async read(out,offset,n,pos) {return {bytesRead:bytes.copy(out,offset,pos,pos+n)};},
    async close() {}
  }}));
  const request=async(url,{headers})=>{
    if (url.startsWith('/asset/')) return new Response(Buffer.alloc(page,Number(url.at(-1))+1));
    const part=await route(url,headers.Range);
    assert.equal(part.error,undefined);
    return new Response(part.bytes,part.range?{status:206,headers:{'Content-Range':part.range}}:{});
  };
  WebAssembly.instantiate=()=>assert.fail('instantiated in page worker');
  const send=(data,transfer)=>{
    parentPort.postMessage(data,transfer);
    if (data.page) assert.equal(data.page.byteLength,0);
  };
  const receive=pageMessages(send,request,{hash:()=>()=>createHash('sha256'),
    decoder:()=>zstdDecompressSync,openCache:()=>null});
  parentPort.on('message',data=>receive({data}));
} else {
  for (const profile of ['balanced','balanced-audio']) test(profile+' Worker compiles once and services overlapping pages within a single budget',async t=>{
    let modules=0;
    const spawn=()=>{
      const worker=new Worker(new URL(import.meta.url));
      const port={postMessage:data=>worker.postMessage(data),terminate:()=>worker.terminate()};
      worker.on('message',data=>{
        if (data.module) modules++;
        if (data.page) assert.equal(data.pace.engine,undefined);
        port.onmessage({data});
      });
      worker.on('error',error=>port.onerror(error));
      return port;
    };
    const source=workerAssets(files,version,profile,4,spawn,3,true);
    t.after(()=>source.close());
    const progress=[];
    const job=source.loadEngine((...args)=>progress.push(args));
    const read=source.readAt(files[0].path,1,page*2);
    await assert.rejects(source.loadEngine(),/already requested/);
    const [{instance,wasmSha256},data]=await Promise.all([job,read]);
    assert.equal(modules,1);
    assert.ok(instance.exports.m instanceof WebAssembly.Memory);
    assert.equal(wasmSha256,sha);
    assert.deepEqual(progress,[[bytes.length,bytes.length]]);
    assert.deepEqual([data[0],data[page],data.at(-1)],[1,2,3]);
    const {pace,ioWorker,readWindow}=source.stats();
    assert.deepEqual(readWindow,{width:3,batches:1,overlapped:1});
    assert.deepEqual(ioWorker,{requests:3,responses:3,transferred:3*page,
      errors:0,cancelled:0,pending:0,peak:3});
    assert.equal(pace.profile,profile);
    if (profile==='balanced-audio') {
      assert.ok(pace.requestPeak100ms<=4*page);
      assert.ok(pace.requestPeak1s<=32*page);
    }
    assert.equal(pace.requests,6);
    assert.equal(pace.requested,pace.engine.requested+page*3);
    assert.equal(pace.requested,pace.arrived);
    assert.equal(pace.flight,0);
    assert.equal(pace.rate,2<<20);
    assert.equal(pace.engine.raw,bytes.length);
    await source.readAt(files[0].path,1,page*2);
    assert.equal(source.stats().pace.requests,6);
    assert.equal((await source.readAt(files[0].path,page*3,1))[0],4);
    assert.equal(source.stats().pace.requests,7);
    assert.deepEqual(source.stats().pace.engine,pace.engine);
  });

  test('failure and close reject both kinds of work without counting the module as a page',async()=>{
    for (const why of ['closed','bad digest','invalid compiled engine']) {
      const port={postMessage(){},terminate(){this.dead=true;}};
      const source=workerAssets(files,version,'balanced',4,()=>port,3,true);
      const module=source.loadEngine(),pageRead=source.readAt(files[0].path,0,1);
      if (why==='closed') source.close();
      else port.onmessage({data:{id:0,error:why==='bad digest'?why:undefined,module:new Uint8Array(1)}});
      await Promise.all([module,pageRead].map(p=>assert.rejects(p,new RegExp(why))));
      assert.equal(port.dead,true);
      const io=source.stats().ioWorker;
      assert.equal(io.requests,1);
      assert.equal(io.errors+io.cancelled,1);
      assert.equal(io.pending,0);
    }
  });
}
