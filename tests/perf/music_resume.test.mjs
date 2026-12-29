import test from 'node:test';
import assert from 'node:assert/strict';
import {musicResume} from '../../tools/perf/music_resume.mjs';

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
