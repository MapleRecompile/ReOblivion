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

test('the slowest interval retains its own awaits, yields and arrivals across reports',()=>{
  const meter=playMetrics(0);
  let received=65536;
  const source={stats:()=>({received,hits:1,pages:2})};
  meter.wait(900);
  meter.present(1000,received);
  assert.equal(meter.sample(1000,source).worst,null);
  meter.yield(3);
  meter.wait(8);
  meter.present(1020,received);
  meter.wait(5);
  meter.sample(2000,source);
  meter.wait(6);
  meter.yield(2.25);
  received+=65536;
  meter.present(2110,received);
  meter.present(2120,received);
  const row=meter.sample(3000,source);
  assert.deepEqual(row.worst,{ms:1090,waitMs:11,yieldMs:2.25,received:65536});
  assert.deepEqual([row.intervals,row.overBudget,row.p99Ms],[3,2,1090]);
  for (let i=1;i<=120;i++) meter.present(2120+i*1000/60,received);
  const later=meter.sample(4120,source);
  assert.deepEqual([later.intervals,later.overBudget,later.p99Ms],[120,0,16.67]);
  assert.deepEqual(later.worst,{ms:16.67,waitMs:0,yieldMs:0,received:0});
});

test('paced sessions report the network budget independently of logical arrivals',()=>{
  const meter=playMetrics(0);
  const pace={rate:2097152,requestPeak1s:65536,cachedBytes:8388608};
  const source={stats:()=>({received:8454144,hits:40,pages:129,pace})};
  const row=meter.sample(1000,source);
  assert.deepEqual(row.pace,pace);
  assert.equal(row.bytesPerSecond,8454144);
});
