// The Python harness supplies the actual temporary media graph on stdin.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {musicTask} from '../../tools/perf/music_task.mjs';
import {musicOutput} from '../../web/music.mjs';
const {mediaGraph}=await import('data:text/javascript;base64,'+readFileSync(0).toString('base64'));

let leads=[],now=0;
const choose=musicTask(report=>{
  for (const seconds of leads) report(seconds);
  return leads.length>0;
},()=>now);
assert.equal(choose(),'yield');
leads=[6,3];
assert.equal(choose(),'user-visible');
now=63;
assert.equal(choose(),'user-visible');
assert.equal(choose(),'background');
assert.equal(choose(),'background');
leads=[];
assert.equal(choose(),'yield');
leads=[5];
assert.equal(choose(),'user-visible');
now+=64;
assert.equal(choose(),'background');
leads=[];
assert.equal(choose(),'yield');
leads=[6,2.999];
assert.equal(choose(),'background');
assert.equal(musicTask(()=>true)(),'background');
assert.equal(musicTask(undefined)(),'yield');

// Exercise the real packet and scheduling paths without audio hardware.
globalThis.EncodedAudioChunk=class {};
globalThis.AudioDecoder=class {
  constructor({output}) {this.output=output;}
  configure() {}
  decode() {
    this.output({numberOfFrames:1152,sampleRate:44100,numberOfChannels:2,
      copyTo(dst){dst.fill(.5);},close(){}});
  }
  async flush() {}
  close() {}
};

async function trial(backgroundOnly,starve=false) {
  const frames=3600;
  const bytes=new Uint8Array(627*frames);
  for (let i=0;i<frames;i++) bytes.set([255,251,178,4,i&255],627*i);
  let ms=0,ready,run,pending,offset=0,sent=0,readCount=0,visible=0,recovered=0;
  const ctx={get currentTime(){return ms/1000;},sampleRate:44100,
    createBuffer(ch,n,rate){return {duration:n/rate,copyToChannel(){}};},
    createGain(){return {gain:{setValueAtTime(){}},connect(){},disconnect(){}};},
    createBufferSource(){return {connect(){},disconnect(){},start(){},stop(){}};}};
  const output=musicOutput(ctx);
  const memory=Buffer.from('\0Data/Music/Test/Source.mp3\0','utf16le');
  const com={view:new DataView(memory.buffer,memory.byteOffset,memory.length),
    define(){},put(){},span:()=>true,make(name,callback){run=callback;return 42;},
    guid:p=>p===20?'b3eb36e44f52ce119f530020af0ba770':'a968a856d40ace11b03a0020af0ba770'};
  const mount={has:()=>true,stat:()=>({bytes:bytes.length}),open:()=>1,
    readAt(handle,start,size) {
      assert.equal(pending,undefined);
      assert.equal(start,offset);
      assert.equal(size,Math.min(65536,bytes.length-start));
      readCount++;
      offset+=size;
      const data=bytes.slice(start,offset);
      if (!start) return Promise.resolve(data);
      ready=ms+(starve && readCount===2?7000:readCount%3===0?292:1);
      return new Promise(resolve=>{pending=()=>resolve(data);});
    }};
  // No timer callbacks and no guest GetEvent polling. Every refill must
  // progress through the same service() used in the playable Worker.
  const graph=mediaGraph(com,mount,()=>ms,event=>{
    if (event.type==='data') {
      assert.deepEqual(event.bytes,bytes.subarray(sent,sent+event.bytes.length));
      sent+=event.bytes.length;
    }
    output.receive(event);
  },{setTimeout(){return 1;},clearTimeout(){}});
  assert.equal(graph.call('CoCreateInstance',[20,0,1,40,80]),0);
  const first=run('RenderFile',[2,0]);
  assert.equal(first.pending,'io');
  await first.ready;
  assert.equal(run('RenderFile',[2,0]),0);
  assert.equal(run('Run',[]),0);
  const task=musicTask(graph.service,()=>ms);
  for (let n=0;sent<bytes.length;n++) {
    assert.ok(n<3000,'starved music page');
    const priority=task();
    if (n===0) assert.equal(priority,'background','protect the initial 2.7 s packet');
    if (priority==='user-visible') visible++;
    assert.equal(!!pending,priority!=='yield');
    if (pending && ready<=ms && (!backgroundOnly || priority==='background')) {
      if (priority==='background') recovered++;
      const resolve=pending;
      pending=undefined;
      resolve();
      await new Promise(setImmediate);
    }
    ms+=n%83===10?470.2:40;
  }
  const stats=await output.finish();
  assert.ok(visible>0 && recovered>0);
  assert.equal(readCount,Math.ceil(bytes.length/65536));
  assert.equal(stats.packets,readCount);
  assert.equal(sent,bytes.length);
  assert.equal(stats.decoded,frames*1152);
  if (starve) assert.ok(stats.underruns>0,'real starvation must remain visible');
  else {
    assert.equal(stats.underruns,0);
    assert.ok(stats.minLeadMs>2000);
  }
  output.close();
}

await trial(false);
await trial(true);
await trial(true,true);
