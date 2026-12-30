import test from 'node:test';
import assert from 'node:assert/strict';
import {musicResume,musicFrameTurns} from '../../web/host/music_resume.mjs';

function fixture() {
  const requests=[],updates=[];
  class Controller {
    constructor({priority}) { this.signal={priority}; }
    setPriority(priority) {
      updates.push(this.signal);
      this.signal.priority=priority;
    }
  }
  const scheduler={postTask(callback,options) {
    const {resolve,reject,promise}=Promise.withResolvers();
    requests.push({...options,resolve:()=>resolve(callback()),reject});
    return promise;
  }};
  return {requests,updates,scheduler,...musicResume(scheduler,Controller)};
}

test('music read completion reprioritizes only one outstanding task and cannot bypass it',async()=>{
  const {requests,updates,ready,park}=fixture();
  ready();
  let ran=false;
  const pending=park().then(()=>ran=true);
  assert.equal(requests[0].signal.priority,'background');
  ready();
  ready();
  await Promise.resolve();
  assert.equal(ran,false);
  assert.deepEqual(updates,[requests[0].signal]);
  assert.equal(requests[0].signal.priority,'user-visible');
  requests[0].resolve();
  await pending;
  assert.ok(ran);
  assert.equal(requests.length,1);
});

test('late callbacks do not retain completed or rejected tasks',async()=>{
  const {requests,updates,ready,park}=fixture();
  const first=park();
  requests[0].resolve();
  await first;
  ready();
  const second=park();
  requests[1].reject(Error('stopped'));
  await assert.rejects(second,/stopped/);
  ready();
  assert.deepEqual(updates,[]);
  assert.equal(requests.length,2);
});

test('without a controller the background task remains the only wakeup',async()=>{
  const {requests,scheduler}=fixture();
  const {park,ready}=musicResume(scheduler,null);
  const pending=park();
  ready();
  assert.equal(requests.length,1);
  assert.equal(requests[0].priority,'background');
  requests[0].resolve();
  await pending;
});

test('a buffered read can promote the same task up to four times until progress',async()=>{
  const {requests,updates,ready,park}=fixture(),alarms=new Set();
  const timers={
    setTimeout(fn,ms){assert.equal(ms,2);alarms.add(fn);return fn;},
    clearTimeout(fn){assert.ok(alarms.delete(fn));}
  };
  for (let i=0;i<6;i++) {
    let ran=false;
    const pending=park(timers).then(()=>ran=true),task=requests[i];
    if (i===4) {
      assert.equal(alarms.size,0);
      ready();
    } else {
      assert.equal(alarms.size,1);
      const [alarm]=alarms;
      alarm();
      alarm();
    }
    await Promise.resolve();
    assert.equal(ran,false);
    assert.equal(task.signal.priority,'user-visible');
    task.resolve();
    await pending;
    assert.equal(alarms.size,0);
  }
  assert.equal(updates.length,6);
});

test('timeout callbacks cannot revive an old music yield after rejection or completion',async()=>{
  const {requests,updates,ready,park}=fixture(),callbacks=[],cleared=[];
  const timers={setTimeout:fn=>callbacks.push(fn),clearTimeout:id=>cleared.push(id)};
  const a=park(timers);
  requests[0].reject(Error('closed'));
  await assert.rejects(a,/closed/);
  const b=park(timers);
  callbacks[0]();
  assert.equal(updates.length,0);
  ready();
  callbacks[1]();
  requests[1].resolve();
  await b;
  assert.deepEqual(updates,[requests[1].signal]);
  assert.deepEqual(cleared,[1,2]);
});

test('shared reads get at most six normal frame turns before a real task',()=>{
  const turns=musicFrameTurns();
  let polls=0,active=false;
  const source={pollMusicPage(){polls++;return active;}};
  assert.equal(turns.take({},true,0),false);
  assert.equal(turns.take(source,false,0),false);
  assert.equal(polls,0);
  for(let i=0;i<10;i++) assert.equal(turns.take(source,true,i),false);
  active=true;
  for(let i=0;i<6;i++) assert.equal(turns.take(source,true,10+i),true);
  assert.equal(turns.take(source,true,16),false);
  assert.equal(turns.take(source,true,1000),false);
  assert.equal(polls,16);
  turns.reset();
  assert.equal(turns.take(source,true,1000),true);
  assert.equal(turns.take(source,true,1119.9),true);
  assert.equal(turns.take(source,true,1120),false);
  assert.equal(polls,18);
});

test('play Worker yields every frame, falls back on slow pages and resets after read progress',async()=>{
  const {readFile}=await import('node:fs/promises');
  const {runInNewContext}=await import('node:vm');
  const code=await readFile(new URL('../../web/play-worker.mjs',import.meta.url),'utf8');
  const entry=code.slice(code.indexOf('async function loop('),code.indexOf('self.onmessage='))
    .replace("await import('./host/music_resume.mjs')",'helpers');
  const turns=[],observed=[],polls=[];
  const target={present:()=>0};
  let frame=0;
  function serviceMusic(){return frame!==11;}
  serviceMusic.buffered=()=>frame!==9;
  const rt={serviceMusic,attachDisplay(){},poll(){
    if (++frame===12) throw Error('test end');
    if (frame===8) serviceMusic.onRead();
    target.present();
    return {reason:'budget'};
  }};
  const source={receivedBytes:()=>0,pollMusicPage:()=>{
    polls.push(frame);
    return frame!==10;
  }};
  class Controller {
    constructor(options){this.signal=options;}
    setPriority(priority){this.signal.priority=priority;}
  }
  const loop=runInNewContext('let runtime;\n'+entry+'\nloop',{
    menuSettings:()=>()=>{},display:()=>target,shaderCompiler(){},createRuntime:()=>rt,unavailableBink:()=>({}),status(){},
    helpers:{musicFrameTurns,musicResume:s=>musicResume(s,Controller)},
    TaskController:Controller,scheduler:{yield(){},postTask(fn){turns.push('task');fn();}},
    performance:{now:()=>frame*16},setTimeout:()=>1,clearTimeout(){},
    yieldTask:async()=>turns.push('frame')
  });
  const metrics={sample(){},present(){},yield(){observed.push(frame);}};
  await assert.rejects(loop({}, {}, {}, {}, {}, {}, {}, {}, source,metrics,'',
    {musicResume:true,musicTimer:true}),/test end/);
  assert.deepEqual(polls,[1,2,3,4,5,6,8,10]);
  assert.deepEqual(turns,[...Array(6).fill('frame'),'task','frame','task','task','frame']);
  assert.deepEqual(observed,Array.from({length:11},(_,i)=>i+1));
});
