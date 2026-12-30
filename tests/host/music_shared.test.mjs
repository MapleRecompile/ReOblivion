import assert from 'node:assert/strict';
import test from 'node:test';
import {workerAssets} from '../../web/worker-assets.mjs';
import {pageMessages} from '../../web/page-worker.mjs';

const music='DaTa\\MuSiC\\Explore\\Track.MP3',other='Data/Sounds/Track.mp3';
function fixture(t,enabled=true,isolated=true) {
  const prior=globalThis.crossOriginIsolated;
  globalThis.crossOriginIsolated=isolated;
  t.after(()=>{globalThis.crossOriginIsolated=prior;});
  const sent=[],port={postMessage:data=>sent.push(data),terminate(){}};
  const source=workerAssets([music,other,'Data/Music/test.wav'].map(path=>({path,bytes:3*65536})),
    undefined,undefined,8,()=>port,1,true,undefined,enabled);
  return {source,sent,reply:data=>port.onmessage({data})};
}

test('verified music arrives before transfer, with private cache bytes and normal drain',async t=>{
  const {source,sent,reply}=fixture(t);
  let response;
  const handler=pageMessages((row,transfer)=>{response=structuredClone(row,{transfer});},
    async()=>new Response(new Uint8Array(65536).fill(17)));
  await handler({data:sent[0]});
  assert.equal(source.pollMusicPage(),false);
  const read=source.readAt(music,0,4),drain=source.flushPages();
  assert.equal(source.pollMusicPage(),true);
  assert.equal(source.sharedMusicStats().early,0);
  await handler({data:structuredClone(sent[1])});
  assert.equal(source.pollMusicPage(),true);
  assert.equal(source.pollMusicPage(),false);
  new Uint8Array(sent[1].music,4).fill(0);
  assert.deepEqual([...(await read)],[17,17,17,17]);
  assert.equal(source.readCachedAt(music,0,1)[0],17);
  assert.deepEqual(source.sharedMusicStats(),{issued:1,early:1,pending:1});
  assert.equal(source.stats().ioWorker.pending,1);
  assert.equal(source.stats().ioWorker.responses,0);
  assert.equal(source.stats().ioWorker.transferred,source.stats().received);
  assert.equal(sent.length,2);
  reply({...response,pace:{requests:1}});
  assert.equal(source.stats().pace.requests,1);
  assert.equal(source.stats().ioWorker.transferred,65536);
  assert.equal(source.stats().received,65536);
  assert.equal(sent[2].id,-1);
  reply({id:-1,pace:{disk:{done:true}}});
  assert.deepEqual(await drain,{done:true});
  assert.equal(source.pollMusicPage(),false);
  assert.deepEqual(source.sharedMusicStats(),{issued:1,early:1,pending:0});
});

test('two slots only for music, normal replies need no poll, close retires slots',async t=>{
  const {source,sent,reply}=fixture(t);
  const reads=[other,'Data/Music/test.wav'].map(path=>source.readAt(path,0,1));
  for(let i=0;i<3;i++)reads.push(source.readAt(music,i*65536,1));
  assert.deepEqual(sent.slice(1).map(x=>!!x.music),[false,false,true,true,false]);
  assert.notEqual(sent[3].music,sent[4].music);
  reply({id:4,page:new Uint8Array(65536)});
  await reads.splice(3,1)[0];
  assert.deepEqual(source.sharedMusicStats(),{issued:2,early:0,pending:1});
  source.close();
  await Promise.all(reads.map(read=>assert.rejects(read,/closed/)));
  assert.equal(source.sharedMusicStats().pending,0);
});

test('short reads never publish, invalid replies evict and retries get new slots',async t=>{
  const {source,sent,reply}=fixture(t);
  const handler=pageMessages(reply,async()=>new Response(new Uint8Array(2)));
  await handler({data:sent[0]});
  const first=source.readAt(music,0,1);
  await handler({data:sent[1]});
  await assert.rejects(first,/short asset/);
  assert.equal(Atomics.load(new Int32Array(sent[1].music,0,1),0),0);
  const second=source.readAt(music,0,1);
  assert.notEqual(sent[1].music,sent[2].music);
  reply({id:2,page:new Uint8Array(1)});
  await assert.rejects(second,/invalid transferred/);
  assert.deepEqual(source.sharedMusicStats(),{issued:2,early:0,pending:0});
});

for(const [enabled,isolated] of [[true,false],[false,true]])
  test('ordinary delivery without '+(enabled?'isolation':'opt-in'),async t=>{
    const {source,sent,reply}=fixture(t,enabled,isolated);
    assert.equal(source.pollMusicPage,undefined);
    assert.equal(source.sharedMusicStats,undefined);
    const read=source.readAt(music,0,1);
    assert.equal(sent[1].music,undefined);
    reply({id:1,page:new Uint8Array(65536)});
    await read;
  });

test('unacknowledged deliveries do not delay ordinary fallback for a third read',async t=>{
  const {source,sent,reply}=fixture(t);
  const reads=[0,1,2].map(i=>source.readAt(music,i*65536,1));
  for (const req of sent.slice(1,3)) {
    new Uint8Array(req.music,4)[0]=req.id;
    Atomics.store(new Int32Array(req.music,0,1),0,65536);
    assert.equal(source.pollMusicPage(),true);
  }
  assert.equal(source.pollMusicPage(),false);
  assert.deepEqual(source.sharedMusicStats(),{issued:2,early:2,pending:2});
  assert.equal(sent[3].music,undefined);
  for(const id of [3,2,1]) reply({id,page:new Uint8Array(65536).fill(id)});
  assert.deepEqual((await Promise.all(reads)).map(bytes=>bytes[0]),[1,2,3]);
  assert.equal(source.stats().ioWorker.transferred,3*65536);
  assert.equal(source.stats().ioWorker.pending,0);
  source.close();
});
