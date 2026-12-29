import test from 'node:test';
import assert from 'node:assert/strict';
import {recorder} from '../../tools/perf/worker_soak.mjs';

test('trace keeps only engine durations on the marked worker and no event arguments',()=>{
  let result,config;
  const rec=recorder('worker-v8-',msg=>config=msg.params.traceConfig,r=>result=r);
  rec.start();
  assert.ok(config.includedCategories.includes('v8'));
  rec.receive({id:1});
  const event={cat:'v8',pid:3,tid:4,ts:100,tts:90,args:{text:'hidden'}};
  rec.receive({method:'Tracing.dataCollected',params:{value:[
    {...event,name:'worker-v8-1',cat:'blink.user_timing'},
    {...event,name:'V8.GC_SCAVENGER',ph:'X',dur:5},
    {...event,name:'V8.CompileCode',ph:'B'},
    {...event,name:'V8.Execute',ph:'B',ts:101},
    {...event,ph:'E',ts:102},
    {...event,ph:'E',ts:103},
    {...event,name:'V8.GC_SCAVENGER',ph:'X',dur:2,tid:20},
    {...event,name:'V8.GC_SCAVENGER',ph:'X',dur:3,pid:9}
  ]}});
  rec.receive({method:'Tracing.tracingComplete',params:{}});
  assert.deepEqual(result,{marks:[[1,3,4,100,90]],spans:[[3,4,100,105,'gc'],[3,4,100,103,'jit']]});
});
