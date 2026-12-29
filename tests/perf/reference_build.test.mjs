import test from 'node:test';
import assert from 'node:assert/strict';
import {dispatchObjects,scanEngine} from '../../tools/perf/reference_build.mjs';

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
