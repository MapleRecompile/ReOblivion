// Isolate D3D9 host argument validation and state decoding. No Wasm, GPU,
// traffic or frame pacing. Use samples to compare revisions, never as FPS.
import {deviceState} from '../../web/host/d3d_state.mjs';
import {indexedDraw} from '../../web/host/d3d_draw.mjs';

const state=deviceState({},640,480);
const target={drawIndexed:p=>p.diffuse[0]};
const buffer={gpu:{},size:2048,ensure:()=>0,format:101};
const stream={buffer,offset:0,stride:20},buffers={binding:()=>stream},args=[4,0,0,4,0,2];
for (const [key,value] of [[1,2],[2,0],[5,0]]) state.call('SetTextureStageState',0,key,value);
const samples=[],calls=10000;
let sum=0;
for (let i=0;i<8;i++) {
  const begin=performance.now();
  for (let j=0;j<calls;j++) sum+=indexedDraw(target,buffers,null,state,258,true,null,args);
  samples.push(+(1000*(performance.now()-begin)/calls).toFixed(2));
}
if (sum!==0) throw Error('unexpected draw result');
console.log(JSON.stringify({node:process.version,callsPerSample:calls,microsecondsPerDraw:samples}));
