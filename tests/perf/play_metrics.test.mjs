import test from 'node:test';
import assert from 'node:assert/strict';
import {playMetrics} from '../../web/play-metrics.mjs';

test('interactive metrics keep a bounded P95 and measure actual page arrivals over wall time',()=>{
  const meter=playMetrics(0);
  let received=65536;
  const source={stats:()=>({received,hits:1,pages:2})};
  assert.equal(meter.sample(500,source),undefined);
  assert.equal(meter.sample(2000,source).bytesPerSecond,32768);
  meter.present(2100);
  assert.equal(meter.sample(2100,source).p95Ms,null);
  assert.equal(meter.sample(3100,source).fps,0);
  received+=65536;
  meter.present(4100);
  const second=meter.sample(4100,source);
  assert.deepEqual([second.frames,second.p95Ms,second.bytesPerSecond],[2,2000,65536]);
  for (let i=1;i<=120;i++) meter.present(4100+i*20);
  const last=meter.sample(6500,source);
  assert.deepEqual([last.fps,last.p95Ms,last.bytesPerSecond],[50,20,0]);
});
