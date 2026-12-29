import test from 'node:test';
import assert from 'node:assert/strict';
import {Writable,Duplex} from 'node:stream';
import {ServerResponse} from 'node:http';
import {open,readFile} from 'node:fs/promises';
import {setImmediate as flush} from 'node:timers/promises';
import {createPlayStream} from '../../tools/play_wasm_stream.mjs';

const page=65536;
const sink=()=>new Writable({write(data,enc,done){done();}});
function fixture(size,limit=page) {
  const source=Buffer.alloc(size);
  for (let i=0;i<size;i++) source[i]=i%251;
  const file={
    source,closes:0,reads:[],
    async read(data,start,length,position) {
      file.reads.push([position,length]);
      const bytesRead=source.copy(data,start,position,position+Math.min(length,limit));
      return {bytesRead};
    },
    async close(){file.closes++;}
  };
  return {file,size};
}
function setup(t,options={}) {
  t.mock.timers.enable({apis:['setTimeout','Date'],now:0});
  const events=[],errors=[];
  const stream=createPlayStream({profile:'economy',clock:Date.now,
    onSend:event=>events.push(event),onError:event=>errors.push(event),...options});
  async function tick(ms=0) {await flush();t.mock.timers.tick(ms);await flush();}
  return {stream,events,errors,tick};
}

for (const [profile,times] of [
  ['balanced',[0,32,64,96,128,160,192]],
  ['balanced-audio',[0,0,0,0,101,101,101]]
]) test(profile+' server dispatch of seven requested sound pages after idle',async t=>{
  const {stream,events,tick}=setup(t,{profile});
  await tick(1000);
  const data=Buffer.alloc(page);
  const transfers=times.map(()=>stream.asset(sink(),data,{priority:'blocking'}));
  for (let i=0;i<200;i++) await tick(1);
  assert.deepEqual(events.map(e=>e.at-1000),times);
  assert.ok((await Promise.all(transfers)).every(Boolean));
  assert.equal(stream.stats().assetBytes,7*page);
});

test('balanced-audio shares idle credit and the rolling byte limit across all clients',async t=>{
  const {stream,events,tick}=setup(t,{profile:'balanced-audio'});
  await tick(1000);
  const data=Buffer.alloc(page);
  const transfers=[stream.engine(sink(),data)];
  for (let i=0;i<4;i++) transfers.push(stream.asset(sink(),data,{priority:'blocking'}));
  await tick(100);
  assert.deepEqual(events.map(e=>e.at),[1000,1000,1000,1000]);
  await tick(1);
  assert.deepEqual(await Promise.all(transfers),[true,true,true,true,true]);
  assert.equal(events[4].at,1101);
  assert.equal(stream.stats().assetBytes,4*page);
  assert.equal(stream.stats().wasmBytes,page);
  assert.equal(stream.stats().rate,2*1024*1024);
});

test('aligned writes use the pinned descriptor, handle partial reads and never catch up after a long pause',async t=>{
  const {stream,events,tick,errors}=setup(t);
  const parts=[],res=new Writable({write(data,enc,done){parts.push(data);done();}});
  const build=fixture(page*2+53,8191);
  const result=stream.wasm(res,build);
  await tick(124);
  assert.equal(events.length,1);
  await tick(5000);
  await tick(124);
  assert.equal(events.length,2);
  await tick(1);
  assert.ok(await result);
  assert.deepEqual(events,[
    {kind:'wasm',bytes:page,offset:0,at:0},
    {kind:'wasm',bytes:page,offset:page,at:5124},
    {kind:'wasm',bytes:53,offset:2*page,at:5249}]);
  assert.deepEqual(Buffer.concat(parts),build.file.source);
  assert.ok(build.file.reads.every(([pos,n])=>n<=page && pos+n<=build.size));
  assert.equal(build.file.closes,1);
  assert.equal(stream.stats().wasmBytes,build.size);
  assert.equal(stream.stats().flight,0);
  assert.equal(errors.length,0);
});

test('concurrent asset and Wasm responses spend a single budget, including priority and short tails',async t=>{
  const {stream,events,tick}=setup(t);
  const wasm=stream.wasm(sink(),fixture(2*page));
  await tick();
  const other=stream.asset(sink(),Buffer.alloc(page));
  const critical=stream.asset(sink(),Buffer.alloc(page/2),{priority:'blocking'});
  await tick(125);
  await tick(62);
  assert.equal(events.length,2);
  await tick(1);
  await tick(125);
  assert.deepEqual(await Promise.all([wasm,other,critical]),[true,true,true]);
  assert.deepEqual(events.map(e=>[e.kind,e.bytes,e.at]),[
    ['wasm',page,0],['asset',page/2,125],['wasm',page,188],['asset',page,313]]);
  const {completed,queued,assetBytes,flight}=stream.stats();
  assert.deepEqual({completed,queued,assetBytes,flight},{completed:3,queued:0,assetBytes:page*1.5,flight:0});
});

test('backpressure stops reading and a disconnect cancels an outstanding drain and releases the file',async t=>{
  const {stream,tick,errors}=setup(t);
  const blocked=[];
  const res=new Writable({highWaterMark:1,write(data,enc,done){blocked.push(done);}});
  const build=fixture(page*4);
  const send=stream.wasm(res,build);
  await tick(2000);
  assert.equal(blocked.length,1);
  assert.equal(build.file.reads.length,1);
  assert.equal(stream.stats().flight,page);
  blocked[0]();
  await tick();
  assert.equal(blocked.length,2);
  assert.equal(build.file.reads.length,2);
  res.destroy();
  assert.equal(await send,false);
  assert.equal(build.file.closes,1);
  assert.equal(stream.stats().flight,0);
  assert.equal(stream.stats().cancelled,1);
  assert.equal(res.listenerCount('drain'),0);
  assert.equal(errors.length,0);
});

test('disconnect before dispatch removes the queued permit and never issues another read',async t=>{
  const {stream,tick,events}=setup(t,{maxRate:1});
  const build=fixture(page*3),res=sink();
  const send=stream.wasm(res,build);
  await tick();
  assert.equal(stream.stats().queued,1);
  res.destroy();
  assert.equal(await send,false);
  assert.equal(stream.stats().queued,0);
  assert.equal(build.file.closes,1);
  await tick(65536000);
  assert.equal(events.length,1);
  assert.equal(build.file.reads.length,2);
  const early=sink(),unused=fixture(page);
  early.destroy();
  assert.equal(await stream.wasm(early,unused),false);
  assert.equal(unused.file.reads.length,0);
  assert.equal(unused.file.closes,1);
});

test('short reads, socket errors and invalid page sizes fail closed and release capacity',async t=>{
  const {stream,tick,errors}=setup(t);
  const short=fixture(1);
  short.size=2;
  const res=sink();
  assert.equal(await stream.wasm(res,short),false);
  assert.equal(res.destroyed,true);
  assert.equal(short.file.closes,1);
  assert.match(errors[0].error.message,/short Wasm/);
  const faulty=new Writable({highWaterMark:1,write(data,enc,done){done(Error('socket'));}});
  const build=fixture(page);
  assert.equal(await stream.wasm(faulty,build),false);
  await tick();
  assert.match(errors[1].error.message,/socket/);
  assert.equal(build.file.closes,1);
  assert.equal(await stream.asset(sink(),Buffer.alloc(page+1)),false);
  assert.equal(stream.stats().errors,3);
  assert.equal(stream.stats().flight,0);
  assert.equal(stream.stats().queued,0);
  assert.throws(()=>createPlayStream({profile:'unknown'}),/profile/);
  assert.throws(()=>createPlayStream({maxRate:0}),/maxRate/);
});

test('ServerResponse preserves caller-owned MIME, ETag and exact Content-Length without binding a port',async()=>{
  const parts=[];
  const socket=new Duplex({read(){},write(data,enc,done){parts.push(Buffer.from(data));done();}});
  const res=new ServerResponse({method:'GET',httpVersionMajor:1,httpVersionMinor:1});
  res.assignSocket(socket);
  const url=new URL(import.meta.url),expected=await readFile(url),file=await open(url);
  // Simulate a caller that consumed the handle while checking its bytes.
  await file.read(Buffer.alloc(128),0,128,null);
  res.setHeader('ETag','"verified-build"');
  res.writeHead(200,{'Content-Type':'application/wasm','Content-Length':expected.length});
  assert.ok(await createPlayStream().wasm(res,{file,size:expected.length}));
  assert.equal(file.fd,-1);
  const output=Buffer.concat(parts),split=output.indexOf('\r\n\r\n');
  const headers=output.toString('ascii',0,split);
  assert.match(headers,/HTTP\/1.1 200 OK/);
  assert.match(headers,/ETag: "verified-build"/i);
  assert.match(headers,/Content-Type: application\/wasm/i);
  assert.ok(headers.includes('Content-Length: '+expected.length));
  assert.deepEqual(output.subarray(split+4),expected);
  socket.destroy();
});

test('disconnect during a file read discards the outstanding bytes and never issues a second read',async t=>{
  const {stream,tick,events}=setup(t);
  const build=fixture(page*2),res=sink();
  let finish,reads=0;
  build.file.read=()=>new Promise(resolve=>{reads++;finish=resolve;});
  const send=stream.wasm(res,build);
  res.destroy();
  await tick();
  finish({bytesRead:16});
  assert.equal(await send,false);
  assert.equal(reads,1);
  assert.equal(events.length,0);
  assert.equal(build.file.closes,1);
  assert.equal(stream.stats().cancelled,1);
});

test('compressed engine ranges and game pages use the existing process-wide send budget',async t=>{
  const {stream,tick,events}=setup(t);
  const parts=[],res=new Writable({write(data,enc,done){parts.push(data);done();}});
  const range=Buffer.alloc(2*page,17);
  const transfer=stream.engine(res,range);
  const asset=stream.asset(sink(),Buffer.alloc(4),{priority:'blocking'});
  await tick(124);
  assert.equal(events.length,1);
  await tick(1);
  await tick(1);
  assert.deepEqual(await Promise.all([transfer,asset]),[true,true]);
  assert.deepEqual(Buffer.concat(parts),range);
  assert.deepEqual(events.map(({at,bytes,kind})=>[at,bytes,kind]),[
    [0,page,'wasm'],[125,4,'asset'],[126,page,'wasm']]);
  assert.equal(stream.stats().flight,0);
  assert.equal(stream.stats().wasmBytes,range.length);
});

test('N0 ranges share permits with Wasm and defer the next 64 KiB chunk to queued audio',async t=>{
  const {stream,tick,events,errors}=setup(t);
  const response=stream.pack(sink(),Buffer.alloc(2*page));
  await tick();
  const engine=stream.engine(sink(),Buffer.alloc(64));
  const audio=stream.pack(sink(),Buffer.alloc(page/2),{priority:'blocking'});
  await tick(125);
  await tick(63);
  await tick(125);
  assert.deepEqual(await Promise.all([response,engine,audio]),[true,true,true]);
  assert.deepEqual(events.map(({at,bytes,kind,offset})=>[at,bytes,kind,offset]),[
    [0,page,'asset',0],[125,page/2,'asset',0],[188,page,'asset',page],[313,64,'wasm',0]]);
  assert.equal(stream.stats().assetBytes,2.5*page);
  assert.equal(stream.stats().wasmBytes,64);
  assert.equal(await stream.pack(sink(),Buffer.alloc(2*page+1)),false);
  assert.equal(await stream.pack(sink(),Buffer.alloc(4),{priority:'other'}),false);
  assert.equal(errors.length,2);
  assert.equal(events.length,4);
});
