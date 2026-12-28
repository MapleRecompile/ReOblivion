import assert from 'node:assert/strict';
import test from 'node:test';
import {batchPoll} from '../../web/play-poll.mjs';

test('bounded player polls surface every Present and wait without changing yield turns',()=>{
  let current=0;
  const events=new Map([[5,'io'],[2048,'Present'],[2100,'wait'],[4031,'Present']]);
  const batch=batchPoll({
    pollBatch(limit,budget,p) {
      assert.equal(budget,65536);
      p.count=0;
      while(p.count<Math.min(limit,32)) {
        p.count++;
        const event=events.get(current++);
        if (event) return event;
      }
    }
  });
  const hits=[],checks=[];
  for (let i=0;i<=4096;i++) {
    const event=batch.next(i);
    i+=batch.count-1;
    if (event) hits.push([i,event]);
    if (!(i%2048)) checks.push(i);
  }
  assert.deepEqual(hits,[...events]);
  assert.deepEqual(checks,[0,2048,4096]);
  assert.equal(current,4097);
});

test('a sparse 2048-turn window cools down for seven complete windows',()=>{
  let single=0,multi=0;
  const batch=batchPoll({
    poll(budget) {assert.equal(budget,65536);single++;return 'single';},
    pollBatch(limit,budget,p) {multi++;p.count=1;return 'batch';}
  });
  for (let i=0;i<=8*2048;i++)
    assert.equal(batch.next(i),i<=2048?'batch':'single');
  assert.equal(multi,2049);
  assert.equal(single,7*2048);
  assert.equal(batch.next(8*2048+1),'batch');
  const broken=batchPoll({pollBatch(limit,budget,p){p.count=limit+1;}});
  assert.throws(()=>broken.next(0),/boundary/);
});
