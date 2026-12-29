import test from 'node:test';
import assert from 'node:assert/strict';
import {musicResume} from '../../web/host/music_resume.mjs';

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
