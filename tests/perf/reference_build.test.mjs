import test from 'node:test';
import assert from 'node:assert/strict';
import {dispatchObjects,scanEngine,planeEngine} from '../../tools/perf/reference_build.mjs';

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
