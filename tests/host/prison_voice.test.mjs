import test from 'node:test';
import assert from 'node:assert/strict';
import {guardVoices,prisonVoice} from '../../web/host/prison_voice.mjs';

const sp=0x11000,id=0x12000,base=0x13000,reader=0x16000,decoder=0x17000,source=0x1c000;
const bytes=3*2304;

function fixture(fault='') {
  const cpu=Uint32Array.of(0,0,0,0,sp,decoder,reader,id,0x692255);
  const guest=new Uint8Array(0x20000),words=new Uint32Array(guest.buffer);
  const put=(p,v)=>words[p/4]=v;
  put(sp-36,0x692255);put(sp+16,id);put(sp+20,base);put(sp+28,reader);put(sp+32,bytes);
  put(sp+36,0x10001);put(sp+40,44100);put(sp+48,0x100002);
  guest.set(Buffer.from('data\\sound\\voice\\oblivion.esm\\test.mp3'),sp+92);
  put(decoder,reader);put(reader,3);put(reader+8,source);put(reader+12,417);put(reader+16,21);
  put(reader+24,0xabcdef01);
  guest.set([255,251,82,196],source);
  guest.set([255,251,80,196],source+209);
  guest[base-1]=guest[base+bytes]=42;
  const packets=[];
  let closed=0,released=0;
  class EncodedAudioChunk {
    constructor(data){Object.assign(this,data);}
  }
  class AudioDecoder {
    constructor({output,error}) {this.output=output;this.error=error;}
    configure(c){assert.deepEqual(c,{codec:'mp3',sampleRate:44100,numberOfChannels:1});}
    decode(chunk) {
      const i=packets.push([chunk.data.length,chunk.timestamp]);
      if (i===2) {
        if (fault==='throw') throw Error('packet error');
        if (fault==='short') return;
        if (fault==='error') this.error(Error('decode error'));
      }
      this.output({numberOfChannels:1,numberOfFrames:1152,sampleRate:fault==='rate'?22050:44100,
        copyTo(dst,options){
          assert.deepEqual(options,{planeIndex:0,format:'s16'});
          if (fault==='format') throw Error('unsupported copy');
          dst.fill(i===1?-156:235);
        },close(){released++;}});
    }
    async flush() {
      if (fault==='flush') throw Error('aborted');
      if (fault==='timeout') return new Promise(()=>{});
    }
    close() {closed++;}
  }
  const codecs=fault==='missing'?{}:{AudioDecoder,EncodedAudioChunk};
  const run=cache=>prisonVoice(cpu,guest,{sp,id,base,bytes},codecs,cache);
  return {guest,words,cpu,put,run,packets,codecs,counts:()=>[closed,released]};
}

test('mono speech publishes whole frames before the original Unlock and preserves padding',async()=>{
  const {guest,words,cpu,run,packets,counts}=fixture();
  assert.equal(await run(),true);
  assert.deepEqual(packets,[[209,0],[208,26122]]);
  assert.deepEqual(counts(),[1,2]);
  const pcm=new Int16Array(guest.buffer,base,bytes/2);
  assert.ok(pcm.subarray(0,1152).every(x=>x===-156));
  assert.ok(pcm.subarray(1152,2304).every(x=>x===235));
  assert.ok(pcm.subarray(2304).every(x=>x===0));
  assert.deepEqual([guest[base-1],guest[base+bytes]],[42,42]);
  assert.deepEqual([...cpu],[0,0,0,base+4608,sp,decoder,reader,id,0x692294]);
  assert.deepEqual([words[reader/4+4],words[reader/4+6]],[417,0xabcdef00]);
});

test('missing codecs, partial output and decoder errors leave the complete original path available',async()=>{
  for (const fault of ['missing','throw','short','error','rate','format','flush','timeout']) {
    const {guest,cpu,run,counts}=fixture(fault),saved=guest.slice(),regs=cpu.slice();
    assert.equal(await run(),false,fault);
    assert.deepEqual(guest,saved);
    assert.deepEqual(cpu,regs);
    assert.equal(counts()[0],Number(fault!=='missing'));
  }
});

test('a different receiver, return site, stream, format or incomplete last packet never starts decode',async()=>{
  for (const [addr,value] of [[sp-36,0],[sp+16,0],[sp+20,source],[sp+40,48000],
       [sp+92,0],[reader,5],[reader+12,416],[reader+16,0],[reader+8,base],[source,0],[decoder,0]]) {
    const {guest,cpu,run,put,packets}=fixture();
    put(addr,value);
    const saved=guest.slice(),regs=cpu.slice();
    assert.equal(await run(),false);
    assert.equal(packets.length,0);
    assert.deepEqual(guest,saved);
    assert.deepEqual(cpu,regs);
  }
});

const archive='Data/Oblivion - Voices2.bsa';
const first='data\\sound\\voice\\oblivion.esm\\imperial\\m\\charactergen_chargenvoice_0004f12b_1.mp3';

test('guard hints are bounded and only an exact byte match reuses decoded speech',async()=>{
  const {guest,codecs,packets}=fixture();
  const clip=guest.slice(source,source+417),reads=[];
  const files=[{path:archive,bytes:1005007382}];
  const cache=guardVoices({files,async readAt(name,offset,length){
    reads.push([name,offset,length]);
    return clip;
  }},codecs);
  await cache.warm(first+'x');
  assert.equal(reads.length,0);
  await Promise.all([cache.warm(first),cache.warm(first)]);
  assert.deepEqual(reads,[[archive,378233328,5237],[archive,378589062,31138]]);
  assert.equal(packets.length,2);
  const hit=fixture();
  assert.equal(await hit.run(cache),true);
  assert.equal(hit.packets.length,0);
  const miss=fixture();
  miss.guest[source+416]^=1;
  assert.equal(await miss.run(cache),true);
  assert.equal(miss.packets.length,2);
  assert.equal(cache.lookup(clip.subarray(0,416)),undefined);
});

test('first-line read-ahead is optional and a failed read leaves normal decoding available',async()=>{
  const {codecs,run,packets}=fixture(),reads=[];
  const assets={files:[{path:archive,bytes:1005007382}],async readAt(...args){reads.push(args);throw Error('offline');}};
  assert.equal(guardVoices(assets,{}),undefined);
  assert.equal(guardVoices({...assets,files:[]},codecs),undefined);
  const cache=guardVoices(assets,codecs);
  assert.equal(reads.length,0);
  await cache.warm('arrival');
  assert.deepEqual(reads,[[archive,204829733,7371]]);
  assert.equal(await run(cache),true);
  assert.equal(packets.length,2);
});
