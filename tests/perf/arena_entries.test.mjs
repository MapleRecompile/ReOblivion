import assert from 'node:assert/strict';
import test from 'node:test';
import {guarded,measure} from '../../tools/perf/arena_entries.mjs';

test('restore both the pointer slot and null page on normal and exceptional exits',()=>{
  const bytes=new Uint8Array(64+4096).fill(77);
  const step=guarded(bytes,(_,k)=>{
    assert.equal(bytes[48],77);
    assert.equal(bytes[65],77);
    bytes[48]=42;
    bytes[65]=12;
    if(k) throw Error('stopped');
    return {reason:0};
  });
  assert.deepEqual(step(1,0).changes,[[48,42],[65,12]]);
  assert.throws(()=>step(1,1),/stopped/);
  assert.ok(bytes.every(n=>n===77));
});

test('do not lose failed cases or count them as matching traps',()=>{
  const run=(p,k)=>({reason:k>5?'trap':0,last:p,changes:k>4?[[48,1],[65,1]]:[]});
  const result=measure([123],run,(p,k)=>k%3?run(p,k):{...run(p,k),last:1});
  assert.deepEqual(result,{entries:1,complete:4,traps:1,other:0,wrapped:3,nullPage:3,
    errors:[0,3,6].map(k=>['7b',k,['last']])});
});
