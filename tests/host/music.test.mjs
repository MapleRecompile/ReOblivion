import test from 'node:test';
import assert from 'node:assert/strict';
import {musicOutput} from '../../web/music.mjs';

// Check scheduling independently of browser decoder latency. The WebCodecs
// acceptance route separately tests real frames from the mounted image.
function fixture(t,destination,defer=false,frame={}) {
  const pending=[];
  function decode(count=pending.length) {
    assert.ok(count<=pending.length);
    for (let i=0;i<count;i++) pending.shift()();
  }
  class Decoder {
    constructor({output}) {this.output=output;}
    configure(config) {assert.equal(config.codec,'mp3');}
    decode() {
      const send=()=>this.output({sampleRate:44100,numberOfChannels:2,numberOfFrames:1152,
        copyTo(dst){dst.fill(0.25);},close(){},...frame});
      if (defer) pending.push(send);
      else send();
    }
    async flush() {decode();}
    close() {this.state='closed';}
  }
  for (const [name,value] of Object.entries({AudioDecoder:Decoder,EncodedAudioChunk:class {}})) {
    const old=Object.getOwnPropertyDescriptor(globalThis,name);
    Object.defineProperty(globalThis,name,{value,configurable:true});
    t.after(()=>{if (old) Object.defineProperty(globalThis,name,old);else delete globalThis[name];});
  }
  const sources=[];
  const ctx={currentTime:0,sampleRate:44100,
    createBuffer(ch,n,rate){return {duration:n/rate,copyToChannel(){}};},
    createGain(){return {gain:{setValueAtTime(){},setTargetAtTime(){}},connect(to){assert.equal(to,destination);},disconnect(){}};},
    createBufferSource() {
      const source={connect(){},disconnect(){},stop(){this.stopped=true;},
        start(time,skip){Object.assign(this,{time,skip});}};
      sources.push(source);return source;
    }};
  const mixer=musicOutput(ctx,destination);
  const signal=(type,extra)=>mixer.receive({id:3,type,...extra});
  const packet=n=>new Uint8Array(626*n);
  signal('open',{volume:0});
  return {ctx,mixer,sources,signal,packet,decode};
}

test('decoded stereo samples keep their sign, channel and full peak across packet tails',async t=>{
  const planes=[Float32Array.of(0,-0,0.25,-0.75),Float32Array.of(-1.5,0,0,0.5)];
  let closed=0;
  const {ctx,mixer,signal,packet}=fixture(t,undefined,false,{
    copyTo(dst,{planeIndex,format}){
      assert.equal(format,'f32-planar');
      dst.fill(0);
      dst.set(planes[planeIndex]);
    },
    close(){closed++;}
  });
  const copies=[];
  ctx.createBuffer=(channels,n,rate)=>({duration:n/rate,
    copyToChannel(data,c){copies.push([c,data.slice()]);}});
  signal('data',{bytes:packet(13),start:0});
  const stats=await mixer.finish();
  assert.equal(closed,13);
  assert.equal(stats.decoded,13*1152);
  assert.equal(stats.nonzero,13*4);
  assert.equal(stats.peak,1.5);
  assert.deepEqual(copies.map(([c,d])=>[c,d.length]),[[0,13824],[1,13824],[0,1152],[1,1152]]);
  for (const [c,data] of copies) {
    const expected=new Float32Array(data.length);
    for (let i=0;i<data.length;i+=1152) expected.set(planes[c],i);
    assert.deepEqual(data,expected);
  }
  signal('close');
});

for (const invalid of [NaN,Infinity,-Infinity]) {
  test('reject '+invalid+' with only the valid stereo prefix counted',async t=>{
    let closed=0;
    const {mixer,signal,packet,sources}=fixture(t,undefined,false,{
      copyTo(dst,{planeIndex}){dst.set(planeIndex?[0,-0.75,invalid,1]:[0.25,0,-0]);},
      close(){closed++;}
    });
    signal('run');
    signal('data',{bytes:packet(1),start:0});
    await assert.rejects(mixer.finish(),/invalid music sample/);
    const {decoded,nonzero,peak}=mixer.stats();
    assert.deepEqual({decoded,nonzero,peak,closed},{decoded:0,nonzero:2,peak:0.75,closed:1});
    assert.equal(sources.length,0);
    mixer.close();
  });
}

test('music scheduling bridges guest stalls and keeps only the unplayed part after pause',async t=>{
  const {ctx,mixer,sources,signal,packet}=fixture(t,{master:true});
  signal('data',{bytes:packet(24),start:0});
  assert.equal(sources.length,0);
  signal('run');
  assert.equal(sources.length,2);
  const length=12*1152/44100;
  assert.equal(sources[1].time,sources[0].time+length);
  ctx.currentTime=sources[0].time+0.1;
  signal('pause');
  assert.ok(sources.every(x=>x.stopped));
  ctx.currentTime+=5;
  signal('run');
  assert.ok(Math.abs(sources[2].skip-0.1)<1e-6);
  assert.ok(Math.abs(sources[3].time-sources[2].time-length+0.1)<1e-6);
  sources[0].onended();
  assert.throws(()=>signal('data',{start:0,bytes:packet(1)}),/non-contiguous/);
  signal('data',{bytes:packet(6),start:24*1152,last:true});
  const report=await mixer.finish();
  assert.equal(report.decoded,30*1152);
  assert.equal(report.underruns,0);
  assert.equal(sources.length,5);
  assert.equal(sources[4].buffer.duration,length/2);
  signal('close');
  assert.ok(sources.every(x=>x.stopped));
});

test('pausing during starvation never discards delayed samples or a partial batch',async t=>{
  const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
  signal('run');
  signal('data',{bytes:packet(24),start:0});
  decode(14);
  assert.equal(sources.length,1);
  ctx.currentTime=2;
  sources[0].onended();
  signal('pause');
  decode(10);
  ctx.currentTime=3;
  signal('run');
  assert.equal(sources.length,2);
  assert.equal(sources[1].skip,0);
  assert.equal(sources[1].time,3.08);
  assert.equal((await mixer.finish()).decoded,24*1152);
  signal('close');
});

test('live underrun snapshots do not flush the decoder or reset the music clock',t=>{
  const {ctx,mixer,sources,signal,packet}=fixture(t);
  signal('run');
  signal('data',{bytes:packet(12),start:0});
  const previous=mixer.stats();
  ctx.currentTime=3;
  signal('data',{bytes:packet(12),start:12*1152});
  const snapshot=mixer.stats();
  assert.equal(snapshot.underruns,1);
  assert.equal(snapshot.firstLate.decodeLagMs,0);
  assert.equal(snapshot.firstLate.packetGapMs,3000);
  assert.equal(snapshot.firstLate.sample,12*1152);
  assert.equal(snapshot.maxLateMs,Math.ceil(1000*(3-0.08-12*1152/44100)));
  assert.equal(previous.underruns,0);
  assert.equal(sources[1].time,3.04);
  signal('close');
});

for (const side of ['baseline','trial']) {
  test('outdoor '+side+' page delay keeps a 90 second music schedule fed',async t=>{
    const {readFile}=await import('node:fs/promises');
    const report=new URL('../../reports/tes4-1.0.228-cb6aa2fb/page-recovery.json',import.meta.url);
    const {music}=JSON.parse(await readFile(report));
    const worst=Math.max(...music.map(row=>row[side].musicMaxMs));
    const {ctx,mixer,signal,packet}=fixture(t);
    // Charge every refill both the measured worst Chrome frame and the
    // longest simulated music service from the 5–150 ms phase sweeps.
    // The first packet arrives before IMediaControl.Run.
    const packetFrames=104,step=packetFrames*1152,packets=37;
    for (let i=0;i<packets;i++) {
      const start=i*step;
      if (i) ctx.currentTime=Math.max(ctx.currentTime,start/44100-6)+(470.2+worst)/1000;
      signal('data',{bytes:packet(packetFrames),start,last:i===packets-1});
      if (!i) signal('run');
    }
    assert.ok(ctx.currentTime>=90);
    const stats=await mixer.finish();
    assert.equal(stats.decoded,packets*step);
    assert.equal(stats.underruns,0);
    signal('close');
  });
}

test('decoded audio at a 64 KiB page boundary bridges a delayed refill before the next full batch',async t=>{
  const {ctx,mixer,sources,signal,packet}=fixture(t);
  signal('run');
  signal('data',{bytes:packet(104),start:0});
  // Eight complete buffers plus the eight-frame tail, already scheduled.
  assert.equal(sources.length,9);
  const at=frames=>0.08+frames*1152/44100;
  for (let i=0;i<7;i++) {
    ctx.currentTime=at((i+1)*12);
    sources[i].onended();
  }
  // Arrive past the 96-frame boundary but with four frames still available.
  ctx.currentTime=at(100);
  signal('data',{bytes:packet(24),start:104*1152,last:true});
  const report=await mixer.finish();
  assert.equal(report.underruns,0);
  assert.equal(report.decoded,128*1152);
  assert.equal(sources[8].time,at(96));
  assert.equal(sources[8].buffer.duration,8*1152/44100);
  assert.equal(sources[9].time,at(104));
  assert.equal(sources.reduce((n,s)=>n+Math.round(s.buffer.duration*44100),0),report.decoded);
  signal('close');
});

test('stale end callbacks after resume cannot release or duplicate the current packet tail',async t=>{
  const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
  signal('run',{delay:{run:0.09,recovery:0.05}});
  signal('data',{bytes:packet(56),start:0});
  decode(44);
  assert.equal(sources.length,3);
  assert.equal(sources[0].time,0.09);
  ctx.currentTime=0.1;
  signal('pause');
  ctx.currentTime=2;
  signal('run');
  assert.equal(sources.length,6);
  for (const source of sources.slice(0,3)) source.onended();
  assert.equal(sources.length,6);
  ctx.currentTime=sources[4].time;
  sources[3].onended();
  assert.equal(sources.length,7);
  assert.equal(sources.at(-1).buffer.duration,8*1152/44100);
  ctx.currentTime=4;
  decode(12);
  assert.equal(sources.at(-1).time,4.05);
  const stats=await mixer.finish();
  assert.equal(stats.underruns,1);
  assert.equal(stats.decoded,56*1152);
  signal('close');
});

for (const blocked of ['window','decoder']) {
  test('packet tails bridge a late refill despite delayed '+blocked+' callbacks',async t=>{
    const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
    const at=frames=>0.08+frames*1152/44100;
    signal('run');
    signal('data',{bytes:packet(104),start:0});
    if (blocked==='window') {
      // The audio thread advances normally while onended callbacks are backlogged.
      decode();
    } else {
      // The decoder has no spare samples yet when only two clips remain.
      decode(96);
      for (let i=0;i<6;i++) {
        ctx.currentTime=at(12*(i+1));
        sources[i].onended();
      }
      ctx.currentTime=at(80);
      decode();
      ctx.currentTime=at(84);
      sources[6].onended();
    }
    ctx.currentTime=at(100);
    signal('data',{bytes:packet(105),start:104*1152,last:true});
    const stats=await mixer.finish();
    assert.equal(stats.underruns,0);
    assert.equal(stats.decoded,209*1152);
    let total=0;
    for (const {time,buffer} of sources) {
      assert.equal(Math.round((time-0.08)*44100),total);
      total+=Math.round(buffer.duration*44100);
    }
    assert.equal(total,stats.decoded);
    signal('close');
  });
}

test('arrival exactly at the next audio frame cannot become a 40 ms recovery gap from roundoff',t=>{
  const {ctx,mixer,sources,signal,packet}=fixture(t);
  signal('run');
  signal('data',{bytes:packet(24),start:0});
  ctx.currentTime=(3528+24*1152)/ctx.sampleRate;
  assert.ok(0.08+24*1152/44100<ctx.currentTime);
  signal('data',{bytes:packet(12),start:24*1152});
  assert.equal(mixer.stats().underruns,0);
  // An urgent packet may now span a bridge and a tail. Check the start
  // of the packet and every subsequent sample boundary.
  let next=3528+24*1152;
  for (const source of sources.slice(2)) {
    assert.equal(Math.round(source.time*ctx.sampleRate),next);
    next+=Math.round(source.buffer.duration*ctx.sampleRate);
  }
  assert.equal(next,3528+36*1152);
  signal('close');
});

test('queued packet boundaries stay sample-aligned with at most one extra node per page',async t=>{
  const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
  let submitted=0;
  signal('run');
  for (let i=0;i<24;i++) {
    const frames=104+i%2;
    signal('data',{bytes:packet(frames),start:submitted});
    submitted+=frames*1152;
  }
  decode();
  assert.equal(sources.length,24*9);
  let frame=3528;
  for (const {time,buffer} of sources) {
    const difference=time*ctx.sampleRate-frame;
    assert.ok(difference>=0 && difference<=2*Number.EPSILON*frame);
    frame+=Math.round(buffer.duration*44100);
  }
  assert.equal(frame-3528,submitted);
  assert.equal((await mixer.finish()).underruns,0);
  signal('close');
});

test('preserve genuine fractional sample times on a 48 kHz device',t=>{
  const {ctx,sources,signal,packet}=fixture(t);
  ctx.sampleRate=48000;
  signal('run');
  signal('data',{bytes:packet(24),start:0});
  const scheduled=0.08+12*1152/44100;
  assert.ok(!Number.isInteger(scheduled*ctx.sampleRate));
  assert.equal(sources[1].time,scheduled);
  signal('close');
});

test('asynchronous start reports the initial wait separately from playback starvation',t=>{
  const {ctx,mixer,sources,signal,packet}=fixture(t);
  ctx.currentTime+=0.263;
  signal('data',{bytes:packet(12),start:0,asyncStart:true,readMs:263});
  assert.equal(sources.length,0);
  signal('run');
  assert.equal(sources.length,1);
  assert.equal(mixer.stats().asyncStarts,1);
  assert.equal(mixer.stats().maxStartReadMs,263);
  assert.equal(mixer.stats().underruns,0);
  assert.throws(()=>signal('data',{bytes:packet(12),start:12*1152,asyncStart:true}),/unexpected async/);
});

for (const blocked of ['decoder','window']) {
  test('partial packet bridges the last scheduled clip with delayed '+blocked+' callbacks',async t=>{
    const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
    const at=frames=>0.08+frames*1152/44100;
    signal('run');
    signal('data',{bytes:packet(104),start:0});
    decode(36);
    assert.equal(sources.length,3);
    if (blocked==='decoder') {
      // No partial batch when the queue first shrinks to two clips.
      ctx.currentTime=at(12);
      sources[0].onended();
      ctx.currentTime=at(20);
      decode(4);
      ctx.currentTime=at(24);
      sources[1].onended();
      ctx.currentTime=at(38);
    } else {
      // No end callbacks at all. One frame arrives with 10 ms left.
      ctx.currentTime=at(36)-0.010;
      decode(1);
      ctx.currentTime=at(36)+0.010;
    }
    decode();
    const stats=await mixer.finish();
    assert.equal(stats.underruns,0);
    assert.equal(stats.decoded,104*1152);
    let total=0;
    for (const {time,buffer} of sources) {
      assert.equal(Math.round((time-0.08)*44100),total);
      total+=Math.round(buffer.duration*44100);
    }
    assert.equal(total,stats.decoded);
    signal('close');
  });
}

test('an isolated decoder frame at the exact rounded boundary bridges to the next batch',async t=>{
  const {ctx,mixer,sources,signal,packet,decode}=fixture(t,undefined,true);
  signal('run');
  signal('data',{bytes:packet(36),start:0});
  decode(24);
  ctx.currentTime=(3528+24*1152)/ctx.sampleRate;
  assert.ok(0.08+24*1152/44100<ctx.currentTime);
  decode(1);
  ctx.currentTime+=0.010;
  decode();
  assert.equal((await mixer.finish()).underruns,0);
  assert.equal(Math.round(sources[2].time*ctx.sampleRate),3528+24*1152);
  assert.equal(sources[2].buffer.duration,1152/44100);
  signal('close');
});
