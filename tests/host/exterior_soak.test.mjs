import test from 'node:test';
import assert from 'node:assert/strict';
import {assets} from '../../web/play-assets.mjs';
import {soakTiming,boundaryTiming,pairedFrames,framePages,checkSoakWalk,checkSoakPosition} from './exterior_soak.mjs';

test('an invalid walk aborts before outdoor measurement',()=>{
  const polls=Array.from({length:24},(_,i)=>i+108);
  const check=changes=>checkSoakWalk({hud:100,exterior:{down:108,up:132,end:152,polls,...changes}});
  check({});
  for (const bad of [{interrupted:true},{polls:polls.slice(1)},{polls:polls.with(9,118)},
                     {down:107},{up:131},{end:153}])
    assert.throws(()=>check(bad),/incomplete exterior input before soak/);
  assert.throws(()=>checkSoakWalk({}),/incomplete exterior input/);
});

test('outdoor soak retains the interval between successive windows',()=>{
  const times=Array.from({length:601},(_,i)=>i*50+987);
  const first=soakTiming(times),next=soakTiming([times.at(-1),times.at(-1)+100,times.at(-1)+150]);
  assert.equal(first.intervals,600);
  assert.equal(first.ms,30000);
  assert.equal(first.worst10sFps,20);
  assert.equal(first.fps,20);
  assert.equal(first.low1Fps,20);
  assert.equal(next.longestMs,100);
  assert.equal(next.intervals,2);
  assert.equal(next.p95Ms,100);
  assert.equal(next.low1Fps,10);
  assert.ok(!('frame_ms' in first));
  for (const bad of [[1,2],[3,4,4],[1,NaN,3],[1,3,2]])
    assert.throws(()=>soakTiming(bad),/interval/);
});

test('reports checkpoint overhead separately without hiding later stalls',()=>{
  const times=[901,1101,1131,1336,1376,1411];
  const result=boundaryTiming(times,150,82,47);
  assert.deepEqual(result,{firstMs:200,setupMs:150,readbackMs:82,progressMs:47,
    continuous:soakTiming(times.slice(1))});
  assert.equal(result.continuous.longestMs,205);
  assert.equal(result.continuous.ms+result.firstMs,soakTiming(times).ms);
  for (const args of [[201,0,0],[10,5,6],[1,-1,0],[NaN,0,0],[5,0,Infinity]])
    assert.throws(()=>boundaryTiming(times,...args),/checkpoint timing/);
});

test('soak only switches kernels between frames, resets timing deltas and restores the driver',()=>{
  const normal=()=>-1,driver={run:normal};
  const trial=pairedFrames(driver,{run_prefix:n=>n+1,run:n=>n+2});
  assert.throws(()=>trial.record(1,2,0,0),/incomplete/);
  const order=[];
  for (let i=0;i<10;i++) {
    order.push(driver.run(10));
    driver.run(2);
    trial.record(40+i,700,0.5*i,i);
  }
  assert.deepEqual(order,[11,12,12,11,12,11,11,12,11,12]);
  const {pattern,rows}=trial.take();
  assert.equal(pattern,'ABBABAAB');
  assert.equal(rows.length,10);
  assert.deepEqual(rows[9],[49000,2,700,500,1000]);
  assert.equal(driver.run(2),3);
  trial.record(35,675,1,0);
  assert.deepEqual(trial.take().rows,[[35000,1,675,1000,0]]);
  trial.restore();
  assert.equal(driver.run,normal);
  assert.throws(()=>pairedFrames(driver,{run:normal,run_prefix:normal}),/distinct/);
  const reverse=pairedFrames(driver,{run_prefix:()=>1,run:()=>2},true);
  for (let window=0;window<2;window++) {
    for (const expected of [2,1,1,2,1,2,2,1,2,1]) {
      assert.equal(driver.run(10),expected);
      reverse.record(40,10,0,0);
    }
    assert.equal(reverse.take().pattern,'BAABABBA');
  }
  reverse.restore();
  assert.equal(driver.run,normal);
});

test('frame pages count completed fills once and separate audio from other resources',async()=>{
  const files=['Data/Oblivion - Sounds.bsa','Data\\Oblivion - Voices2.bsa','theme.MP3','texture.dds']
    .map((path,i)=>({path,bytes:i+1}));
  const reader={readPage:async(_,size)=>new Uint8Array(size)};
  const source=assets(files,null,8,undefined,reader);
  const demand=framePages(source);
  assert.throws(()=>framePages(source),/observer/);
  const read=i=>source.readAt(files[i].path,0,files[i].bytes);
  await Promise.all([read(0),read(0),read(1)]);
  demand.record(1,120,80,1);
  await read(0);
  demand.record(2,33,80,1);
  await read(2);
  demand.record(3,40,80,2);
  assert.deepEqual(demand.take(),{received:6,rows:[[1,120000,80000,1000,1,2,0,0],[3,40000,0,1000,0,0,3,0]]});
  await read(3);
  demand.record(4,50,0,0);
  assert.deepEqual(demand.take(),{received:4,rows:[[4,50000,0,0,0,0,0,4]]});
  demand.record(5,100,0,0);
  demand.record(6,100.00001,0,0);
  assert.deepEqual(demand.take().rows.map(r=>r[1]),[100000,100001]);
  demand.close();
  framePages(source).close();
});

test('wake sites retain the winner per wait and reset at each checkpoint',()=>{
  const demand=framePages({receivedBytes:()=>0,observePages:()=>()=>{}});
  const read={thread:2,symbol:'read',site:1,reason:'io'};
  demand.wake(1,1,read);
  demand.wake(2,8,read);
  demand.wake(2,40,{...read,site:2});
  demand.record(2,70,49,0);
  const {wakes}=demand.take();
  assert.deepEqual(wakes.sites,[
    {...read,index:0,count:2,totalUs:9000,maxUs:8000,frame:2},
    {...read,index:1,site:2,count:1,totalUs:40000,maxUs:40000,frame:2}
  ]);
  assert.deepEqual(wakes.slow,[[2,0,8000],[2,1,40000]]);
  assert.deepEqual(demand.take(),{received:0,rows:[]});
});

test('soak rejects accumulated horizontal movement at the first invalid checkpoint',()=>{
  const initial={position:[10,20,1],frame:0},next={position:[16,27,501],frame:1600};
  checkSoakPosition([],initial);
  checkSoakPosition([initial],next);
  const edge={position:[16,28,1],frame:3200};
  assert.throws(()=>checkSoakPosition([initial,next],edge),error=>{
    assert.match(error.message,/invalid outdoor soak position/);
    const info=JSON.parse(error.message.slice(error.message.indexOf('{')));
    assert.deepEqual(info,{checkpoint:2,frame:3200,drift:10,origin:initial.position,
      previous:next.position,position:edge.position});
    return true;
  });
  assert.throws(()=>checkSoakPosition([initial],{position:[10,NaN,0],frame:1}),/position/);
});
