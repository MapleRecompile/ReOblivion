// Synthetic programmable packets and a counting device for CPU-only measurements.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';

globalThis.GPUBufferUsage={UNIFORM:1,COPY_DST:2};
globalThis.GPUShaderStage={VERTEX:1,FRAGMENT:2};
export async function prepareProgram(dir,slotCounts,sequence,batch,{vary=false,cpu=false,inspect,defaults=[0,0],registers=false}={}) {
  const now=cpu?()=>{
    const {user,system}=process.threadCpuUsage();
    return (user+system)/1000;
  }:()=>performance.now();
  const stateCount=slotCounts.length,draws=sequence.length;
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
    createCommandEncoder:()=>({beginRenderPass(){
      // Match setViewport's checksum for the implicit full-target range.
      state={viewport:target.width+target.height+1};
      return pass;
    },finish:()=>({})}),
    queue:{
      writeBuffer(b,offset,src,start,n) {
        calls.upload++;
        sum=(sum+offset+n+src[start]+src[start+n-1])>>>0;
      },
      submit(){calls.submit++;}
    }
  };
  // Match the translator's four-element Array.from(Float32Array) shape.
  // Reserve VS c0 and PS c1 for the per-draw mutations in run().
  const literals=(n,limit)=>{
    assert.ok(Number.isInteger(n) && n>=0 && n<=limit-2);
    return Array.from({length:n},(_,i)=>({register:limit-i-1,
      values:Array.from(new Float32Array([i+0.125,-0,1/(i+1),-i/7]))}));
  };
  // Keep total upload sizes fixed when replaying one int and one bool region.
  const bytes=registers?16:0,vsF=768-2*bytes,psF=192-2*bytes;
  const common={version:{major:2},intDefaults:[],boolDefaults:[],
    intRegionBytes:bytes,boolRegionBytes:bytes,samplers:[]};
  const vs={result:{reflection:{...common,kind:'vertex',floatDefaults:literals(defaults[0],vsF/16),inputs:[{usage:0,usageIndex:0,location:0}],
    floatRegionBytes:vsF,viewportOffset:768,uniformBytes:784}}};
  const profiles=[];
  for (const n of new Set(slotCounts)) {
    const samplers=Array.from({length:n},(_,index)=>({index,type:'2d',
      textureBinding:2+index*2,samplerBinding:3+index*2}));
    const ps={result:{reflection:{...common,kind:'pixel',floatDefaults:literals(defaults[1],psF/16),floatRegionBytes:psF,uniformBytes:192,
      samplers,colorOutputs:[0]}}};
    const modes=['repeat','mirror-repeat','clamp-to-edge'];
    const materials=Array.from({length:32},(_,i)=>samplers.map(s=>({
      s,image:{texture:{createView:()=>({})},lod:i&1},
      u:vary?modes[(i+s.index)%3]:'repeat',v:vary?modes[(Math.floor(i/3)+s.index)%3]:'repeat',
      mip:vary?i%3:2,min:vary?1+(i&1):2,mag:vary?1+((i>>>1)&1):2
    })));
    profiles[n]={ps,materials};
  }
  const bank=n=>({F:new Uint8Array(n),I:new Uint8Array(256),B:new Uint8Array(64)});
  const packet={vs,ps:null,stride:12,elements:[[0,0,2,0,0,0]],images:null,
    constants:{vs:bank(4096),ps:bank(3584)},indexSize:2,strip:true,write:true,
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{buffer:{id:1}},indices:{buffer:{id:2}},
    offset:0,start:0,base:0,primitives:3};
  // Tests can wrap the mock queue before compilation. Timed runs keep
  // the unwrapped methods and never copy the uniform snapshots.
  inspect?.({device,pass,packet});
  const renderer=programRenderer(device,{batch:true});
  const target={rtv:{},dsv:{},width:640,height:480},translator={linkShaderSemantics:()=>({ok:true})};
  function select(i,material=0) {
    const profile=profiles[slotCounts[i]];
    packet.ps=profile.ps;
    packet.images=profile.materials[material];
    packet.cull=2+(i&1);
    packet.mask=7-((i>>>1)&7);
    packet.stride=12+4*(i>>>4);
  }
  for (let i=0;i<stateCount;i++) {
    select(i);
    const pending=renderer.draw(target,translator,packet);
    assert.equal(pending.pending,'io');
    await pending.ready;
  }
  function begin() {
    calls={pipeline:0,bind:0,vertex:0,index:0,viewport:0,draw:0,upload:0,submit:0};
    sum=0;
  }
  return {
    begin,select,packet,flush:renderer.flush,
    draw(){
      if (renderer.draw(target,translator,packet)!==0) throw Error('draw failed');
    },
    result:()=>({sum,calls,stats:renderer.stats()}),
    run(){
      begin();
      const start=now();
      for (let j=0;j<draws;j++) {
        select(sequence[j],(j>>>1)%32);
        packet.offset=(j>>>1)*12;
        packet.start=j*3;
        packet.constants.vs.F[0]=j;
        packet.constants.ps.F[16]=j>>>2;
        if (renderer.draw(target,translator,packet)!==0) throw Error('draw failed');
        if ((j+1)%batch===0) renderer.flush();
      }
      renderer.flush();
      return {ms:now()-start,sum,calls,stats:renderer.stats()};
    },
    close:renderer.close
  };
}
