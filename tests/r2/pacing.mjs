import test from 'node:test';
import assert from 'node:assert/strict';
import { createPacer } from '../../web/r2/pacing.mjs';

const chunk = 65536;
const hint = { priority: 'prefetch', expires: 4000 };
function setup(options) {
  let now = 0;
  const pacer = createPacer({ ...options, clock: () => now });
  return { ...pacer, time: () => now, at(t) { now = t; return pacer.poll(); } };
}

test('initial credit, idle gap, changing rate and cancellation never cause catch-up', () => {
  const p = setup();
  for (const key of ['a','b','c']) p.enqueue(key, 2 * chunk);
  assert.equal(p.poll().wakeAt, 31.25);
  assert.equal(p.at(31.25).id, 'a');
  p.cancel('a');
  p.finish('a');
  assert.equal(p.poll().wakeAt, 93.75);
  assert.equal(p.at(5000).id, 'b');
  assert.equal(p.at(5031.25).wakeAt, 5062.5);
  p.setRate(16 * chunk);
  assert.equal(p.poll().wakeAt, 5093.75);
  assert.equal(p.at(5093.75).id, 'c');
  assert.throws(() => p.setRate(33 * chunk), /rate/);
  assert.throws(() => p.at(0), /clock/);
});

test('priority and deadline, demand promotes a hint and protects all waiters', () => {
  const p = setup();
  p.enqueue('later', chunk, {deadline:1});
  p.enqueue('soon', chunk, {priority:'blocking', deadline:10});
  p.enqueue('urgent', chunk, hint);
  p.enqueue('urgent', chunk, {priority:'blocking', deadline:5});
  p.enqueue('urgent', chunk);
  const permit = p.poll();
  assert.equal(permit.id, 'urgent');
  p.cancel('urgent');
  p.clearHints();
  assert.equal(permit.signal.aborted, false);
  p.cancel('urgent');
  assert.equal(permit.signal.aborted, true);
  assert.equal(p.stats().flight, chunk);
  p.finish('urgent');
  assert.equal(p.at(31.25).id, 'soon');
  assert.equal(p.at(62.5).id, 'later');
});

test('in-flight byte cap binds even with connection slots available', () => {
  const p = setup({profile:'economy'});
  assert.throws(() => p.enqueue('big', chunk + 1), /bytes/);
  for (const key of ['a','b','c']) p.enqueue(key, chunk);
  assert.equal(p.poll().id, 'a');
  assert.equal(p.at(125).id, 'b');
  assert.equal(p.at(250).wakeAt, null);
  p.finish('a');
  assert.equal(p.poll().id, 'c');
});

test('speculative sub-bucket, bounded unused bytes, pause and expiry', () => {
  const p = setup({prefetchLimit:2 * chunk});
  assert.ok(p.enqueue('a', chunk, hint));
  assert.ok(p.enqueue('b', chunk, hint));
  assert.equal(p.enqueue('c', chunk, hint), false);
  assert.equal(p.poll().id, 'a');
  assert.equal(p.at(50).wakeAt, 4000);
  p.finish('a', true);
  assert.equal(p.stats().unusedBytes, chunk);
  assert.equal(p.poll().wakeAt, 156.25);
  p.pausePrefetch(true);
  assert.equal(p.at(200).wakeAt, 4000);
  p.pausePrefetch(false);
  const permit = p.poll();
  assert.equal(permit.id, 'b');
  p.consume('a');
  assert.ok(p.enqueue('c', chunk, hint));
  assert.equal(p.at(4000).wakeAt, null);
  assert.ok(permit.signal.aborted);
  assert.equal(p.stats().hints, 0);
  p.finish('b', true);
  assert.equal(p.stats().unusedBytes, 0);
});

test('reserve one slot for demand and protect promoted in-flight requests', () => {
  const p = setup({concurrency:2});
  p.enqueue('a', chunk);
  p.enqueue('b', chunk, hint);
  p.poll();
  assert.equal(p.at(100).wakeAt, 4000);
  p.finish('a');
  const permit = p.poll();
  assert.equal(permit.id, 'b');
  p.enqueue('b', chunk);
  p.clearHints();
  assert.equal(permit.signal.aborted, false);
  p.enqueue('c', chunk);
  assert.equal(p.at(200).id, 'c');
  p.finish('b', true);
  assert.equal(p.stats().unusedBytes, 0);
});

test('mixed sizes stay inside the token envelope for every event window', () => {
  const p = setup();
  const events = [];
  for (let i = 0; i < 300; i++) {
    const bytes = 21000 + (i * 65537) % 110000;
    p.enqueue(String(i), bytes);
    let result = p.poll();
    for (let tries = 0; !result.id && tries < 4; tries++) {
      assert.ok(Number.isFinite(result.wakeAt));
      result = p.at(result.wakeAt);
    }
    assert.equal(result.id, String(i));
    const previous = events.at(-1);
    const t = p.time();
    if (previous) assert.ok(t - previous.t >= previous.bytes / (32 * chunk) * 1000 - 1e-8);
    events.push({t, bytes});
    p.finish(result.id);
  }
  for (let i = 0; i < events.length; i++) {
    let sum = 0;
    for (let j = i; j < events.length; j++) {
      sum += events[j].bytes;
      assert.ok(sum <= (events[j].t - events[i].t) * 32 * chunk / 1000 + p.burst);
    }
  }
});

test('balanced audio counts the short window from dispatch after setup delay',()=>{
  let now=0;
  const p=createPacer({profile:'balanced-audio',clock:()=>now});
  now=2000;
  for (let i=0;i<4;i++) {
    const id=String(i);
    p.enqueue(id,chunk,{priority:'blocking'});
    assert.equal(p.poll().id,id);
    if (!i) now+=2.5;
    assert.equal(p.dispatch(id),now);
    assert.throws(()=>p.dispatch(id),/stale audio permit/);
    p.finish(id);
  }
  now=2100.01;
  p.enqueue('next',chunk,{priority:'blocking'});
  assert.equal(p.poll().wakeAt,2102.501);
  now=2102.501;
  assert.equal(p.poll().id,'next');
  p.finish('next');
});

test('a delayed 128 KiB charge stays in the one-second window across slot wrap',()=>{
  let now=0;
  const p=createPacer({profile:'balanced-audio',clock:()=>now});
  for (let i=0;i<16;i++) {
    now=1000+62.5*i;
    const id=String(i);
    p.enqueue(id,chunk*2);
    assert.equal(p.poll().id,id);
    if (!i) now+=1.5;
    assert.equal(p.dispatch(id),now);
    p.finish(id);
  }
  now=2000.01;
  p.enqueue('next',chunk*2);
  assert.equal(p.poll().wakeAt,2001.501);
  now=2001.501;
  assert.equal(p.poll().id,'next');
  p.finish('next');
  assert.throws(()=>p.dispatch('next'),/stale audio permit/);
});

test('setup does not spend ordinary pacing debt before the first network call',()=>{
  for (const [profile,step] of [['economy',125],['balanced',31.25],['fast',15.625],
                                 ['balanced-recovery',25]]) {
    let now=0;
    const p=createPacer({profile,clock:()=>now});
    for (const id of ['a','b']) p.enqueue(id,chunk);
    now=500;
    assert.equal(p.poll().id,'a');
    now=700;
    const sent=p.dispatch('a');
    p.finish('a');
    assert.equal(p.poll().wakeAt,700+step,profile);
    assert.equal(sent,700);
    now+=step;
    assert.equal(p.poll().id,'b');
  }
});
