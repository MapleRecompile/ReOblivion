// Compare the descriptors and index bindings actually consumed at draw time.
import assert from 'node:assert/strict';
import {pathToFileURL} from 'node:url';
import {resolve} from 'node:path';

globalThis.GPUBufferUsage={UNIFORM:1,COPY_DST:2};
globalThis.GPUShaderStage={VERTEX:1,FRAGMENT:2};
const symbol='@com!IDirect3DDevice9#82.DrawIndexedPrimitive';
const site=0x6cbf07;

async function trial(mode) {
  const load=name=>import(pathToFileURL(resolve(process.argv[2],mode,name)));
  await load('web/gpu/display.mjs');
  const {programRenderer}=await load('web/gpu/programmable.mjs');
  const prep=await load('tools/perf/draw_prepare.mjs');
  const draws=[],uploads=[];
  let pipeline,index,links=0;
  const pass={
    setBindGroup(){},setVertexBuffer(){},setViewport(){},end(){},
    setIndexBuffer(_,size){index=size;},
    setPipeline(p){pipeline=p;},
    drawIndexed(...args){draws.push({pipeline,index,args});}
  };
  const device={
    createBuffer:()=>({destroy(){}}),
    createBindGroupLayout:({entries})=>entries,
    createPipelineLayout:({bindGroupLayouts})=>bindGroupLayouts,
    createBindGroup:()=>({}),
    async createRenderPipelineAsync(descriptor) {
      links++;
      return structuredClone(descriptor);
    },
    createCommandEncoder:()=>({beginRenderPass:()=>pass,finish(){}}),
    queue:{submit(){},writeBuffer(_,offset,data,start,n){uploads.push([offset,data.slice(start,start+n)]);}}
  };
  const reflection={version:{major:2},floatDefaults:[],intDefaults:[],boolDefaults:[],
    floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:16,samplers:[]};
  const vs={result:{reflection:{...reflection,kind:'vertex',inputs:[{usage:0,usageIndex:0,location:0}],
    viewportOffset:16,uniformBytes:32}}};
  const ps={result:{reflection:{...reflection,kind:'pixel',colorOutputs:[0]}}};
  const target={rtv:{},dsv:{},width:640,height:480};
  const translator={linkShaderSemantics:()=>({ok:true})};
  const bank=()=>({F:new Uint8Array(16),I:new Uint8Array(),B:new Uint8Array()});
  const constants={vs:bank(),ps:bank()};
  const packet={vs,ps,constants,images:[],stride:12,strip:false,write:true,indexSize:2,
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{buffer:{}},indices:{buffer:{}},
    offset:0,start:0,base:0,primitives:3};
  const renderer=programRenderer(device,{batch:true});
  const draw=()=>renderer.draw(target,translator,packet);
  async function submit() {
    constants.vs.F[0]++;
    let status=draw();
    if (status.pending==='io') {
      assert.equal(draw().ready,status.ready);
      prep.blocked({symbol,site,thread:2,ready:status.ready});
      await status.ready;
      prep.wake(draws.length+1,3,{symbol,site,thread:2});
      status=draw();
    }
    assert.equal(status,0);
  }
  for (let i=0;i<257;i++) {
    packet.elements=[[0,0,2,0,0,0]];
    await submit();
  }
  packet.indexSize=4;
  await submit();
  const first=prep.take();
  assert.equal(links,mode==='baseline'?258:1);
  assert.equal(first.wakes.length,links);
  assert.equal(first.starts['program-new'],1);
  if (mode==='baseline') {
    assert.equal(first.starts['program-declaration'],256);
    assert.equal(first.starts['program-index'],1);
  }
  assert.equal(draws.at(-2).index,'uint16');
  assert.equal(draws.at(-1).index,'uint32');
  assert.equal(draws.at(-1).pipeline.primitive.stripIndexFormat,undefined);

  const before=links;
  packet.strip=true;
  await submit();
  packet.indexSize=2;
  await submit();
  assert.equal(links-before,2);
  assert.equal(draws.at(-1).pipeline.primitive.stripIndexFormat,'uint16');
  packet.strip=false;
  packet.stride=16;
  await submit();
  packet.elements=[[0,4,2,0,0,0]];
  await submit();
  assert.equal(draws.at(-1).pipeline.vertex.buffers[0].attributes[0].offset,4);
  packet.indexSize=3;
  const invalid=draw();
  await invalid.ready;
  assert.match(draw().pending,/unsupported strip state/);
  assert.equal(links-before,4);
  renderer.close();

  // A different thread can win while the original blocked call survives.
  for (const [thread,kind] of [[1,'vertex'],[2,'fixed']]) {
    const ready=Promise.resolve();
    prep.tag(ready,kind);
    prep.blocked({symbol,thread,site,ready});
  }
  prep.wake(1,8,{thread:2,site,symbol});
  prep.wake(2,9,{thread:1,site,symbol});
  assert.deepEqual(prep.take().wakes.slice(-2).map(row=>row[3]),['fixed','vertex']);
  return {draws,uploads};
}

const a=await trial('baseline'),b=await trial('candidate');
assert.equal(a.draws.length,262);
assert.deepEqual(a,b);
