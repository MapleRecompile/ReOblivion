import {test} from 'node:test';
import assert from 'node:assert/strict';
import {leaf,summarize,windowProbe,instrument} from '../../tools/perf/walk_cpu.mjs';

test('count only sampled leaves and strip local URLs and operand details',()=>{
  const url='wasm://wasm/oblivion.wasm-a123';
  const nodes=[{id:1,children:[2],callFrame:{url,functionName:'run'}},
    {id:2,callFrame:{url,functionName:'zone_006d8000(X86*, unsigned int)'}},
    {id:3,callFrame:{url:'file:///private/data/runtime.mjs',functionName:'handler'}},
    {id:4,callFrame:{url:'',functionName:'(idle)'}}];
  const result=summarize({nodes,samples:[1,2,3,2,4],timeDeltas:[1,300,50,2000,500]});
  assert.equal(result.samples,5);
  assert.equal(result.gaps,1);
  assert.deepEqual(result.rows,[['zone','006d8000',1,1],['router','run',1,0],
    ['js','runtime.mjs',1,0],['idle','idle',0,1]]);
  assert.deepEqual(leaf({url,functionName:'unit_00401000(X86*)'}),['unit','00401000']);
  assert.deepEqual(leaf({url,functionName:'fn_00401000(X86*)'}),['fn','00401000']);
  assert.deepEqual(leaf({url:'wasm://wasm/different',functionName:'run'}),['otherWasm','otherWasm']);
  assert.throws(()=>summarize({nodes,samples:[],timeDeltas:[]}),/missing CPU/);
});

test('attach once and reject accidental probe drift',()=>{
  const anchor='player.present(runtime,index);';
  assert.match(instrument(anchor),/player.present\(runtime,index\);cpuPresent/);
  for (const bad of ['',anchor+anchor]) assert.throws(()=>instrument(bad),/unexpected trace/);
  for (const n of [1,49,1100,NaN]) assert.throws(()=>windowProbe(n,()=>{}),/bad sampling/);
  const accept=windowProbe(200,()=>{});
  for (const n of [NaN,-1,1,2,3]) accept(n);
  assert.throws(()=>accept(5),/nonconsecutive/);
});

test('control window uses the same bounds without starting the inspector',()=>{
  let result;
  const accept=windowProbe(0,value=>{result=value;});
  for(let i=0;i<=43;i++) accept(i);
  assert.equal(result,undefined);
  accept(44);
  assert.equal(result.interval,0);
  assert.ok(result.cpuUs>=0);
  assert.equal(result.rows,undefined);
});
