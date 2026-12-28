// CPU-side programmable rendering only. Both versions use fresh renderers and
// deterministic fake GPU objects. The counters are commands, not GPU timings.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

globalThis.GPUBufferUsage={UNIFORM:1,COPY_DST:2};
globalThis.GPUShaderStage={VERTEX:1,FRAGMENT:2};
const [base='.',candidate='.',size='10',count='4']=process.argv.slice(2);
const batch=Number(size),slots=Number(count);
assert.ok(Number.isInteger(batch) && batch>0 && batch<=530);
assert.ok(Number.isInteger(slots) && slots>=0 && slots<=16);
const draws=5300,rounds=13;
async function prepare(dir) {
  const {programRenderer}=await import(pathToFileURL(resolve(dir,'web/gpu/programmable.mjs')));
  let calls,state,sum,groups=0,serial=0;
  const pass={
    setPipeline(p) { calls.pipeline++; state.pipeline=p.id; },
    setBindGroup(i,g,offsets) {
      calls.bind++;
      state.bind=g.id+offsets[0]+offsets[1];
    },
    setVertexBuffer(i,b,offset) { calls.vertex++; state.vertex=b.id+offset; },
    setIndexBuffer(b,format) { calls.index++; state.index=b.id+(format==='uint32'?4:2); },
    setViewport(x,y,w,h,z0,z1) { calls.viewport++; state.viewport=x+y+w+h+z0+z1; },
    drawIndexed(n,instances,start,base) {
      calls.draw++;
      sum=(sum+state.pipeline+state.bind+state.vertex+state.index+state.viewport+n+start+base)>>>0;
    },
    end(){}
  };
  const device={
    createBuffer:()=>({destroy(){}}),
    createSampler:options=>({options}),
    createBindGroup:()=>({id:++groups}),
    createBindGroupLayout:({entries})=>entries,
    createPipelineLayout:({bindGroupLayouts})=>bindGroupLayouts,
    createRenderPipelineAsync:async({layout})=>({id:++serial,getBindGroupLayout:i=>layout[i]}),
    createCommandEncoder:()=>({beginRenderPass(){state={};return pass;},finish:()=>({})}),
    queue:{
      writeBuffer(b,offset,src,start,n) {
        calls.upload++;
        sum=(sum+offset+n+src[start]+src[start+n-1])>>>0;
      },
      submit(){calls.submit++;}
    }
  };
  const common={version:{major:2},floatDefaults:[],intDefaults:[],boolDefaults:[],
    intRegionBytes:0,boolRegionBytes:0,samplers:[]};
  const vs={result:{reflection:{...common,kind:'vertex',inputs:[{usage:0,usageIndex:0,location:0}],
    floatRegionBytes:768,viewportOffset:768,uniformBytes:784}}};
  const samplers=Array.from({length:slots},(_,index)=>({index,type:'2d',
    textureBinding:2+index*2,samplerBinding:3+index*2}));
  const ps={result:{reflection:{...common,kind:'pixel',floatRegionBytes:192,uniformBytes:192,
    samplers,colorOutputs:[0]}}};
  const bank=n=>({F:new Uint8Array(n),I:new Uint8Array(256),B:new Uint8Array(64)});
  const materials=Array.from({length:32},(_,i)=>samplers.map(s=>({
    s,image:{texture:{createView:()=>({})},lod:i&1},u:'repeat',v:'repeat',mip:2,min:2,mag:2
  })));
  const packet={vs,ps,stride:12,elements:[[0,0,2,0,0,0]],images:materials[0],
    constants:{vs:bank(4096),ps:bank(3584)},indexSize:2,strip:true,write:true,
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{buffer:{id:1}},indices:{buffer:{id:2}},
    offset:0,start:0,base:0,primitives:3};
  const renderer=programRenderer(device,{batch:true});
  const target={rtv:{},dsv:{},width:640,height:480},translator={linkShaderSemantics:()=>({ok:true})};
  for (const cull of [2,3]) {
    packet.cull=cull;
    const pending=renderer.draw(target,translator,packet);
    assert.equal(pending.pending,'io');
    await pending.ready;
  }
  return {
    run(){
      calls={pipeline:0,bind:0,vertex:0,index:0,viewport:0,draw:0,upload:0,submit:0};
      sum=0;
      const start=performance.now();
      for (let j=0;j<draws;j++) {
        packet.images=materials[(j>>>1)%32];
        packet.cull=2+((j>>>2)&1);
        packet.offset=(j>>>1)*12;
        packet.start=j*3;
        packet.constants.vs.F[0]=j;
        packet.constants.ps.F[16]=j>>>2;
        if (renderer.draw(target,translator,packet)!==0) throw Error('draw failed');
        if ((j+1)%batch===0) renderer.flush();
      }
      renderer.flush();
      return {ms:performance.now()-start,sum,calls,stats:renderer.stats()};
    },
    close:renderer.close
  };
}
const runs=[await prepare(base),await prepare(candidate)],times=[[],[]];
const results=[];
for (let r=-3;r<rounds;r++) {
  for (const i of r%2?[1,0]:[0,1]) {
    const result=runs[i].run();
    results[i]=result;
    if (r>=0) times[i].push(result.ms);
    assert.equal(result.calls.draw,draws);
  }
  assert.equal(results[0].sum,results[1].sum);
  assert.deepEqual(results[0].stats,results[1].stats);
}
for (const run of runs) run.close();
const medianMs=times.map(ms=>ms.sort((a,b)=>a-b)[rounds>>1]);
console.log(JSON.stringify({rounds,draws,batch,slots,medianMs,commands:results.map(r=>r.calls)}));
