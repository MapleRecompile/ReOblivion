// Rebuild the play worker's 2048-page LRU in logical request order.
// Only aggregate packet sizes and frame positions leave the local capture.
import {readFile} from 'node:fs/promises';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
import {createPacer} from '../../web/r2/pacing.mjs';

const page=65536,packetMs=page*1000/24000;
export function demand(rows) {
  const cache=new Map(),groups=[];
  for (const [frame,path,total,offset,size] of rows) {
    assert.ok(offset>=0 && size>=0 && size<=2*page && offset+size<=total);
    const bytes=[];
    for (let p=Math.floor(offset/page);p*page<offset+size;p++) {
      const key=path.toLowerCase()+'/'+p;
      if (!cache.delete(key)) {
        if (cache.size>=2048) cache.delete(cache.keys().next().value);
        bytes.push(Math.min(page,total-p*page));
      }
      cache.set(key,true);
    }
    if (frame<0 || frame>=44 || !bytes.length) continue;
    const kind=/\.mp3$/i.test(path)?'music':/oblivion - sounds\.bsa$/i.test(path)?'sound':'other';
    groups.push({frame,kind,bytes});
  }
  return groups;
}

export function replay(groups,intervals,{pageRecovery=false,rtt=5,musicPhase,profile=pageRecovery?'balanced-recovery':'balanced'}={}) {
  assert.ok(rtt>0 && Number.isFinite(rtt));
  let now=0,nextMusic=musicPhase??Infinity;
  const pacer=createPacer({profile,clock:()=>now});
  const active=new Map(),jobs=new Map(),issued=[],music=[],waits=[];
  let due=0,serial=0;
  function request(kind,bytes) {
    const id=String(++serial);
    jobs.set(id,{kind,at:now});
    if (kind!=='music') due++;
    assert.ok(pacer.enqueue(id,bytes,{priority:kind==='other'?'needed':'blocking'}));
  }
  function advance(target) {
    for (;;) {
      for (const [id,end] of active) if (end<=now) {
        active.delete(id);
        pacer.finish(id,true);
        const job=jobs.get(id);
        jobs.delete(id);
        if (job.kind==='music') music.push(now-job.at);
        else due--;
      }
      if (nextMusic<=now) {
        request('music',page);
        nextMusic+=packetMs;
      }
      const permit=pacer.poll();
      if (permit.id) {
        issued.push({at:now,bytes:permit.bytes});
        active.set(permit.id,now+rtt);
        continue;
      }
      if (!due && (target===null || (target===Infinity?!jobs.size:target<=now))) break;
      const next=Math.min(target??Infinity,nextMusic,permit.wakeAt??Infinity,...active.values());
      assert.ok(Number.isFinite(next) && next>now,'stalled transport');
      now=next;
    }
  }
  for (let i=0;i<intervals.length;i++) {
    const start=now;
    for (const g of groups) {
      if (g.frame!==i || (musicPhase!==undefined && g.kind==='music')) continue;
      for (const bytes of g.bytes) request(g.kind,bytes);
      // The guest waits for all pages of one requested range. Background
      // music never waits on a guest import in this model.
      advance(null);
    }
    waits.push(now-start);
    advance(now+intervals[i]);
  }
  nextMusic=Infinity;
  advance(Infinity);
  const peak=ms=>Math.max(0,...issued.map(({at},i)=>issued.slice(0,i+1)
    .reduce((s,row)=>s+(at-row.at<ms?row.bytes:0),0)));
  const round=n=>Math.round(n*1000)/1000;
  return {requests:issued.length,bytes:issued.reduce((s,row)=>s+row.bytes,0),
    peaks:[100,1000,5000].map(peak),totalWaitMs:round(waits.reduce((a,b)=>a+b,0)),
    maxWaitMs:round(Math.max(...waits)),music:music.length,maxMusicMs:round(Math.max(0,...music)),
    waits:waits.map(round)};
}

export function compare(groups,intervals,rtt) {
  const baseline=replay(groups,intervals,{rtt});
  const trial=replay(groups,intervals,{rtt,pageRecovery:true});
  assert.equal(baseline.bytes,trial.bytes);
  assert.equal(baseline.requests,trial.requests);
  return {rtt,baseline,trial};
}
// Vary the phase of the 192 kb/s soundtrack independently of the
// fast-forwarded Node trace. No packet is charged to foreground wait.
export function periodic(groups,intervals,rtt,candidate='balanced-recovery') {
  const scenarios=Array.from({length:128},(_,i)=>['balanced',candidate].map(profile=>
    replay(groups,intervals,{rtt,profile,musicPhase:i*packetMs/128})));
  const max=(side,k)=>Math.max(...scenarios.map(pair=>pair[side][k]));
  const summarize=side=>({musicMaxMs:max(side,'maxMusicMs'),maxWaitMs:max(side,'maxWaitMs'),
    maxTotalMs:max(side,'totalWaitMs')});
  return {rtt,samples:scenarios.length,baseline:summarize(0),trial:summarize(1),
    slower:scenarios.filter(([a,b])=>a.totalWaitMs<b.totalWaitMs).length};
}
if (process.argv[1]===fileURLToPath(import.meta.url)) {
  const [reads,walk]=await Promise.all(process.argv.slice(2,4).map(async f=>JSON.parse(await readFile(f))));
  const intervals=walk.sample.frames.map(r=>r.elapsedUs/1000);
  assert.equal(intervals.length,44);
  const groups=demand(reads);
  const times=[5,40,80,150];
  const runs=times.map(rtt=>compare(groups,intervals,rtt));
  const music=times.map(rtt=>periodic(groups,intervals,rtt));
  console.log(JSON.stringify({wasm:walk.wasm,rawRequests:reads.length,groups,intervals,runs,music},null,2));
}
