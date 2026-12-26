import {test} from 'node:test';
import assert from 'node:assert/strict';
import {difference,menuLayers} from './menu_layers.mjs';

test('only changed RGB contributes to the inclusive layer bounds',()=>{
  const n=640*480,data=new Uint32Array(2*n);
  data[n]=0xff000000;
  assert.throws(()=>difference(data,0,1),/invisible/);
  data[2*n-1]=1;
  data[n+642]=0xffff;
  assert.deepEqual(difference(data,0,1),[2,1,639,479,2]);
});

test('mouse input requires both guest motion and matching cursor pixels',()=>{
  const device={createCommandEncoder:()=>({copyTextureToBuffer(){},finish(){}}),queue:{submit(){}}};
  const probe=menuLayers(device,{colorTexture:()=>({})});
  const n=640*480,data=new Uint32Array(n*10);
  const inputs=[],rt={receiveInput:e=>inputs.push(e)};
  for (const slot of [2,4,6,8]) data[n*slot]=0xff;
  function sample(frame,x,y,px,py) {
    const world=new Float32Array(16);
    world[12]=x;
    world[14]=y;
    probe.before({},frame,18,{primitives:2,world,image:{layout:{width:32,height:32,format:21}}});
    data.fill(0,0,n);
    data[py*640+px]=0xff00;
    probe.check(data,frame,19,rt);
  }
  sample(20,0,0,320,240);
  assert.throws(()=>sample(60,128,72,320,240),/cursor movement/);
  assert.throws(()=>sample(60,0,0,384,204),/cursor movement/);
  sample(60,128,72,384,204);
  sample(100,0,0,320,240);
  assert.deepEqual(inputs,[{type:'mousemove',dx:64,dy:-36},{type:'mousemove',dx:-64,dy:36}]);
  assert.equal(probe.result.labels.length,6);
  assert.equal(probe.result.pointers.length,3);
});
