import test from 'node:test';
import assert from 'node:assert/strict';
import {importSpikes} from '../../tools/perf/import_spikes.mjs';

test('ignore launch calls and keep the busiest frame across import symbol and site changes',()=>{
  const s=importSpikes(5);
  s.commit(1,'preload');
  s.start();
  s.commit(2,'first');
  s.present(1,200,4);
  s.commit(3,'a');
  s.commit(3,'b');
  s.commit(4,'a');
  s.commit(3,'a');
  s.present(2,50,5,250);
  s.commit(4,'later');
  s.present(3,80,4);
  assert.deepEqual(s.take(),{total:6,peak:{frame:2,ms:50,draws:5,endMs:250,count:4,dropped:0,
    top:[{site:3,symbol:'a',hits:2},{site:3,symbol:'b',hits:1},{site:4,symbol:'a',hits:1}]}});
  assert.throws(()=>s.take(),/empty/);
  for (let i=0;i<7;i++) s.commit(4,'overflow');
  s.present(4,80,1);
  const {peak,total}=s.take();
  assert.deepEqual([total,peak.dropped,peak.top[0].hits],[7,2,5]);
});

test('inspect only the tail jump to EnterCriticalSection and retain the busiest snapshot',()=>{
  const s=importSpikes(8);
  s.start();
  for (const next of [6,6,7]) s.commit(0x401010,'kernel32.dll!EnterCriticalSection',next);
  s.commit(0x401020,'kernel32.dll!LeaveCriticalSection',8);
  s.present(1,99,12);
  s.commit(0x401010,'kernel32.dll!EnterCriticalSection',20);
  s.present(2,33,15);
  assert.deepEqual(s.take().peak.enterReturns,[[6,2],[7,1]]);
});
