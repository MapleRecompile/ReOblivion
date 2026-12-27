import {test} from 'node:test';
import assert from 'node:assert/strict';
import {simulate} from '../../tools/perf/door_pacing.mjs';

test('late prefetch joins demand and wrong guesses stay charged',()=>{
  const pages=[['a',65536],['b',65536]];
  assert.equal(simulate(pages,[]).prefetchBytes,0);
  const early=simulate(pages,pages);
  assert.equal(early.readyBytes,131072);
  assert.equal(early.serviceMs,0);
  const late=simulate(pages,pages,{lead:20});
  assert.equal(late.lateBytes,65536);
  assert.equal(late.peakIssuedBytes1s,131072);
  const wrong=simulate(pages,[['c',12345],pages[0]]);
  assert.equal(wrong.unusedBytes,12345);
  assert.equal(wrong.readyBytes,65536);
  assert.equal(wrong.prefetchBytes,77881);
});

test('prefetch and total starts stay bounded when all guesses are right',()=>{
  const pages=Array.from({length:460},(_,i)=>[String(i),65536]);
  for (const [profile,rate] of [['economy',524288],['balanced',2097152],['fast',4194304]]) {
    const model=simulate(pages,pages,{profile});
    assert.ok(model.prefetchBytes<=2097152);
    assert.ok(model.peakIssuedBytes1s<=rate+65536);
    assert.equal(model.prefetchBytes,model.readyBytes+model.lateBytes);
    assert.ok(model.serviceMs<simulate(pages,[],{profile}).serviceMs);
  }
});
