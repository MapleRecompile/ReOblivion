import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';
import {directSound} from '../../web/host/dsound.mjs';

test('sound caps, primary volume, deferred listener and shared COM lifetime',()=>{
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(guest,layout), {get,put,view}=api;
  const ds=directSound(api,new Map([[0x1234,{}]]));
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider]);
  api.bind(table);
  const invoke=(ptr,index,...args)=>{
    const row=table.find(x=>x.stubVA===get(get(ptr)+index*4));
    assert.equal(row.stackWords,args.length+1);
    const result=api.provider.call(row.name,[ptr,...args],1);
    return typeof result==='number'?result:result.eax;
  };
  const out=0x10000, desc=0x10100, guid=0x10200;
  assert.equal(ds.provider.words('#11'),3);
  assert.equal(ds.provider.words('#1'),undefined);
  assert.equal(ds.provider.call('#11',[0,out,0]),0);
  const dev=get(out);
  assert.equal(invoke(dev,6,0x1234,2),0);
  put(desc+4,0x12345678);
  assert.equal(invoke(dev,4,desc),0x80070057);
  assert.equal(get(desc+4),0x12345678);
  put(desc,96);
  assert.equal(invoke(dev,4,desc),0);
  assert.equal(get(desc+16),1);
  guest.fill(0,desc,desc+96);
  put(desc,36);
  put(desc+4,0x91);
  assert.equal(invoke(dev,3,desc,out,0),0);
  const primary=get(out);
  assert.equal(invoke(primary,15,(-1200)>>>0),0);
  assert.equal(invoke(primary,6,out),0);
  assert.equal(get(out)|0,-1200);
  guest.set(Buffer.from('84fa9a278149ce11a5210020af0be560','hex'),guid);
  assert.equal(invoke(primary,0,guid,out),0);
  const listener=get(out);
  assert.equal(invoke(primary,2),1);
  assert.equal(invoke(listener,14,0x3f800000,0xc0000000,0x40400000,1),0);
  assert.equal(invoke(listener,15,0x7fc00000,0),0x80070057);
  assert.deepEqual(ds.stats()[0].listener.Position,[0,0,0]);
  assert.equal(invoke(listener,17),0);
  assert.equal(invoke(listener,7,out),0);
  assert.deepEqual([0,4,8].map(i=>view.getFloat32(out+i,true)),[1,-2,3]);
  assert.equal(invoke(listener,2),0);
  assert.equal(ds.stats()[0].primary,0);
  assert.equal(invoke(dev,2),0);
  assert.deepEqual(api.stats(),[]);
});

function fixture({size=2000,lateVoiceReturnVA,traceEnds,onNaturalEnd,onVoiceLock}={}) {
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const api=guestCom(new Uint8Array(0x90000),layout),events=[];
  let ms=0,released=0;
  const ds=directSound(api,new Map(),{now:()=>ms,emit:e=>events.push(e),lateVoiceReturnVA,traceEnds,onNaturalEnd,onVoiceLock,
    reserve:bytes=>bytes===size?{ptr:0x18000,dispose(){released++;}}:undefined});
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[api.provider]);
  api.bind(table);
  const {get,put,view}=api,out=0x10000,desc=0x11000,fmt=0x12000;
  const call=(ptr,index,...args)=>{
    const row=table.find(x=>x.stubVA===get(get(ptr)+4*index));
    assert.equal(row.stackWords,args.length+1);
    const result=api.provider.call(row.name,[ptr,...args],1,{start:0x14000,end:0x14000+4*(args.length+2)});
    return typeof result==='number'?result:result.eax;
  };
  ds.provider.call('#11',[0,out,0]);
  const dev=get(out);
  put(desc,36);put(desc+4,0x200b0);put(desc+8,size);put(desc+16,fmt);
  put(fmt,0x10001);put(fmt+4,10000);put(fmt+8,20000);put(fmt+12,0x100002);
  return {...api,view,out,desc,dev,fmt,call,events,advance:t=>ms+=t,released:()=>released};
}

test('secondary PCM lock, wrap, transfer ownership and shared 3D buffer lifetime',()=>{
  const {call,dev,out,desc,fmt,events,get,put,guest,released}=fixture();
  put(fmt+8,123);
  assert.equal(call(dev,3,desc,out,0),0x88780064);
  put(fmt+8,20000);
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  assert.equal(call(id,11,1996,8,out,out+4,0,0,0),0x80070057);
  assert.equal(call(id,11,1996,8,out,out+4,out+8,out+12,0),0);
  const parts=[0,4,8,12].map(n=>get(out+n));
  assert.deepEqual(parts,[0x18000+1996,4,0x18000,4]);
  assert.equal(call(id,19,1,2,3,4),0x80070057);
  assert.equal(call(id,19,...parts),0);
  assert.equal(call(id,11,0,0,out,out+4,0,0,2),0);
  assert.equal(get(out+4),2000);
  assert.equal(call(id,11,0,0,out,out+4,0,0,2),0x80070057);
  guest[get(out)]=42;
  assert.equal(call(id,19,get(out),2000,0,0),0);
  guest.set(Buffer.from('49a425682475824d920f50e36ab3ab1e','hex'),fmt);
  assert.equal(call(id,0,fmt,out),0);
  const upgraded=get(out);
  guest.set(Buffer.from('86fa9a278149ce11a5210020af0be560','hex'),fmt);
  assert.equal(call(upgraded,0,fmt,out),0);
  const spatial=get(out);
  assert.equal(call(spatial,19,0x3f800000,0,0,0),0);
  assert.equal(call(upgraded,12,0,0,0),0);
  assert.equal(call(upgraded,2),1);
  const [play]=events;
  assert.deepEqual(play.spatial.Position,[1,0,0]);
  assert.equal(play.pcm[0],42);
  assert.equal(play.pcm.byteLength,2000);
  structuredClone(play,{transfer:[play.pcm.buffer]});
  assert.equal(guest[0x18000],42);
  assert.equal(call(id,2),0);
  assert.equal(released(),0);
  assert.equal(call(spatial,2),0);
  assert.equal(released(),1);
  assert.equal(events.at(-1).type,'dispose');
});

test('DirectSound cursor follows elapsed time, frequency, stop, seek, loop and natural end',()=>{
  const {call,dev,out,desc,events,get,advance}=fixture();
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  const read=slot=>{assert.equal(slot===4?call(id,4,out,0):call(id,slot,out),0);return get(out);};
  assert.equal(call(id,12,0,0,0),0);
  advance(20);
  assert.equal(read(4),400);
  assert.equal(call(id,17,20000),0);
  advance(10);
  assert.equal(read(4),800);
  assert.equal(call(id,18),0);
  advance(1000);
  assert.equal(read(4),800);
  assert.equal(read(9),0);
  assert.equal(call(id,12,0,0,1),0);
  assert.equal(events.at(-1).offset,400);
  assert.equal(events.at(-1).positionOrigin.method,'Stop');
  advance(40);
  assert.equal(read(4),400);
  assert.equal(read(9),5);
  assert.equal(call(id,13,1000),0);
  assert.equal(call(id,12,0,0,0),0);
  advance(26);
  assert.equal(read(9),0);
  assert.equal(read(4),0);
});

test('unchanged commits produce no audio traffic and source-only deferred changes still flush',()=>{
  const {call,dev,out,desc,events,get,put,guest,fmt}=fixture();
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  function query(ptr,iid) {
    guest.set(Buffer.from(iid,'hex'),fmt);
    assert.equal(call(ptr,0,fmt,out),0);
    return get(out);
  }
  const spatial=query(id,'86fa9a278149ce11a5210020af0be560');
  put(desc+4,0x91);put(desc+8,0);put(desc+16,0);
  assert.equal(call(dev,3,desc,out,0),0);
  const primary=get(out),listener=query(primary,'84fa9a278149ce11a5210020af0be560');
  const one=0x3f800000;
  call(id,12,0,0,1);
  for (let i=0;i<1000;i++) {
    call(listener,14,0,0,0,1);
    call(spatial,19,0,0,0,1);
    call(listener,17);
    call(id,12,0,0,1);
    call(primary,15,0);
    call(id,15,0);
  }
  assert.equal(events.length,1);
  call(spatial,19,one,0,0,1);
  assert.equal(events.length,1);
  call(listener,17);
  assert.equal(events.length,2);
  assert.deepEqual(events[1].spatial.Position,[1,0,0]);
  call(listener,14,one,0,0,1);
  call(spatial,19,0,one,0,1);
  call(listener,17);
  assert.equal(events.length,3);
  assert.deepEqual(events[2].spatial.ear.Position,[1,0,0]);
  assert.deepEqual(events[2].spatial.Position,[0,1,0]);
  call(spatial,19,one,0,0,1);
  call(spatial,19,0,one,0,0);
  call(listener,17);
  assert.equal(events.length,3);
  call(primary,15,(-300)>>>0);
  assert.equal(events.at(-1).volume,-300);
});

test('invalid spatial setters leave pending float vectors and the integer mode intact',()=>{
  const {call,dev,out,desc,events,get,put,guest,fmt}=fixture();
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  guest.set(Buffer.from('86fa9a278149ce11a5210020af0be560','hex'),fmt);
  assert.equal(call(id,0,fmt,out),0);
  const spatial=get(out);
  put(desc+4,0x91);put(desc+8,0);put(desc+16,0);
  assert.equal(call(dev,3,desc,out,0),0);
  guest.set(Buffer.from('84fa9a278149ce11a5210020af0be560','hex'),fmt);
  assert.equal(call(get(out),0,fmt,out),0);
  const listener=get(out),one=0x3f800000,neg=0xbf800000,inf=0x7f800000,invalid=0x80070057;
  assert.equal(call(id,12,0,0,1),0);
  assert.equal(call(listener,13,one,0,0,0,neg,0,1),0);
  assert.equal(call(listener,13,0,one,0,0,0,inf,0),invalid);
  assert.equal(call(spatial,20,neg,one,0,1),0);
  assert.equal(call(spatial,20,0,0,inf,1),invalid);
  assert.equal(call(spatial,18,2,1),0);
  assert.equal(call(spatial,18,3,0),invalid);
  assert.equal(call(spatial,18,0,2),invalid);
  assert.equal(events.length,1);
  assert.equal(call(listener,17),0);
  assert.equal(events.length,2);
  assert.deepEqual(events[1].spatial.ear.Orientation,[1,0,0,0,-1,0]);
  assert.deepEqual(events[1].spatial.Velocity,[-1,1,0]);
  assert.deepEqual(events[1].spatial.Mode,[2]);
});

test('each 3D play and update owns all listener and source vectors',()=>{
  const {call,dev,out,desc,events,get}=fixture();
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  assert.equal(call(id,12,0,0,1),0);
  const expected={
    ear:{Position:[0,0,0],Velocity:[0,0,0],Orientation:[0,0,1,0,1,0],
      DistanceFactor:[1],RolloffFactor:[1],DopplerFactor:[1]},
    Position:[0,0,0],Velocity:[0,0,0],MinDistance:[1],MaxDistance:[1e9],Mode:[0]
  };
  for (let i=0;i<2;i++) {
    const {spatial}=events[i];
    assert.deepEqual(spatial,expected);
    for (const item of [spatial,spatial.ear])
      for (const vector of Object.values(item)) if (Array.isArray(vector)) vector.fill(42);
    assert.equal(call(id,15,(-100-i)>>>0),0);
  }
  assert.deepEqual(events[2].spatial,expected);
  assert.deepEqual(events.map(e=>e.type),['play','update','update']);
});

test('a pre-play position comes from the validated guest call frame and is not reused after completion',()=>{
  const {call,dev,out,desc,events,get,put,advance}=fixture();
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out),sp=0x14000;
  put(sp,0x6962ae);
  const play=()=>call(id,12,0,0,0);
  const seek=events.length;
  assert.equal(call(id,13,514),0);
  assert.equal(events.length,seek);
  assert.equal(play(),0);
  assert.equal(events.at(-1).offset,257);
  assert.deepEqual(events.at(-1).positionOrigin,{method:'SetCurrentPosition',returnVA:0x6962ae});
  advance(200);
  assert.equal(play(),0);
  assert.equal(events.at(-1).offset,0);
  assert.equal(events.at(-1).positionOrigin,undefined);
});

test('1.0.228 restores only a late first mono speech start and keeps the guest cursor aligned',()=>{
  const site=0x6962ae;
  for (const [caller,loop,enabled,offset,expected] of [
    [site,0,true,5544,0],[site,0,true,5500,5500],[site,0,true,5555,5555],
    [site,1,true,7040,7040],
    [site,0,false,7040,7040],[0x69d883,0,true,7040,7040]
  ]) {
    const {call,dev,out,desc,fmt,events,get,put,advance}=fixture({size:1152*24,lateVoiceReturnVA:enabled?site:undefined});
    put(fmt+4,44100);put(fmt+8,88200);
    assert.equal(call(dev,3,desc,out,0),0);
    const id=get(out);
    put(0x14000,caller);
    const play=()=>{
      assert.equal(call(id,13,offset*2),0);
      assert.equal(call(id,12,0,0,loop),0);
      return events.at(-1);
    };
    const event=play();
    assert.equal(event.offset,expected);
    assert.equal(event.restoredFrames,expected?undefined:offset);
    advance(10);
    assert.equal(call(id,4,out,0),0);
    assert.equal(get(out),2*(expected+441));
    assert.equal(call(id,18),0);
    assert.equal(play().offset,offset);
  }
});

test('opt-in end diagnostics measure pending one-shot frames on Stop and Release',()=>{
  for (const [command,ms,loop,expected] of [[18,20,0,800],[2,45,0,550],[2,110,0,0],
                                            [18,120,0,0],[2,20,1,undefined]]) {
    const {call,dev,out,desc,events,get,advance}=fixture({traceEnds:true});
    assert.equal(call(dev,3,desc,out,0),0);
    const id=get(out);
    assert.equal(call(id,12,0,0,loop),0);
    advance(ms);
    assert.equal(call(id,command),0);
    assert.equal(events.at(-1).type,command===2?'dispose':'stop');
    assert.equal(events.at(-1).remainingFrames,expected);
    if (command===18) {
      assert.equal(call(id,12,0,0,0),0);
      assert.equal(events.at(-1).offset,expected?1000-expected:0);
    }
  }
});

test('natural completion is observed once per one-shot without adding playback commands',()=>{
  const ended=[];
  const {call,dev,out,desc,events,get,advance}=fixture({onNaturalEnd:id=>ended.push(id)});
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out);
  const status=()=>{assert.equal(call(id,9,out),0);return get(out);};
  const play=(loop=0)=>assert.equal(call(id,12,0,0,loop),0);
  play();
  advance(99);
  assert.equal(status(),1);
  assert.deepEqual(ended,[]);
  advance(1);
  // A status output overlapping the guest call frame is rejected, but
  // the sample clock must still report the completed clip exactly once.
  assert.equal(call(id,9,0x14000),0x80070057);
  assert.deepEqual(ended,[id]);
  assert.equal(get(out),1);
  assert.equal(status(),0);
  assert.equal(status(),0);
  assert.deepEqual(ended,[id]);
  assert.deepEqual(events.map(e=>e.type),['play']);
  play();
  advance(50);
  assert.equal(call(id,18),0);
  advance(200);
  assert.equal(status(),0);
  play(1);
  advance(300);
  assert.equal(status(),5);
  assert.deepEqual(ended,[id]);
  assert.equal(call(id,18),0);
  play();
  advance(100);
  assert.equal(status(),0);
  assert.deepEqual(ended,[id,id]);
});

test('only a successful full lock at the voice call site exposes the allocated range',()=>{
  const locks=[];
  const {get,put,dev,desc,fmt,out,call}=fixture({size:4608,onVoiceLock:lock=>locks.push(lock)});
  put(fmt+4,44100);put(fmt+8,88200);
  assert.equal(call(dev,3,desc,out,0),0);
  const id=get(out),sp=0x14000+36;
  const lock=()=>call(id,11,0,0,sp+20,sp+32,0,0,2);
  assert.equal(lock(),0);
  assert.equal(locks.length,0);
  assert.equal(call(id,19,get(sp+20),get(sp+32),0,0),0);
  put(0x14000,0x692255);
  assert.equal(lock(),0);
  assert.equal(lock(),0x80070057);
  assert.deepEqual(locks,[{id,sp,base:0x18000,bytes:4608}]);
  assert.equal(call(id,19,get(sp+20),get(sp+32),0,0),0);
});
