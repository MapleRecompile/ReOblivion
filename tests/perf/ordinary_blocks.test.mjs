import assert from 'node:assert/strict';
import test from 'node:test';
import {ordinaryBlocks} from '../../tools/perf/ordinary_blocks.mjs';

test('only complete ordinary frames contribute to the matching time window',()=>{
  let total=0,pc=0,limit=Infinity;
  const original=n=>{
    if(total+n>limit) {total=limit;return 2;}
    total+=n;
    return 0;
  };
  const driver={run:original,last:()=>pc};
  const probe=ordinaryBlocks(driver,2,2);
  driver.run(200);
  probe.present(1,5000);
  pc=17;
  driver.run(200);
  probe.present(2,5100);
  assert.equal(probe.result(),undefined);
  pc=23;
  for(let i=0;i<3;i++) driver.run(200);
  probe.present(3,5300);
  driver.run(100);
  probe.present(4,20001);
  driver.run(200);
  probe.present(5,35000);
  assert.equal(total,1300);
  pc=10;
  limit=1400;
  assert.equal(driver.run(200),2);
  assert.equal(total,1400);
  probe.present(6,35100);
  pc=17;
  limit=Infinity;
  driver.run(100);
  probe.present(7,50000);
  const {windows,counts}=probe.result();
  assert.deepEqual(windows.map(w=>[w.frames,w.entries,w.skipped]),[[1,1,2],[2,2,0]]);
  assert.deepEqual(counts.map(([id])=>id),[10,17]);
  assert.equal(counts[0][1],0);
  assert.ok(counts[0][2]>0 && counts[1][2]>0 && counts[1][1]>0);
  for(let i=0;i<2;i++) assert.equal(windows[i].samples,counts[0][i+1]+counts[1][i+1]);
  assert.throws(()=>probe.present(8,49999),/monotone/);
  probe.restore();
  assert.equal(driver.run,original);
});
