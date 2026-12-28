import assert from 'node:assert/strict';
import test from 'node:test';
import {lateBlocks} from '../../tools/perf/spike_blocks.mjs';

test('activate only after the driver threshold, preserve budget and keep the busiest tail',()=>{
  let total=0,limit=Infinity;
  const original=n=>{
    if (total+n>limit) {total=limit;return 2;}
    total+=n;
    return 0;
  };
  const driver={run:original,last:()=>0x400000+(total%5)};
  const probe=lateBlocks(driver,2,2);
  for(let i=0;i<6;i++) assert.equal(driver.run(40),0);
  probe.present(1,91000,34,4);
  assert.equal(probe.result(),undefined);
  for(let i=0;i<4;i++) assert.equal(driver.run(70),0);
  assert.equal(total,520);
  limit=550;
  assert.equal(driver.run(100),2);
  assert.equal(total,550);
  probe.present(2,91200,200,9);
  const peak=probe.result();
  assert.equal(peak.entries,5);
  assert.equal(peak.frame,2);
  assert.ok(peak.samples>0 && peak.samples<=170);
  assert.equal(peak.counts.reduce((n,[,a,b])=>n+a+b,0),peak.samples);
  limit=Infinity;
  for(let i=0;i<4;i++) driver.run(80);
  probe.present(3,117000,60,1);
  for(let i=0;i<20;i++) driver.run(80);
  probe.present(4,117200,200,1);
  assert.equal(probe.result(),peak);
  probe.restore();
  assert.equal(driver.run,original);
});
