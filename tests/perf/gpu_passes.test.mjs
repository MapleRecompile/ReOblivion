import {test} from 'node:test';
import assert from 'node:assert/strict';
import {durations,samplePasses,timedPass} from '../../tools/perf/gpu_passes.mjs';

test('subtract nanoseconds before conversion, allow overlapping passes and quantized zero',()=>{
  const a=2n**60n;
  assert.deepEqual(durations([a,a+11n,a+7n,a+14n,a+12n,a+12n],3),[3,1,18,14,11,14]);
  assert.equal(durations([0n,123n],1),undefined);
  assert.equal(durations([a,a-1n],1),undefined);
  assert.equal(durations([a,a],1),undefined);
});

test('no feature leaves descriptors unchanged and reports no samples',async()=>{
  const probe=samplePasses({features:new Set()});
  const desc={};
  assert.equal(timedPass({beginRenderPass:x=>x},desc),desc);
  probe.present(1,20);
  const stats=await probe.finish();
  assert.equal(stats.supported,false);
  assert.deepEqual(stats.rows,[]);
  probe.close();
});

test('busy slots drop whole samples, delayed maps resolve out of order and cleanup is bounded',async t=>{
  for (const [name,value] of Object.entries({GPUBufferUsage:{QUERY_RESOLVE:1,COPY_SRC:2,COPY_DST:4,MAP_READ:8},GPUMapMode:{READ:1}})) {
    if (globalThis[name]) continue;
    globalThis[name]=value;
    t.after(()=>{delete globalThis[name];});
  }
  const pending=[];
  let destroyed=0,submitted=0;
  const destroy=()=>destroyed++;
  const device={features:new Set(['timestamp-query']),
    createQuerySet:()=>({destroy}),
    createBuffer:()=>({destroy,unmap(){},mapAsync(){return new Promise(resolve=>pending.push(resolve));},
      getMappedRange(){return new BigUint64Array([11n,17n]).buffer;}}),
    createCommandEncoder:()=>({resolveQuerySet(){},copyBufferToBuffer(){},finish(){}}),
    queue:{submit(){submitted++;}}};
  const probe=samplePasses(device);
  try {
    const enc={beginRenderPass:x=>x};
    for(let i=1;i<=63;i++) {
      assert.equal(timedPass(enc,{},true).timestampWrites,undefined);
      const result=timedPass(enc,{});
      assert.equal(!!result.timestampWrites,i<57 && i%7===1);
      probe.present(i,30);
    }
    assert.equal(submitted,8);
    const done=probe.finish();
    for (const resolve of pending.reverse()) resolve();
    const stats=await done;
    assert.equal(stats.busy,1);
    assert.deepEqual(stats.rows,[1,8,15,22,29,36,43,50].map(i=>[i,30000,1,0,6,6,6,6,1]));
  } finally {probe.close();probe.close();}
  assert.equal(destroyed,24);
});
