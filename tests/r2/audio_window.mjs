import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createPacer} from '../../web/r2/pacing.mjs';
import {replay,periodic} from '../../tools/perf/page_recovery.mjs';

const page=65536,profile='balanced-audio',urgent={priority:'blocking'};

test('blocking pages may spend idle credit, ordinary reads and rate reductions still wait',()=>{
  let now=0;
  const p=createPacer({profile,clock:()=>now});
  assert.throws(()=>createPacer({profile,maxRate:page}),RangeError);
  p.enqueue('first',page,urgent);
  p.enqueue('second',page,urgent);
  assert.equal(p.poll().id,'first');
  p.finish('first');
  assert.equal(p.poll().wakeAt,31.25);
  now=500;
  assert.equal(p.poll().id,'second');
  p.finish('second');
  p.enqueue('other',page);
  assert.equal(p.poll().wakeAt,531.25);
  for (let i=0;i<3;i++) {
    p.enqueue('sound',page,urgent);
    assert.equal(p.poll().id,'sound');
    p.cancel('sound');
    p.finish('sound',false);
  }
  p.enqueue('retry',page,urgent);
  assert.ok(p.poll().wakeAt>600);
  now=601;
  assert.equal(p.poll().id,'retry');
  p.finish('retry');
  p.setRate(16*page);
  p.enqueue('music',page,urgent);
  assert.equal(p.poll().wakeAt,663.5);
  now=663.5;
  assert.equal(p.poll().id,'music');
});

test('mixed urgent pages, partial pages and engine ranges stay within rolling budgets',()=>{
  let now=0;
  const p=createPacer({profile,clock:()=>now}),issued=[];
  for (let i=0;i<1800;i++) {
    if (!(i%73)) now+=375.1;
    const n=[page,512,2*page,page-1,page,16788,4*page,8193][(i*31)%8];
    const key=String(i);
    p.enqueue(key,n,i%7?urgent:{priority:'needed'});
    let permit;
    for (let j=0;j<4;j++) {
      permit=p.poll();
      if (permit.id) break;
      assert.ok(permit.wakeAt>now);
      now=permit.wakeAt;
    }
    assert.equal(permit.id,key);
    p.finish(key,i%11!==0);
    issued.push([now,n]);
    while (now-issued[0][0]>=1000) issued.shift();
    const sum=ms=>issued.reduce((total,[at,bytes])=>total+(now-at<ms?bytes:0),0);
    assert.ok(sum(100)<=4*page);
    assert.ok(sum(1000)<=32*page);
  }
});

test('same exterior request sequence consumes no extra pages and shortens foreground waits',async()=>{
  const {groups,intervals}=JSON.parse(await readFile(new URL(
    '../../reports/tes4-1.0.228-cb6aa2fb/page-recovery.json',import.meta.url)));
  for (const rtt of [5,40,80,150]) {
    const base=replay(groups,intervals,{rtt});
    const next=replay(groups,intervals,{rtt,profile});
    assert.equal(next.bytes,base.bytes);
    assert.equal(next.requests,base.requests);
    assert.ok(next.totalWaitMs<base.totalWaitMs && next.maxWaitMs<base.maxWaitMs);
    assert.ok(next.peaks[0]<=4*page && next.peaks[1]<=32*page);
    const phases=periodic(groups,intervals,rtt,profile);
    assert.equal(phases.slower,0);
    assert.ok(phases.trial.musicMaxMs<=phases.baseline.musicMaxMs);
  }
});
