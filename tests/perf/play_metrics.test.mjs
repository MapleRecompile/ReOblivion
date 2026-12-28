import test from 'node:test';
import assert from 'node:assert/strict';
import {frameMetrics} from '../../tools/perf/metrics.mjs';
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

test('interactive worst 10s agrees with full event replay including stalls between reports',()=>{
  const source={stats:()=>({received:0,hits:0,pages:0})};
  for(const gap of [0,15,1500,11000]) {
    const meter=playMetrics(0);
    const events=[];
    for(let n=0;n<=1320;n++) {
      const present=50000+n*1000/60+(n>730?gap:0);
      events.push({present,visibleFrame:n});
      meter.present(present);
    }
    const end=events.at(-1).present;
    const row=meter.sample(end,source);
    assert.equal(row.worst10sFps,frameMetrics({frames:{events},start:50000,end}).worst10sFps);
    assert.equal(row.last10sFps,events.filter(e=>e.present>end-10000+1e-7).length/10);
    assert.equal(row.low1Fps,60);
  }
});

test('use the mean of the two slowest intervals for 120 samples, expire old timestamps on wrap',()=>{
  const meter=playMetrics(0),source={stats:()=>({received:0,hits:0,pages:0})};
  for(let i=0;i<=9000;i++) meter.present(20*i);
  meter.present(180040);
  meter.present(180100);
  const row=meter.sample(180100,source);
  assert.equal(row.low1Fps,20);
  assert.equal(row.last10sFps,49.7);
  assert.equal(row.worst10sFps,49.7);
});

test('parallel read counts reach the page only in the selected window mode',()=>{
  const meter=playMetrics(0);
  const source={stats:()=>({received:0,hits:0,pages:0})};
  assert.equal(Object.hasOwn(meter.sample(1000,source),'readWindow'),false);
  const readWindow={width:3,batches:20,overlapped:3};
  const row=meter.sample(2000,{stats:()=>({...source.stats(),readWindow})});
  assert.deepEqual(row.readWindow,readWindow);
});

test('a stalled game ages out old submissions even with no subsequent Present',()=>{
  const source={stats:()=>({received:0,hits:0,pages:0})};
  const meter=playMetrics(0);
  for(let n=0;n<=600;n++) meter.present(n*1000/60);
  for(const [now,expected] of [[10000,60],[15000,30],[21000,0]]) {
    const row=meter.sample(now,source);
    assert.equal(row.last10sFps,expected);
    assert.equal(row.worst10sFps,expected);
  }
  meter.present(22000);
  assert.equal(meter.sample(22000,source).worst10sFps,0);
  const first=playMetrics(0);
  assert.equal(first.sample(12000,source).last10sFps,undefined);
  first.present(12100);
  assert.equal(first.sample(22100,source).last10sFps,0);
});

test('synchronous resource bytes are separate from the network meter',()=>{
  const resident={reads:37,bytes:78196};
  const meter=playMetrics(0);
  meter.present(1000);
  const row=meter.sample(1000,{stats:()=>({received:65536,hits:82,pages:1,resident})});
  assert.deepEqual(row.resident,resident);
  assert.equal(row.bytesPerSecond,65536);
});

test('page throughput excludes engine, HTTP hits and persistent reads even at first Present',()=>{
  const meter=playMetrics(0);
  const pace={arrived:18052,engine:{requested:18052},cachedBytes:1000,disk:{bytes:2000}};
  const source={stats:()=>({received:pace.arrived-18052+pace.cachedBytes+pace.disk.bytes,pace})};
  meter.present(500);
  const first=meter.sample(500,source);
  assert.equal(first.bytesPerSecond,6000);
  assert.equal(first.pageNetworkBytes,0);
  assert.equal(first.networkBytesPerSecond,0);
  pace.arrived+=65536;
  pace.disk.bytes+=65536;
  const next=meter.sample(2500,source);
  assert.equal(next.pageNetworkBytes,65536);
  assert.equal(next.networkBytesPerSecond,32768);
  assert.equal(next.bytesPerSecond,65536);
  assert.equal(meter.sample(3500,source).networkBytesPerSecond,0);
  const plain=playMetrics(0).sample(1000,{stats:()=>({received:12,pace:{arrived:12}})});
  assert.equal(plain.pageNetworkBytes,12);
  assert.equal(plain.networkBytesPerSecond,12);
});

test('the worst frame reports its longest individual wake, without retaining live promises',()=>{
  const meter=playMetrics(0);
  const source={stats:()=>({received:0})};
  const io={symbol:'read',thread:2,site:16,reason:'io'};
  meter.wait(1000,io);
  meter.present(1100);
  meter.wait(70.567,{...io,ready:Promise.resolve()});
  meter.wait(5,{...io,symbol:'other'});
  meter.present(1200);
  meter.wait(80,{...io,symbol:'after'});
  meter.present(1290);
  const row=meter.sample(1300,source);
  assert.deepEqual(row.worst.wake,{...io,ms:70.57});
  assert.equal(row.worst.waitMs,75.57);
  for (let i=1;i<=120;i++) meter.present(1290+i*20);
  assert.equal(meter.sample(3700,source).worst.wake,undefined);
});
