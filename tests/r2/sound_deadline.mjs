// Compare observed synchronous ReadFile boundaries with a counterfactual
// that knows every offset at frame entry. Never use that oracle in the player.
import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {setImmediate as flush} from 'node:timers/promises';
import {assets} from '../../web/play-assets.mjs';
import {pacedReader} from '../../web/play-pacing.mjs';

const page=65536,path='Data/Oblivion - Sounds.bsa';
const directory=new URL('../../reports/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const load=async name=>JSON.parse(await readFile(new URL(name,directory),'utf8')).reload.soak[1];
const sample=await load('lock-reuse-sounds-io3-120s-1920x1080-76eefdad55d6-local.json');
const calls=sample.soundWindows.filter(row=>row[0]===1120);
const pages=Array.from({length:9},(_,i)=>34+i);
// Independently encoded wire sizes. No audio bytes used in this replay.
const delta=[26765,47382,46056,47232,47693,42900,39170,31639,23128];

test('the two nine-page stalls share four ReadFile waits, only one records offsets',async()=>{
  const latest=await load('outdoor-seven-audio-deadline-io3-120s-1920x1080-16ad377fe41f-local.json');
  for (const [r,frame,wait] of [[latest,600,217800],[sample,1120,223500]]) {
    const {rows,wakes}=r.demand;
    const row=rows.find(x=>x[0]===frame);
    assert.equal(row[2],wait);
    assert.deepEqual(row.slice(4),[9*page,0,0,0]);
    const slow=wakes.slow.filter(x=>x[0]===frame);
    assert.equal(slow.length,4);
    for (const [,site] of slow) assert.equal(wakes.sites[site].symbol,'kernel32.dll!ReadFile');
    assert.equal(slow.reduce((s,x)=>s+x[2],0),wait);
  }
  const lengths=[131072,131072,131072,131072,11776,512];
  assert.equal(calls.length,lengths.length);
  let pos=2259269;
  for (const [i,n] of lengths.entries()) {
    assert.deepEqual(calls[i],[1120,pos,n,n,1,i<4?[[pos,n]]:[]]);
    pos+=n;
  }
});

test('earliest possible finish of the measured nine-page sound under unchanged pacing',async t=>{
  t.mock.timers.enable({apis:['Date','setTimeout'],now:0});
  async function replay(delay,oracle,compressed) {
    const requested=[];
    const wireSize=i=>compressed?delta[i-34]:page;
    const reader=pacedReader(async url=>{
      const i=Number(url.split('/').at(-1));
      requested.push(i);
      await new Promise(resolve=>setTimeout(resolve,delay));
      return new Response(new Uint8Array(wireSize(i)),{headers:{'Content-Length':String(wireSize(i))}});
    },undefined,{profile:'balanced-audio',clock:Date.now});
    const source=assets([{path,bytes:330432865}],fetch,2048,undefined,{...reader,windowPages:3,
      async readPage(url,n,name) {
        const i=Number(url.split('/').at(-1));
        assert.equal(n,page);
        const data=await reader.readPage(url,wireSize(i),name);
        assert.equal(data.length,wireSize(i));
        return new Uint8Array(n).fill(i);
      }});
    t.mock.timers.tick(500);
    const start=Date.now();
    async function read([,offset,n,,,windows]) {
      const cached=source.readCachedAt(path,offset,n);
      if (!oracle) assert.equal(!cached,!!windows.length);
      const bytes=cached??await source.readAt(path,offset,n);
      assert.equal(bytes.length,n);
      assert.ok(bytes.every((value,k)=>value===Math.floor((offset+k)/page)));
    }
    let done=false;
    const work=(async()=>{
      if (oracle) await Promise.all(calls.map(read));
      else for (const row of calls) await read(row);
    })().finally(()=>{done=true;});
    await flush();
    for (let i=0;!done&&i<1000;i++) {
      t.mock.timers.tick(1);
      await flush();
    }
    assert.ok(done);
    await work;
    assert.deepEqual(requested,pages);
    const {pace}=source.stats();
    assert.equal(pace.requested,compressed?351965:9*page);
    assert.equal(pace.arrived,pace.requested);
    assert.ok(pace.requestPeak100ms<=4*page && pace.requestPeak1s<=32*page);
    return Date.now()-start;
  }
  // Delay, raw sequential/known, then delta sequential/known (ms).
  for (const [delay,...expected] of [
    [5,207,207,111,106], [10,212,212,121,111], [20,222,222,141,121],
    [40,242,242,181,141], [80,341,282,320,240]
  ]) {
    const times=[];
    for (const compressed of [false,true])
      for (const oracle of [false,true]) times.push(await replay(delay,oracle,compressed));
    assert.deepEqual(times,expected);
  }
});
