import {test} from 'node:test';
import assert from 'node:assert/strict';
import {followBranches} from '../../tools/perf/branch_paths.mjs';
import {sceneBlocks} from '../../tools/perf/scene_blocks.mjs';

const trace=followBranches([[[1,2,8],[2,9,3],[3,4,5]]]);

test('count each visited edge and distinguish budget boundaries, alternate exits and stops',()=>{
  const seen=[];
  let pc=2,stop=0;
  const d={run(n){assert.equal(n,1);if (!stop) pc++;return stop;},pc:()=>pc,last:()=>pc-1};
  const visit=trace(d,id=>seen.push(id));
  assert.equal(visit(0,20),undefined);
  assert.deepEqual(visit(1,1),{used:1,status:0});
  assert.deepEqual(seen.splice(0),[0,5,10]);
  pc=8;
  assert.deepEqual(visit(1,5),{used:0,status:0});
  assert.deepEqual(seen.splice(0),[1]);
  pc=2;
  assert.deepEqual(visit(1,4),{used:2,status:0});
  assert.deepEqual(seen.splice(0),[0,5,8]);
  pc=2;stop=7;
  assert.deepEqual(visit(1,4),{used:0,status:7});
  assert.deepEqual(seen.splice(0),[0,7]);
  pc=99;
  assert.throws(()=>visit(1,4),/successor/);
});

test('random followups debit the outer budget and propagate an inner stop exactly once',()=>{
  let pc=0,visits=0;
  const d={run(n){pc+=n;return 0;},pc:()=>pc,last:()=>pc-1};
  const sample=sceneBlocks(d,2,false,undefined,(va,left)=>{
    visits++;
    const used=Math.min(left,3);
    d.run(used);
    return {used,status:visits===20?5:0};
  });
  assert.equal(sample.run(34),0);
  assert.equal(pc,34);
  assert.equal(sample.run(4096),5);
  assert.equal(visits,20);
  assert.ok(pc<4096);
  assert.throws(()=>sceneBlocks(d,2,false,undefined,(_,n)=>({used:n+1})).run(4096),/budget/);
});
