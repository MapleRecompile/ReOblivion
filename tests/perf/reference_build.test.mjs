import test from 'node:test';
import assert from 'node:assert/strict';
import {dispatchObjects,scanEngine,leanEngine,planeEngine} from '../../tools/perf/reference_build.mjs';

test('only the measured scan build can append its one verified reference object',()=>{
  const driver={source:'driver.cpp'},prefix={source:'prefix.cpp',
    sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const trial={objects:[driver,prefix],latePrefix:true,wasm:{sha256:scanEngine}};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  assert.equal(trial.objects.length,2);
  for(const override of [{objects:[prefix,driver]},{objects:[driver,prefix,prefix]},
      {objects:[driver,{...prefix,sha256:'0'.repeat(64)}]},{latePrefix:false},
      {wasm:{sha256:'0'.repeat(64)}}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object|dispatch build/);
  assert.equal(dispatchObjects({objects:trial.objects}),trial.objects);
});

test('bind plane controls to their own late object and reject swapped builds',()=>{
  const driver={source:'driver.cpp'};
  const plane={source:'prefix.cpp',sha256:'fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4'};
  const scan={source:'prefix.cpp',sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const trial={objects:[driver,plane],latePrefix:true,wasm:{sha256:planeEngine}};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  for (const override of [{objects:[driver,scan]},{wasm:{sha256:scanEngine}},
      {objects:[driver,scan,plane]},{objects:[plane,driver]},{latePrefix:false}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object/);
});

test('only the pinned lean derivative shares the original scan prefix and must identify its base',()=>{
  assert.equal(leanEngine,'6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc');
  const driver={source:'driver.cpp'},prefix={source:'prefix.cpp',
    sha256:'0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'};
  const raw={objects:[driver,prefix],latePrefix:true,wasm:{sha256:leanEngine}};
  const postLink={mode:'lean',base:scanEngine};
  const trial={...raw,postLink};
  assert.deepEqual(dispatchObjects(trial),[driver]);
  assert.deepEqual(trial.objects,[driver,prefix]);
  assert.throws(()=>dispatchObjects(raw),/postLink/);
  for (const bad of [null,false,{},[],{mode:'lean'},{base:scanEngine},{...postLink,base:leanEngine},
      {...postLink,base:planeEngine},{...postLink,mode:'other'},{...postLink,extra:true}])
    assert.throws(()=>dispatchObjects({...raw,postLink:bad}),/postLink/);
  for (const sha256 of [scanEngine,planeEngine,leanEngine.toUpperCase(),'0'.repeat(64)])
    assert.throws(()=>dispatchObjects({...trial,wasm:{sha256}}),/postLink/);
  for (const override of [{objects:[prefix,driver]},{objects:[driver,prefix,prefix]},
      {objects:[driver,{...prefix,sha256:'0'.repeat(64)}]},{latePrefix:false}])
    assert.throws(()=>dispatchObjects({...trial,...override}),/scan object/);
});
