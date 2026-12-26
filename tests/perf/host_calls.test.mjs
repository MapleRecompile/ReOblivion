import {test} from 'node:test';
import assert from 'node:assert/strict';
import {hostCalls} from '../../tools/perf/host_calls.mjs';

test('loading call counts exclude startup and unchanged symbols',()=>{
  const before=Object.freeze({old:24,a:100});
  assert.deepEqual(hostCalls(before,{old:24,a:103,b:5}),{
    total:8,distinct:2,top:[{name:'b',count:5},{name:'a',count:3}],other:0
  });
  assert.deepEqual(hostCalls(before,before),{total:0,distinct:0,top:[],other:0});
  assert.throws(()=>hostCalls(before,{a:101}),RangeError);
  assert.throws(()=>hostCalls(before,{old:24,a:99}),RangeError);
});

test('large counters stay exact and ties have a stable order across snapshots',()=>{
  const counts=Object.fromEntries([...('ponmlkjihgfedcba')].map(name=>[name,2]));
  counts.z=2**32+1;
  const result=hostCalls({},counts);
  assert.equal(result.total,2**32+33);
  assert.equal(result.distinct,17);
  assert.equal(result.other,10);
  assert.equal(result.top.map(x=>x.name).join(''),'zabcdefghijk');
});
