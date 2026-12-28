// Exercise programmable indexed draws through the synchronous packet decoder.
// No Wasm or GPU. Vary how many sampler slots change before each draw.
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
const [base='.',candidate='.',count='4',changes='1']=process.argv.slice(2);
const slots=Number(count),updates=Number(changes),render=process.argv.includes('--render');
assert.ok(Number.isInteger(slots) && slots>=1 && slots<=16);
assert.ok(Number.isInteger(updates) && updates>=0 && updates<=slots);
const calls=10000,rounds=17;
async function prepare(dir) {
  const load=name=>import(pathToFileURL(resolve(dir,'web/host/'+name+'.mjs')));
  const {deviceState}=await load('d3d_state');
  const {indexedDraw}=await load('d3d_draw');
  const state=deviceState({},640,480);
  const samplers=Array.from({length:slots},(_,index)=>({index,type:'2d'}));
  const program={vs:{},ps:{result:{reflection:{samplers}}},elements:[[0,0,2,0,0,0]],constants:{}};
  const buffer={gpu:{},size:2048,ensure:()=>0,format:101};
  const stream={buffer,offset:0,stride:20},buffers={binding:()=>stream};
  const image={layout:{format:21}},textures={sample:()=>image};
  const args=[4,0,0,4,0,2];
  let total=0;
  const target={drawProgrammable(packet) {
    if (render) total+=packet.cull+packet.mask;
    for (const slot of packet.images) total+=slot.min+slot.mag+slot.mip+slot.bias;
    return 0;
  }};
  return ()=>{
    total=0;
    const begin=performance.now();
    for (let i=0;i<calls;i++) {
      if (render) {
        state.call('SetRenderState',22,2+(i&1));
        state.call('SetRenderState',168,7+8*(i&1));
      }
      for (let j=0;j<updates;j++) {
        state.call('SetSamplerState',j,5,2-(i&1));
        state.call('SetSamplerState',j,6,1);
      }
      if (indexedDraw(target,buffers,textures,state,258,true,null,args,program)!==0) throw Error('draw failed');
    }
    const elapsed=performance.now()-begin;
    assert.equal(total,calls*(2*slots+updates/2+(render?13.5:0)));
    return elapsed;
  };
}
const runs=[await prepare(base),await prepare(candidate)],times=[[],[]];
for (let i=-3;i<rounds;i++) for (const k of i%2?[1,0]:[0,1]) {
  const ms=runs[k]();
  if (i>=0) times[k].push(ms);
}
const medianMs=times.map(list=>list.sort((a,b)=>a-b)[8]);
console.log(JSON.stringify({calls,rounds,slots,updates,render,medianMs}));
