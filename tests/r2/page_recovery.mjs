import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createPacer} from '../../web/r2/pacing.mjs';
import {demand,compare,periodic} from '../../tools/perf/page_recovery.mjs';

const page=65536,profile='balanced-recovery';
function fixture() {
  let now=0;
  const p=createPacer({profile,clock:()=>now});
  return {...p,at(t){now=t;return p.poll();}};
}

test('idle cadence, ordinary sustained pacing and a lowered rate',()=>{
  const p=fixture();
  assert.equal(p.burst,page);
  assert.equal(createPacer().burst,4*page);
  assert.throws(()=>p.enqueue('large',page+1),RangeError);
  assert.throws(()=>createPacer({profile,maxRate:3*1024*1024}),RangeError);
  for (let i=0;i<40;i++) p.enqueue(String(i),page);
  let now=1000;
  for (let i=0;i<39;i++) {
    const result=p.at(now);
    assert.equal(result.id,String(i));
    p.finish(result.id);
    now+=i<10?25:i<30?34.375:31.25;
    assert.equal(p.poll().wakeAt,now);
  }
  p.setRate(16*page);
  assert.equal(p.at(now).wakeAt,now+31.25);
  assert.equal(p.at(now+31.25).id,'39');
});

test('audio priority, cancellation and retries consume the same permit history',()=>{
  const p=fixture();
  p.enqueue('geometry',page);
  p.enqueue('later',page);
  assert.equal(p.at(500).id,'geometry');
  p.cancel('geometry');
  p.finish('geometry',false);
  p.enqueue('music',page,{priority:'blocking'});
  assert.equal(p.at(501).wakeAt,525);
  assert.equal(p.at(525).id,'music');
  p.finish('music',true);
  p.enqueue('geometry',page);
  assert.equal(p.at(550).id,'later');
  p.finish('later',true);
  assert.equal(p.at(575).id,'geometry');
  p.finish('geometry',true);
  p.enqueue('speculative',page,{priority:'prefetch',expires:3000});
  assert.equal(p.at(600).wakeAt,606.25);
  p.clearHints();
  assert.equal(p.stats().flight,0);
});

test('sliding launch limits hold through long, interrupted and mixed-size transfers',()=>{
  const p=fixture(),issued=[];
  let now=1e6+0.0625;
  for (let i=0;i<12000;i++) {
    if (i%79===0) now+=93.75;
    if (i%353===0) now+=1100;
    if (i%59===0) now+=62.5;
    const bytes=i%37? page:1;
    p.enqueue(String(i),bytes,{priority:i%7?'needed':'blocking'});
    let result=p.at(now);
    if (!result.id) {
      assert.ok(Number.isFinite(result.wakeAt) && result.wakeAt>now);
      now=result.wakeAt;
      result=p.at(now);
    }
    assert.equal(result.id,String(i));
    p.finish(result.id,i%13!==0);
    issued.push(now);
    for (const [prior,ms] of [[4,100],[32,1000],[160,5000],[960,30000]])
      if (i>=prior) assert.ok(now-issued[i-prior]>=ms);
  }
});

test('logical demand retains hit order, shared pages, partial tails and evictions',()=>{
  const one=[-1,'a',page*2,0,page],fill=Array.from({length:2048},(_,i)=>[-1,String(i),page,0,1]);
  assert.deepEqual(demand([one,...fill,[0,'a',page*2,0,page],[1,'a',page*2,0,page],
    [2,'b.mp3',page+37,page-2,39],[3,'b.mp3',page+37,page,37]]),[
    {frame:0,kind:'other',bytes:[page]},
    {frame:2,kind:'music',bytes:[page,37]}
  ]);
});

test('both profiles replay the same 47 outdoor misses with all audio phases',async()=>{
  const url=new URL('../../reports/tes4-1.0.228-cb6aa2fb/page-recovery.json',import.meta.url);
  const {groups,intervals,runs,music,transfers}=JSON.parse(await readFile(url));
  assert.equal(intervals.length,44);
  assert.equal(transfers.count,47);
  for (const row of runs) {
    assert.deepEqual(compare(groups,intervals,row.rtt),row);
    assert.equal(row.trial.bytes,47*page);
    assert.ok(row.trial.maxWaitMs<row.baseline.maxWaitMs);
    assert.ok(row.trial.totalWaitMs<row.baseline.totalWaitMs);
    assert.ok(row.trial.maxMusicMs<=row.baseline.maxMusicMs);
  }
  for (const row of music) {
    assert.deepEqual(periodic(groups,intervals,row.rtt),row);
    assert.equal(row.slower,0);
    assert.ok(row.trial.musicMaxMs<row.baseline.musicMaxMs);
  }
});
