import assert from 'node:assert/strict';
import {test} from 'node:test';
import {readFileSync} from 'node:fs';
import {importRuns,instrument,summarize} from '../../tools/perf/import_runs.mjs';

const ref='InterlockedIncrement';
function make() {
  const p=importRuns();
  function call(name,thread=1,reason) {
    p.before();
    p.after({handled:!reason,symbol:'kernel32.dll!'+name,thread,reason});
  }
  function frame(offset) {
    p.before();
    p.mark(offset);
    p.after({handled:true,thread:1,symbol:'Present'});
  }
  frame(0);
  call(ref);
  frame(1);
  for (let i=0;i<32;i++) call(ref);
  p.cut('select'); // same task reselected when a quantum expires
  call(ref);
  call('GetCurrentThreadId');
  call('GetLastError');
  call('TlsGetValue');
  call('EnterCriticalSection');
  call('EnterCriticalSection',1,'wait');
  call(ref);
  p.cut('caller');
  call(ref);
  call(ref,2);
  p.after({reason:'io'}); // scheduler returned idle without entering Wasm
  for (let i=2;i<=44;i++) frame(i);
  const rows=p.take();
  const record={movement:{polls:24},sample:{frames:rows.frames.map(f=>({entries:f.entries})),
    calls:{top:[{name:'kernel32.dll!'+ref,count:37}]}}};
  return {rows,record};
}

test('honor select, turn limits, blocking, unsupported, thread and frame boundaries',()=>{
  const {rows,record}=make();
  const {first,steady}=summarize(rows,record);
  assert.equal(first.intervals,1);
  assert.deepEqual(first.results.refs.bins,{1:1});
  assert.equal(steady.intervals,43);
  assert.deepEqual(steady.results.refs.bins,{1:4,32:1});
  assert.deepEqual(steady.results.refs.ends,{select:1,unsupported:1,caller:1,thread:1,idle:1});
  assert.equal(steady.results.refs.internal,31);
  assert.equal(steady.results.refs.includingNext,32);
  for (const [i,name] of ['thread','errors','tls','critical'].entries())
    assert.deepEqual(steady.results[name].bins,{1:3,32:1,[i+2]:1});
});

test('reject mismatched frames, host totals and fabricated batch lengths',()=>{
  for (const change of [
    ({record})=>record.sample.frames[0].entries++,
    ({record})=>record.sample.calls.top[0].count++,
    ({rows})=>rows.steady.refs.bins[32]++
  ]) {
    const pair=make();
    change(pair);
    assert.throws(()=>summarize(pair.rows,pair.record),/mismatch/);
  }
});

test('require each production hook exactly once',()=>{
  for (const [path,key] of [['web/host/runtime.mjs','runtime'],['web/host/scheduler.mjs','scheduler'],
    ['tools/perf/walk_blocks.mjs','walk']]) {
    const source=readFileSync(new URL('../../'+path,import.meta.url),'utf8');
    assert.match(instrument(source,key),/globalThis.importRuns/);
    assert.throws(()=>instrument(source+source,key),/unexpected/);
  }
});
