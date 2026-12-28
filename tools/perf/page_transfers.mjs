// Play loader and transport, wall-clock timers, local image supplying
// versioned pages. No external I/O or guest block execution during replay.
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {setTimeout as delay} from 'node:timers/promises';
import assert from 'node:assert/strict';
import {assets} from '../../web/play-assets.mjs';
import {pacedReader} from '../../web/play-pacing.mjs';
import {imageProfile} from '../profile_source.mjs';
import {demand} from './page_recovery.mjs';

const [readsFile,walkFile]=process.argv.slice(2);
const rows=JSON.parse(await readFile(readsFile));
const intervals=JSON.parse(await readFile(walkFile)).sample.frames.map(f=>f.elapsedUs/1000);
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE);
const page=65536,limit=2048;
const key=(name,i)=>name+'/'+i;
const prior=new Map(),warm=new Map(),files=[];
const groups=demand(rows),count=groups.reduce((s,g)=>s+g.bytes.length,0);
const expected=groups.reduce((s,g)=>s+g.bytes.reduce((a,b)=>a+b,0),0);
// Only seed the surviving cache entries used during the test. The union
// of these entries and all misses must fit into the same LRU.
for (const [frame,path,bytes,offset,size] of rows) {
  if (frame>=44) continue;
  if (frame>=0 && !files.some(f=>f.path===path)) {
    assert.equal(mount.stat(path).bytes,bytes);
    files.push({path,bytes});
  }
  for (let p=Math.floor(offset/page);p*page<offset+size;p++) {
    const id=key(path,p);
    if (frame<0) {
      prior.delete(id);
      if (prior.size>=limit) prior.delete(prior.keys().next().value);
      prior.set(id,true);
    } else if (prior.has(id)) warm.set(id,[path,p*page,Math.min(page,bytes-p*page)]);
  }
}
assert.ok(warm.size+count<limit);
async function local(file,index) {
  const h=mount.open(file.path);
  try { return await mount.readAt(h,index*page,Math.min(page,file.bytes-index*page)); }
  finally {mount.close(h);}
}
const payloads=[];
async function run(profile) {
  const launches=[];
  let active=false;
  const reader=pacedReader(async url=>{
    const [,i,p]=url.match(/^\/asset\/(\d+)\/(\d+)$/);
    launches.push(url);
    await delay(5);
    const bytes=await local(files[i],Number(p));
    return new Response(bytes,{headers:{'content-length':String(bytes.length)}});
  },undefined,{profile,probeCache:false});
  const source=assets(files,undefined,limit,undefined,{windowPages:3,stats:reader.stats,
    readPage(url,n,path) {
      if (active) return reader.readPage(url,n,path);
      const [,i,p]=url.match(/^\/asset\/(\d+)\/(\d+)$/);
      return local(files[i],Number(p));
    }});
  for (const args of warm.values()) await source.readAt(...args);
  active=true;
  const waits=[],music=[],completed=[],bodies=[];
  for (let i=0;i<intervals.length;i++) {
    let ms=0;
    for (const [f,path,,offset,size] of rows) {
      if (f!==i) continue;
      const start=performance.now();
      const read=source.readAt(path,offset,size);
      bodies.push(read);
      if (/\.mp3$/i.test(path)) {
        music.push(read.then(()=>completed.push(performance.now()-start)));
      } else {
        await read;
        ms+=performance.now()-start;
      }
    }
    waits.push(ms);
    await delay(intervals[i]);
  }
  await Promise.all(music);
  const hash=createHash('sha256');
  for (const data of await Promise.all(bodies)) hash.update(data);
  payloads.push({hash:hash.digest('hex'),urls:launches.sort()});
  assert.deepEqual(payloads.at(-1),payloads[0]);
  const {pace}=source.stats();
  assert.equal(pace.requests,count);
  assert.equal(pace.arrived,expected);
  assert.equal(pace.flight+pace.cancelled,0);
  const round=x=>Math.round(x*1000)/1000;
  return {profile,waitMs:round(waits.reduce((s,v)=>s+v,0)),maxWaitMs:round(Math.max(...waits)),
    audioReadMaxMs:round(Math.max(...completed)),peaks:['100ms','1s','5s'].map(w=>
      [pace['requestPeak'+w],pace['arrivalPeak'+w]]),
    waits:waits.map(round)};
}
const results=[];
for (const tag of 'ABBA') results.push(await run(tag==='A'?'balanced':'balanced-recovery'));
console.log(JSON.stringify({count,bytes:expected,seeded:warm.size,results},null,2));
