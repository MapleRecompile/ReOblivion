import test from 'node:test';
import assert from 'node:assert/strict';
import {sceneDriver} from '../../web/host/scene_driver.mjs';

function fixture(stops,active=true) {
  const memory=new WebAssembly.Memory({initial:1});
  const cpu=new Uint32Array(memory.buffer,32,9);
  const runs=[],pcs=[];
  const w={memory,regs:()=>32,run(n) {
    runs.push(n);
    const [reason,pc]=stops.shift();
    cpu[8]=pc;
    return reason;
  }};
  const handler={active:()=>active,resume({reason,pc}) {
    assert.equal(reason,'unmapped');
    pcs.push(pc);
    return pc===0x400168 || pc===0x400188;
  }};
  const driver=sceneDriver(w,()=>handler);
  assert.equal(driver.memory,w.memory);
  return {runs,pcs,handler,run:driver.run};
}

test('short scene calls stop at the first import, fault or unrecognized guest address',()=>{
  for (const status of [1,2,3,4,9]) {
    const {run,pcs,runs}=fixture([[3,0x400168],[3,0x400188],[status,0x501234]]);
    assert.equal(run(65536),status);
    assert.deepEqual(runs,[65536,1024,1024]);
    assert.deepEqual(pcs,status===3?[0x400168,0x400188,0x501234]:[0x400168,0x400188]);
  }
});

test('the scene driver leaves inactive scenes and diagnostic budgets alone and bounds long chains',()=>{
  for (const [budget,active] of [[1,true],[65536,false]]) {
    const {run,pcs,runs}=fixture([[3,0x400168]],active);
    assert.equal(run(budget),3);
    assert.deepEqual(runs,[budget]);
    assert.deepEqual(pcs,[]);
  }
  const {run,pcs,runs}=fixture(Array(33).fill([3,0x400168]));
  assert.equal(run(65536),3);
  assert.equal(runs.length,33);
  assert.equal(pcs.length,32);
  const stretch=fixture([[3,0x400168],[0,0x401000],[0,0x402000]]);
  assert.equal(stretch.run(65536),0);
  assert.deepEqual(stretch.runs,[65536,1024,65536]);
});

test('all scenes use grouped dispatch but only active handlers resume continuations',()=>{
  let active=false;
  const calls=[],memory=new WebAssembly.Memory({initial:1});
  const driver=sceneDriver({memory,regs:()=>0,
    run:n=>{calls.push(['regular',n]);return 2;},
    run_scene:n=>{calls.push(['scene',n]);return calls.length===3?3:n===1024?0:2;}
  },()=>({active:()=>active,resume:()=>true}));
  assert.equal(driver.run(65536),2);
  active=true;
  assert.equal(driver.run(1),2);
  assert.equal(driver.run(65536),2);
  active=false;
  assert.equal(driver.run(65536),2);
  assert.deepEqual(calls,[['scene',65536],['regular',1],
    ['scene',65536],['scene',1024],['scene',65536],['scene',65536]]);
});

test('only a recognized allocator entry may resume across an import',()=>{
  const {run,handler,runs}=fixture([[2,0xc00160],[2,0xc00160],[2,0xc00180]]);
  let calls=0;
  handler.allocate=cpu=>{
    assert.equal(cpu[8],0xc00160);
    return ++calls===1;
  };
  assert.equal(run(65536),2);
  assert.equal(run(65536),2);
  assert.deepEqual([calls,...runs],[2,65536,1024,65536]);
});

test('a temporary reference can resume at increment only, with ordinary releases still reported',()=>{
  const {run,handler,runs}=fixture([[2,0xc00190],[2,0xc001a0]]);
  handler.temporary=cpu=>{
    assert.equal(cpu[8],0xc00190);
    return true;
  };
  assert.equal(run(65536),2);
  assert.deepEqual(runs,[65536,1024]);
});

test('only active convex markers can use Wasm support, with JS fallback on rejection',()=>{
  for (const active of [true,false]) {
    const memory=new WebAssembly.Memory({initial:1});
    const cpu=new Uint32Array(memory.buffer,0,9);
    let hits=0,resumes=0;
    const driver=sceneDriver({memory,regs:()=>0,
      run(){cpu[8]=0x400180;return 3;},
      scene_support:()=>++hits===1
    },()=>({active:()=>active,resume(){resumes++;return false;}}));
    assert.equal(driver.run(65536),3);
    assert.deepEqual([hits,resumes],active?[2,1]:[0,0]);
  }
});
