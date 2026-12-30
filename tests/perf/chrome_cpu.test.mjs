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
  nodes[6].callFrame.lineNumber=0;
  const result=reduce(profile);
  assert.deepEqual(result.jsLocations,[['driver.mjs:1',1]]);
  const extra={id:9,callFrame:{...nodes[6].callFrame,functionName:'other'}};
  const merged=reduce({...profile,nodes:[...nodes,extra],samples:[9,...profile.samples.slice(1)]});
  assert.deepEqual(merged.jsLocations,[['driver.mjs:1',2]]);
  assert.ok(!JSON.stringify(merged).includes('private/'));
  assert.equal(result.elapsedUs,1030);
  assert.equal(result.gaps,1);
  assert.deepEqual(result.rows,[['zone','006d8000',1,0],['router','dispatch',1,0],['fn','00401000',1,0],
    ['unit','00571000',1,0],['router','run',0,1],['otherWasm','otherWasm',0,1],
    ['js','driver.mjs',0,1],['idle','idle',0,1]]);
});

test('retain just relative sample times and sanitized leaf labels for frame alignment',()=>{
  const profile={startTime:123,endTime:2123,nodes:[
    {id:14,callFrame:{functionName:'zone_00410000(X86*)',url:'wasm://wasm/other',scriptId:'1'}},
    {id:4,callFrame:{functionName:'not-retained',url:'http://127.0.0.1:4532/private/sub/runtime.mjs',scriptId:'2'}}
  ],samples:[14,4,14],timeDeltas:[50,70,110]};
  assert.deepEqual(reduce(profile,true),{elapsedUs:2000,labels:[['zone','00410000'],['js','runtime.mjs']],
    ticks:[[50,0],[120,1],[230,0]]});
  assert.throws(()=>reduce({...profile,samples:[14,4,788]},true),/invalid spike/);
  assert.throws(()=>reduce({...profile,timeDeltas:[]},true),/missing spike/);
});

test('phase profiles merge equivalent JS leaves without exposing symbols or clock epochs',()=>{
  const nodes=['draw.mjs','draw.mjs','draw.mjs','spike_anchor.mjs'].map((name,id)=>({id,
    callFrame:{functionName:'hidden',url:'http://127.0.0.1:3000/private/'+name,lineNumber:id>>1,scriptId:'1'}}));
  const result=reduce({nodes,samples:[1,0,2,3],startTime:300,endTime:380,timeDeltas:[1,4,2,7]},'phases');
  assert.deepEqual(result,{elapsedUs:80,labels:[['js','draw.mjs:1'],['js','draw.mjs:2'],['js','spike_anchor.mjs']],
    ticks:[[1,0],[5,0],[7,1],[14,2]]});
});
