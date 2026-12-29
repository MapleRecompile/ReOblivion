import test from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';
import {mediaGraph,musicFrames} from '../../web/host/media_graph.mjs';

function fixture(source,timers,frames=300,asyncStart) {
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const com=guestCom(new Uint8Array(0x90000),layout);
  const {guest,get,put}=com;
  const events=[],reads=[],closed=[];
  const input=new Uint8Array(627*frames);
  for (let i=0;i<frames;i++) input.set([255,251,178,4],627*i);
  const mount=source??{has:p=>p==='data/music/test/source.mp3',stat:()=>({bytes:input.length}),
    open:()=>1,close:h=>closed.push(h),async readAt(h,p,n) {reads.push([p,n]);return input.slice(p,p+n);}};
  let time=0;
  const service=mediaGraph(com,mount,()=>time,e=>events.push(e),timers,asyncStart);
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[com.provider]);
  com.bind(table);
  const cls=0x10000,iid=0x10100,out=0x10200,path=0x11000;
  guest.set(Buffer.from('b3eb36e44f52ce119f530020af0ba770','hex'),cls);
  guest.set(Buffer.from('a968a856d40ace11b03a0020af0ba770','hex'),iid);
  assert.equal(service.call('CoCreateInstance',[cls,0,1,iid,out]),0);
  const graph=get(out);
  function call(ptr,slot,...args) {
    const row=table.find(i=>i.stubVA===get(get(ptr)+4*slot));
    assert.equal(row.stackWords,1+args.length);
    const result=com.provider.call(row.name,[ptr,...args],1);
    return result.eax??result;
  }
  function query(code) {
    guest.set(Buffer.from(code+'68a856d40ace11b03a0020af0ba770','hex'),iid);
    assert.equal(call(graph,0,iid,out),0);
    return get(out);
  }
  function renderFile(name='Data/Music/Test/Source.mp3') {
    guest.set(Buffer.from(name+'\0','utf16le'),path);
    return call(graph,13,path,0);
  }
  async function render(name) {
    const result=renderFile(name);
    if (result.pending!=='io') return result;
    await result.ready;
    return call(graph,13,path,0);
  }
  return {service:service.service,call,graph,render,renderFile,query,reads,closed,input,events,out,get,put,advance:ms=>time+=ms};
}

// Resolve each read explicitly. Neither playback time nor the worker's
// refill alarm advances just because the event loop gets another turn.
function delayedMusic(options={}) {
  const {provider='base',worker=true,frames=2}=options;
  const alarms=new Set(),reads=[],closed=[];
  const timers=worker?{
    setTimeout(fn,ms){const alarm={fn,ms};alarms.add(alarm);return alarm;},
    clearTimeout(fn){assert.ok(alarms.delete(fn));}
  }:null;
  const f=fixture({
    has:()=>true,stat:()=>({provider,bytes:f.input.length}),open:()=>1,close:h=>closed.push(h),
    readAt(h,p,n) {
      assert.equal(h,1);
      assert.equal(closed.length,0);
      const {promise,resolve,reject}=Promise.withResolvers();
      reads.push({p,n,resolve,reject});
      return promise;
    }
  },timers,frames,Object.hasOwn(options,'asyncStart')?options.asyncStart:true);
  const {call,graph,query,out}=f,views=['b1','b2','b3','b6'].map(query);
  const [control,position,audio,event]=views;
  async function release(i=0) {
    const {p,n,resolve}=reads[i];
    resolve(f.input.slice(p,p+n));
    await new Promise(setImmediate);
  }
  return {...f,reads,alarms,closed,release,control,position,audio,
    poll:()=>call(event,8,out,out+4,out+8,0),
    close(){for (const ptr of [...views,graph]) call(ptr,2);},
    types:()=>f.events.map(e=>e.type)};
}

test('async music starts once after first data, counting playback lead from delivery',async()=>{
  const f=delayedMusic();
  const {renderFile,call,control,position,audio,events,types,advance,poll,reads,service}=f;
  assert.equal(renderFile(),0);
  assert.equal(service(),false);
  assert.equal(renderFile('./data/music/test/source.mp3'),0);
  assert.equal(renderFile('data/music/test/other.mp3'),0x80070057);
  assert.equal(call(position,8,0,0),0);
  assert.equal(call(control,7),0);
  assert.equal(call(position,8,0,0),0x80070057);
  advance(30000);
  assert.equal(call(control,7),0);
  assert.equal(call(audio,7,(-300)>>>0),0);
  assert.equal(service(),true);
  assert.equal(poll(),0x80004004);
  assert.equal(f.alarms.size,0);
  assert.deepEqual(types(),['open','volume']);
  assert.deepEqual(reads.map(({p,n})=>[p,n]),[[0,f.input.length]]);
  await f.release();
  assert.equal(call(control,7),0);
  assert.deepEqual(types(),['open','volume','data','run']);
  assert.equal(events[2].asyncStart,true);
  assert.equal(events[2].readMs,30000);
  assert.equal(events[2].leadMs,0);
  assert.equal(events[2].start,0);
  assert.deepEqual(events[2].bytes,f.input);
  assert.equal(events[3].delay.run,0.08);
  assert.equal(service(),false);
  advance(Math.floor(1000*(2*1152/44100+0.08)));
  assert.equal(poll(),0x80004004);
  advance(1);
  assert.equal(poll(),0);
  assert.equal(f.get(f.out),1);
  assert.equal(poll(),0x80004004);
  assert.equal(call(control,9),0);
  const rewind=call(position,8,0,0);
  assert.equal(rewind.pending,'io');
  assert.equal(reads.length,2);
  assert.equal(reads[1].p,0);
  await f.release(1);
  await rewind.ready;
  assert.equal(call(position,8,0,0),0);
  assert.deepEqual(types().slice(-3),['stop','open','data']);
  assert.ok(!('asyncStart' in events.at(-1)));
  f.close();
  assert.deepEqual(f.closed,[1]);
});

test('a deferred Run begins serial, bounded refills after delivery even without GetEvent',async()=>{
  const f=delayedMusic({frames:400});
  assert.equal(f.renderFile(),0);
  assert.equal(f.call(f.control,7),0);
  assert.equal(f.call(f.control,8),0);
  assert.equal(f.call(f.control,7),0);
  assert.deepEqual(f.types(),['open','pause']);
  for (let i=0;i<3;i++) {
    assert.equal(f.service(),true);
    assert.equal(f.service.buffered(),i===2);
    assert.equal(f.reads.length,i+1);
    assert.equal(f.alarms.size,0);
    assert.equal(f.reads[i].p,i*65536);
    assert.equal(f.reads[i].n,65536);
    await f.release(i);
  }
  assert.deepEqual(f.types(),['open','pause','data','run','data','data']);
  const packets=f.events.filter(e=>e.type==='data');
  assert.deepEqual(packets.map(e=>[e.start,e.asyncStart]),[[0,true],[104*1152,undefined],[209*1152,undefined]]);
  assert.equal(f.service(),false);
  assert.equal(f.reads.length,3);
  assert.equal(f.alarms.size,1);
  assert.equal([...f.alarms][0].ms,Math.ceil(1000*(313*1152/44100-6)));
  f.close();
  assert.equal(f.alarms.size,0);
});

for (const [name,slot] of [['pause',8],['stop',9]]) {
  test('a pending music start can be cancelled by '+name+' and resumed from sample zero',async()=>{
    const f=delayedMusic({frames:150});
    const {call,control,service,poll,types,alarms,reads}=f;
    assert.equal(f.renderFile(),0);
    assert.equal(call(control,7),0);
    f.advance(30000);
    assert.equal(call(control,slot),0);
    assert.equal(service(),false);
    await f.release();
    f.advance(30000);
    assert.equal(poll(),0x80004004);
    assert.deepEqual(types(),['open',name,'data']);
    assert.equal(reads.length,1);
    assert.equal(alarms.size,0);
    assert.equal(call(control,7),0);
    assert.equal(alarms.size,1);
    assert.equal(service(),true);
    assert.equal(service(),true);
    assert.equal(alarms.size,0);
    assert.deepEqual(reads.map(({p,n})=>[p,n]),[[0,65536],[65536,f.input.length-65536]]);
    await f.release(1);
    assert.deepEqual(types(),['open',name,'data','run','data']);
    assert.equal(f.events.at(-1).start,104*1152);
    assert.equal(poll(),0x80004004);
    f.close();
  });
}

test('only active track completion can restore a pending background task',async()=>{
  const f=delayedMusic({frames:400});
  const seen=[];
  f.service.onRead=()=>seen.push(f.types().at(-1));
  assert.equal(f.renderFile(),0);
  assert.equal(f.call(f.control,7),0);
  assert.equal(f.service(),true);
  assert.deepEqual(seen,[]);
  await f.release();
  assert.deepEqual(seen,['run']);
  assert.equal(f.service(),true);
  f.close();
  await f.release(1);
  assert.deepEqual(seen,['run']);
  assert.equal(f.alarms.size,0);
});

test('release during async music startup ignores late data and leaves no refill scheduled',async()=>{
  const f=delayedMusic({frames:400});
  assert.equal(f.renderFile(),0);
  assert.equal(f.call(f.control,7),0);
  f.close();
  await f.release();
  assert.deepEqual(f.closed,[1]);
  assert.deepEqual(f.types(),['open','close']);
  assert.equal(f.service(),false);
  assert.equal(f.alarms.size,0);
  assert.equal(f.reads.length,1);
});

test('failed async music reads report the original error without running or retrying',async()=>{
  for (const reason of ['read failed','short soundtrack read','unsupported soundtrack frame']) {
    const f=delayedMusic();
    assert.equal(f.renderFile(),0);
    assert.equal(f.call(f.control,7),0);
    const [first]=f.reads;
    if (reason==='read failed') first.reject(Error(reason));
    else first.resolve(new Uint8Array(reason==='short soundtrack read'?0:first.n));
    await new Promise(setImmediate);
    for (const result of [f.poll(),f.call(f.control,7),f.renderFile()])
      assert.equal(result.pending,'Error: '+reason);
    assert.deepEqual(f.types(),['open']);
    assert.equal(f.service(),false);
    assert.equal(f.alarms.size,0);
    assert.equal(f.reads.length,1);
    f.close();
    assert.deepEqual(f.closed,[1]);
  }
});

test('RenderFile retains the shared IO barrier without opt-in, worker timers or a base track',async()=>{
  for (const options of [{asyncStart:undefined},{asyncStart:false},{asyncStart:1},{worker:false},
                         {provider:'mod'},{provider:null}]) {
    const f=delayedMusic(options);
    const first=f.renderFile();
    assert.equal(first.pending,'io');
    assert.equal(f.renderFile().ready,first.ready);
    assert.equal(f.reads.length,1);
    await f.release();
    await first.ready;
    assert.equal(f.renderFile(),0);
    assert.deepEqual(f.types(),['open','data']);
    assert.ok(!('asyncStart' in f.events.at(-1)));
    assert.equal(f.call(f.control,7),0);
    assert.deepEqual(f.types(),['open','data','run']);
    f.close();
  }
});

test('DirectShow streams page-aligned reads and delivers complete MP3 frames across boundaries',async()=>{
  const {render,call,query,graph,reads,input,closed,events,out,get,advance}=fixture();
  assert.equal(await render(),0);
  assert.deepEqual(reads,[[0,65536]]);
  const control=query('b1'),position=query('b2'),audio=query('b3'),event=query('b6');
  const poll=()=>call(event,8,out,out+4,out+8,0);
  assert.equal(call(position,8,0,0),0);
  assert.equal(call(audio,7,(-500)>>>0),0);
  assert.equal(call(control,7),0);
  assert.equal(poll(),0x80004004);
  await new Promise(setImmediate);
  assert.equal(reads.length,2);
  assert.equal(call(control,8),0);
  advance(10000);
  assert.equal(poll(),0x80004004);
  assert.equal(reads.length,2);
  assert.equal(call(control,7),0);
  advance(3000);
  assert.equal(poll(),0x80004004);
  await new Promise(setImmediate);
  assert.deepEqual(reads,[[0,65536],[65536,65536],[131072,input.length-131072]]);
  const data=events.filter(e=>e.type==='data');
  assert.deepEqual(data.map(e=>e.start),[0,104*1152,209*1152]);
  assert.equal(data.at(-1).last,true);
  assert.deepEqual(Buffer.concat(data.map(e=>e.bytes)),Buffer.from(input));
  advance(5000);
  assert.equal(poll(),0);
  assert.equal(get(out),1);
  assert.equal(call(event,12,1,0,0),0);
  assert.equal(poll(),0x80004004);
  assert.equal(call(control,9),0);
  for (const ptr of [event,position,control,audio,graph]) call(ptr,2);
  assert.deepEqual(closed,[1]);
  assert.deepEqual(events.filter(e=>e.type!=='data').map(e=>e.type),
    ['open','volume','run','pause','run','stop','close']);
});

test('music graph rejects external paths and incomplete or unsupported frames',async()=>{
  const {render,reads,input}=fixture();
  for (const name of ['https://host/a.mp3','Data/Music/../source.mp3','Data/Music/Test/a.wav',
    '../Data/Music/Test/source.mp3','././Data/Music/Test/source.mp3','.//Data/Music/Test/source.mp3',
    './Data/Music/../source.mp3','./https://host/test/source.mp3'])
    assert.ok((await render(name)).pending);
  assert.equal(await render('data/music/test/missing.mp3'),0x80070002);
  assert.equal(reads.length,0);
  assert.throws(()=>musicFrames(input.subarray(0,626),true),/truncated/);
  input[2]=176;
  assert.equal(musicFrames(input.subarray(0,626),true).count,1);
  input[2]=0;
  assert.throws(()=>musicFrames(input,true),/unsupported/);
});

test('current directory prefix shares a mounted track and never restarts its read',async()=>{
  const {render,reads}=fixture();
  assert.equal(await render('.\\Data\\Music\\Test\\Source.mp3'),0);
  assert.equal(await render('./data/music/test/source.mp3'),0);
  assert.equal(await render(),0);
  assert.deepEqual(reads,[[0,65536]]);
});

test('original death cue completes through RenderFile in bounded reads',
  {skip:!process.env.REOBLIVION_IMAGE},async()=>{
    const {imageProfile}=await import('../../tools/profile_source.mjs');
    const reads=[];
    const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE,{
      onRead({name,offset,size}) {
        if (name.toLowerCase()==='data/music/special/death.mp3') reads.push([offset,size]);
      }
    });
    let pending;
    const {render,graph,call,query,out,events,advance}=fixture({
      ...mount,readAt(...args) {return pending=mount.readAt(...args);}
    });
    assert.equal(await render('./data/music/special/death.mp3'),0);
    assert.deepEqual(reads,[[0,65536]]);
    const control=query('b1'),event=query('b6');
    assert.equal(call(control,7),0);
    const poll=()=>call(event,8,out,out+4,out+8,0);
    for (let i=0;i<60 && !events.some(e=>e.last);i++) {
      advance(250);
      assert.equal(poll(),0x80004004);
      await pending;
      await new Promise(setImmediate);
    }
    assert.deepEqual(reads,[[0,65536],[65536,65536],[131072,65536],[196608,65536],[262144,61984]]);
    assert.equal(events.filter(e=>e.type==='data').reduce((n,e)=>n+e.bytes.length,0),324128);
    assert.equal(events.at(-1).last,true);
    advance(15000);
    assert.equal(poll(),0);
    for (const p of [control,event,graph]) call(p,2);
    assert.equal(events.at(-1).type,'close');
  });

test('worker refills playing music without GetEvent, respecting pause, release and the page budget',async()=>{
  let alarm;
  const timers={
    setTimeout(fn,ms) {assert.equal(alarm,undefined);return alarm={fn,ms};},
    clearTimeout(id) {assert.equal(alarm,id);alarm=undefined;}
  };
  function fire() {
    const {fn}=alarm;
    alarm=undefined;
    fn();
  }
  const {render,query,call,graph,advance,reads,events}=fixture(undefined,timers,400);
  assert.equal(await render(),0);
  assert.equal(alarm,undefined);
  const control=query('b1');
  call(control,7);
  assert.equal(alarm.ms,0);
  fire();
  await new Promise(setImmediate);
  assert.deepEqual(reads,[[0,65536],[65536,65536],[131072,65536]]);
  const delay=Math.ceil(1000*(313*1152/44100-6));
  assert.equal(alarm.ms,delay);
  call(control,8);
  assert.equal(alarm,undefined);
  advance(10000);
  call(control,7);
  assert.equal(alarm.ms,delay);
  advance(delay);
  fire();
  await new Promise(setImmediate);
  assert.equal(alarm,undefined);
  assert.deepEqual(events.filter(e=>e.type==='data').map(e=>e.start),[0,104*1152,209*1152,313*1152]);
  call(control,9);
  for (const ptr of [control,graph]) call(ptr,2);
  assert.equal(alarm,undefined);
});

test('release cancels a pending music wake before it can read a closed file',async()=>{
  const pending=new Set();
  const {render,query,call,graph,closed}=fixture(undefined,{
    setTimeout(fn) {pending.add(fn);return fn;},clearTimeout(fn){pending.delete(fn);}
  });
  assert.equal(await render(),0);
  const control=query('b1');
  call(control,7);
  assert.equal(pending.size,1);
  for (const ptr of [control,graph]) call(ptr,2);
  assert.deepEqual(closed,[1]);
  assert.equal(pending.size,0);
});

test('worker frame pump preserves music lead even when no timer or guest poll fires',async()=>{
  const deadlines=new Set();
  const {query,render,call,advance,reads,graph,service}=fixture(undefined,{
    setTimeout(fn) {deadlines.add(fn);return fn;},
    clearTimeout(fn){deadlines.delete(fn);}
  },600);
  await render();
  const control=query('b1');
  call(control,7);
  assert.equal(service(),true);
  assert.equal(service(),true);
  await new Promise(setImmediate);
  assert.equal(service(),false);
  assert.equal(reads.length,3);
  assert.equal(deadlines.size,1);
  advance(2000);
  service();
  assert.equal(reads.length,3);
  advance(500);
  service();
  assert.equal(deadlines.size,0);
  await new Promise(setImmediate);
  assert.equal(reads.length,4);
  call(control,8);
  advance(20000);
  service();
  assert.equal(reads.length,4);
  call(control,7);
  advance(3000);
  service();
  await new Promise(setImmediate);
  assert.equal(reads.length,5);
  for (const ptr of [control,graph]) call(ptr,2);
  advance(20000);
  service();
  assert.equal(reads.length,5);
  assert.equal(deadlines.size,0);
});

// A delayed VFS promise can settle after the nominal end of the whole track.
// Elapsed wall time beyond what the decoder actually received is not playback.
for (const paused of [false,true]) test('a late final page survives starvation'+
  (paused?' while paused':'')+' and replay starts at sample zero',async()=>{
  const frames=150;
  let release,reads=0;
  const {render,input,query,call,out,advance,events}=fixture({
    has:()=>true,stat:()=>({bytes:input.length}),open:()=>1,close(){},
    async readAt(h,p,n) {
      if (++reads===2) await new Promise(resolve=>{release=resolve;});
      return input.slice(p,p+n);
    }
  },undefined,frames);
  assert.equal(await render(),0);
  const control=query('b1'),position=query('b2'),event=query('b6');
  const poll=()=>call(event,8,out,out+4,out+8,0);
  const waiting=0x80004004;
  call(control,7);
  assert.equal(poll(),waiting);
  assert.equal(reads,2);
  advance(6000);
  if (paused) call(control,8);
  release();
  await new Promise(setImmediate);
  const final=events.at(-1);
  assert.equal(final.last,true);
  assert.equal(final.start,104*1152);
  if (paused) {
    advance(10000);
    assert.equal(poll(),waiting);
    call(control,7);
  } else {
    assert.equal(final.readMs,6000);
    assert.ok(final.leadMs<0);
  }
  assert.equal(poll(),waiting);
  const tailMs=1000*(frames*1152-final.start)/44100;
  advance(Math.floor(tailMs));
  assert.equal(poll(),waiting);
  advance(1);
  assert.equal(poll(),0);
  assert.equal(poll(),waiting);
  call(control,9);
  const rewind=call(position,8,0,0);
  assert.equal(rewind.pending,'io');
  await rewind.ready;
  assert.equal(call(position,8,0,0),0);
  assert.equal(call(control,7),0);
  assert.equal(poll(),waiting);
  await new Promise(setImmediate);
  assert.deepEqual(events.filter(e=>e.type==='data').map(e=>e.start),[0,final.start,0,final.start]);
  advance(4000);
  assert.equal(poll(),0);
});

test('a long worker suspension refills a bounded lead without downloading the missed minute',async()=>{
  const alarms=new Set();
  const {query,render,call,advance,reads,events,service}=fixture(undefined,{
    setTimeout(fn){alarms.add(fn);return fn;},clearTimeout(fn){alarms.delete(fn);}
  },3000);
  assert.equal(await render(),0);
  call(query('b1'),7);
  assert.equal(service(),true);
  await new Promise(setImmediate);
  assert.equal(reads.length,3);
  advance(60000);
  assert.equal(service(),true);
  await new Promise(setImmediate);
  assert.equal(reads.length,6);
  assert.equal(alarms.size,1);
  assert.equal(service(),false);
  const packets=events.filter(e=>e.type==='data');
  assert.ok(packets[3].leadMs<-50000);
  assert.ok(packets[4].leadMs>2600 && packets[5].leadMs>5200);
});

test('worker completion covers the same Run and recovery leads as the output scheduler',async()=>{
  const alarms=new Set();
  const {render,call,query,out,events,advance,service}=fixture(undefined,{
    setTimeout(fn){alarms.add(fn);return fn;},clearTimeout(fn){alarms.delete(fn);}
  },150);
  await render();
  const control=query('b1'),position=query('b2'),event=query('b6');
  const poll=()=>call(event,8,out,out+4,out+8,0);
  call(control,7);
  const {delay}=events.at(-1);
  assert.deepEqual(delay,{run:0.08,recovery:0.04});
  // Suspend the worker long enough to miss its refill alarm entirely.
  advance(9000);
  assert.equal(service(),true);
  await new Promise(setImmediate);
  assert.equal(events.at(-1).last,true);
  const tailMs=1000*((150-104)*1152/44100+delay.recovery);
  advance(Math.floor(tailMs));
  assert.equal(poll(),0x80004004);
  advance(1);
  assert.equal(poll(),0);
  call(control,9);
  await call(position,8,0,0).ready;
  assert.equal(call(position,8,0,0),0);
  call(control,7);
  service();
  await new Promise(setImmediate);
  // Pause before the first audio quantum has played, then resume much later.
  advance(30);
  call(control,8);
  advance(9000);
  call(control,7);
  advance(Math.floor(1000*(150*1152/44100+delay.run)));
  assert.equal(poll(),0x80004004);
  advance(1);
  assert.equal(poll(),0);
  assert.equal(alarms.size,0);
});
