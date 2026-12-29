import test from 'node:test';
import assert from 'node:assert/strict';
import {voiceMix,audioOutput} from '../../web/audio.mjs';

test('3D pan, distance attenuation and head-relative listener mode',()=>{
  const spatial={Position:[11,0,0],MinDistance:[2],MaxDistance:[8],Mode:[0],
    ear:{Orientation:[0,0,1,0,1,0],Position:[7,0,0],RolloffFactor:[1]}};
  const mix=()=>voiceMix({spatial,volume:0,pan:0});
  assert.deepEqual(mix(),{gain:0.5,pan:1});
  spatial.ear.Orientation[2]=-1;
  assert.deepEqual(mix(),{gain:0.5,pan:-1});
  spatial.Mode=[1];
  assert.deepEqual(mix(),{gain:0.25,pan:1});
  spatial.Mode=[2];
  assert.deepEqual(mix(),{gain:1,pan:0});
  assert.equal(voiceMix({volume:-10000,pan:0}).gain,0);
});

function context() {
  const sources=[];
  const param=()=>({setValueAtTime(v){this.value=v;},setTargetAtTime(v){this.value=v;},cancelScheduledValues(){}});
  const link={connect:next=>next,disconnect(){}};
  return {sources,currentTime:0,destination:{},
    createBuffer(channels,n,sampleRate) {
      const planes=Array.from({length:channels},()=>new Float32Array(n));
      return {sampleRate,getChannelData:i=>planes[i]};
    },
    createBufferSource() {
      const node={...link,playbackRate:param(),start(t,offset){this.offset=offset;},stop(t){this.until=t;}};
      sources.push(node);
      return node;
    },
    createGain:()=>({...link,gain:param()}),
    createStereoPanner:()=>({...link,pan:param()})};
}

test('mono and stereo PCM16 use only the requested byte range and preserve signed extrema',()=>{
  const ctx=context(),sink=audioOutput(ctx);
  const samples=Int16Array.of(9,-32768,32767,-1,0,1,-16384,7);
  const pcm=new Uint8Array(samples.buffer,2,12);
  for (const channels of [1,2]) {
    sink.receive({type:'play',id:channels,pcm,bits:16,channels,
      offset:1,volume:0,pan:0,frequency:44100,rate:44100,loop:false});
    const {buffer,offset}=ctx.sources.at(-1);
    assert.equal(offset,1/44100);
    for (let c=0;c<channels;c++) {
      const expected=Array.from(samples.slice(1,-1)).filter((_,i)=>i%channels===c);
      assert.deepEqual([...buffer.getChannelData(c)],expected.map(x=>x/32768));
    }
  }
  sink.close();
});

test('one source survives frame stalls and control changes, seeks reuse PCM, stale ends cannot remove replacements',()=>{
  const ctx=context(),sink=audioOutput(ctx);
  const event={type:'play',id:1,pcm:new Uint8Array([128,0,255,1]),bits:8,channels:2,
    offset:0,volume:0,pan:0,frequency:44100,rate:44100,loop:true};
  sink.receive(event);
  const [first]=ctx.sources;
  assert.deepEqual([...first.buffer.getChannelData(0)],[0,127/128]);
  assert.deepEqual([...first.buffer.getChannelData(1)],[-1,-127/128]);
  ctx.currentTime=1.5;
  sink.receive({...event,type:'update',pcm:undefined,frequency:22050});
  assert.equal(ctx.sources.length,1);
  assert.equal(first.playbackRate.value,0.5);
  sink.receive({type:'seek',id:1,offset:1});
  first.onended();
  const second=ctx.sources[1];
  assert.equal(second.buffer,first.buffer);
  assert.equal(second.offset,1/44100);
  assert.equal(second.playbackRate.value,0.5);
  ctx.currentTime+=0.1;
  sink.receive({type:'dispose',id:1});
  assert.ok(second.until>ctx.currentTime);
  second.onended();
  sink.close();
});

test('Stop before the first quantum never fades in a silent or quiet voice',()=>{
  const ctx=context(),sink=audioOutput(ctx);
  const event={type:'play',id:1,pcm:new Uint8Array(128).fill(255),bits:8,channels:1,
    offset:0,volume:-10000,pan:0,frequency:44100,rate:44100,loop:false};
  for (const type of ['stop','dispose']) {
    ctx.currentTime+=1;
    sink.receive(event);
    sink.receive({type,id:1});
    assert.equal(ctx.sources.at(-1).until,ctx.currentTime);
    event.volume=-3318;
  }
});
