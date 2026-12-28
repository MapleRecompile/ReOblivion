import {test} from 'node:test';
import assert from 'node:assert/strict';
import {checkArgs,reduce} from '../../tools/perf/chrome_cpu.mjs';

test('profile only an isolated headless acceptance launch',()=>{
  const args=['--headless','--user-data-dir=/tmp/profile','http://127.0.0.1:12345/'];
  checkArgs(args);
  for (const bad of [args.slice(1),[args[0],args.at(-1)], [...args,'https://example.org/'],
    ['--remote-debugging-port=9222',...args]]) assert.throws(()=>checkArgs(bad));
});

test('count exclusive game leaves by script, redact URLs and other worker details',()=>{
  const nodes=[
    ['1','zone_006d8000(X86*, int)'],['1','dispatch(X86*, int)'],['1','fn_00401000(X86*)'],
    ['1','unit_00571000(X86*)'],['1','run'],['2','run'],['3','foo','http://127.0.0.1:12345/private/driver.mjs'],
    ['4','(idle)','']
  ].map(([scriptId,functionName,url='wasm://wasm/aabbccdd'],id)=>({id,callFrame:{scriptId,functionName,url}}));
  const profile={nodes,samples:[0,1,2,3,4,5,6,7],timeDeltas:[1,3,6,7,3,4,5,1001],startTime:9,endTime:1039};
  const result=reduce(profile);
  assert.equal(result.elapsedUs,1030);
  assert.equal(result.gaps,1);
  assert.deepEqual(result.rows,[['zone','006d8000',1,0],['router','dispatch',1,0],['fn','00401000',1,0],
    ['unit','00571000',1,0],['router','run',0,1],['otherWasm','otherWasm',0,1],
    ['js','driver.mjs',0,1],['idle','idle',0,1]]);
});
