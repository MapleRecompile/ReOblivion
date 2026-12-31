import {test} from 'node:test';
import assert from 'node:assert/strict';
import {fixedRenderer} from '../../web/gpu/fixed.mjs';

function texture() {
  return {format:'bgra8unorm',createView(options){return {texture:this,options};}};
}

function setup(t,options) {
  if (!globalThis.GPUBufferUsage) {
    globalThis.GPUBufferUsage={UNIFORM:1,COPY_DST:2};
    t.after(()=>{delete globalThis.GPUBufferUsage;});
  }
  const alignment=1024,submits=[],buffers=[],pipelines=[];
  const device={
    limits:{minUniformBufferOffsetAlignment:alignment},
    createBuffer({size}) {
      const buffer={bytes:new Uint8Array(size),destroy(){this.destroyed=true;}};
      buffers.push(buffer);
      return buffer;
    },
    createShaderModule:()=>({}),createSampler:()=>({}),
    createRenderPipelineAsync:async desc=>{
      pipelines.push(desc);
      return {getBindGroupLayout:i=>i};
    },
    createBindGroup({entries}) {
      const binding=entries.find(e=>e.binding===0).resource;
      return binding.buffer?{...binding}:binding;
    },
    createCommandEncoder() {
      const passes=[];
      return {finish:()=>passes,beginRenderPass(desc) {
        const row={rtv:desc.colorAttachments[0].view,dsv:desc.depthStencilAttachment?.view,
          set:desc.occlusionQuerySet,draws:[]};
        passes.push(row);
        let uniform,image,vertex,index,scissor,query;
        return {
          setPipeline(){},setViewport(){},
          setBindGroup(i,resource,offsets) {
            if (i===0) {
              assert.ok(!offsets?.length);
              uniform=resource;
            } else image=resource.texture;
          },
          setScissorRect(...rect){scissor=rect;},
          setVertexBuffer(i,buffer){vertex=buffer;},
          setIndexBuffer(buffer){index=buffer;},
          beginOcclusionQuery(i){assert.ok(row.set);assert.equal(query,undefined);query=i;},
          endOcclusionQuery(){assert.notEqual(query,undefined);query=undefined;},
          drawIndexed(count){row.draws.push({count,vertex,index,image,scissor,query,uniform});},
          end(){assert.equal(query,undefined);row.ended=true;}
        };
      }};
    },
    queue:{
      writeBuffer(buffer,offset,data,start=0,size) {
        assert.ok(!buffer.destroyed);
        const unit=data.BYTES_PER_ELEMENT??1;
        const bytes=new Uint8Array(data.buffer??data,(data.byteOffset??0)+start*unit,
          size===undefined?data.byteLength-start*unit:size*unit);
        buffer.bytes.set(bytes,offset);
      },
      submit(commands) {
        // Bindings are recorded at draw time, but bytes become visible in
        // queue order. Reading them at draw time would hide an early rewrite.
        const passes=commands.flat();
        for (const pass of passes) {
          assert.ok(pass.ended);
          for (const draw of pass.draws) {
            const {buffer,offset=0,size=buffer.bytes.length-offset}=draw.uniform;
            assert.ok(!buffer.destroyed);
            assert.equal(offset%alignment,0);
            assert.equal(size,400);
            const copy=buffer.bytes.slice(offset,offset+size);
            const floats=new Float32Array(copy.buffer),words=new Uint32Array(copy.buffer);
            draw.constants=[floats[0],floats[48],floats[54],floats[97],words[98],words[99]];
          }
        }
        submits.push(passes);
      }
    }
  };
  const renderer=fixedRenderer(device,options);
  const target={width:640,height:480,rtv:{},dsv:{}};
  const packet={vertices:{buffer:{}},indices:{buffer:{}},indexSize:2,offset:0,start:0,base:0,primitives:3,
    world:new Float32Array(16),view:new Float32Array(16),projection:new Float32Array(16),
    textureTransform:new Float32Array(16),diffuse:[1,1,1,1],viewport:[1,2,64,48,0,1],
    cull:2,compare:4,mask:7,write:true,alphaTest:{reference:0,func:5}};
  async function draw(query) {
    const result=renderer.draw(target,packet,query);
    if (result?.pending==='io') {
      await result.ready;
      assert.equal(renderer.draw(target,packet,query),0);
    } else assert.equal(result,0);
  }
  return {renderer,packet,target,draw,submits,buffers,pipelines};
}

test('fixed pipeline keys distinguish render state, vertex formats and strip widths',async t=>{
  const {renderer,packet,draw,pipelines}=setup(t);
  const base={...packet};
  const lighting={material:true,ambient:[0,0,0],direct:[1,1,1],emissive:[0,0,0],
    toward:[0,0,1],normal:new Float32Array(12)};
  const variants=[{}, {depth:false}, {write:false}, {mask:15}, {compare:8}, {cull:3},
    {alphaTest:null}, {image:{texture:texture(),lod:0}},
    {blend:{src:10,dst:10}}, {blend:{src:10,dst:1}}, {blend:{src:1,dst:10}},
    {strip:true}, {strip:true,indexSize:4}, {normalOnly:true}, {colored:true}, {colored:true,lighting},
    {colored:true,colorOnly:true}, {color:{texture:{...texture(),format:'rgba8unorm'},mip:0}},
    // Non-host inputs must not wrap into the same key as mask 7.
    {mask:0x100000007}];
  for (let round=0;round<2;round++) {
    for (const state of variants) {
      Object.assign(packet,state);
      await draw();
      for (const key of Object.keys(state)) delete packet[key];
      Object.assign(packet,base);
    }
    assert.equal(pipelines.length,variants.length);
  }
  packet.indexSize=4;
  packet.alphaTest.reference=125;
  await draw();
  assert.equal(pipelines.length,variants.length);
  renderer.close();
});

test('fixed draws submit individually unless batching is requested',async t=>{
  const {draw,renderer,submits}=setup(t);
  await draw();
  assert.equal(submits.length,1);
  await draw();
  renderer.close();
  assert.equal(submits.length,2);
});

test('64 draws share one pass with independent aligned constants before the next slot is reused',async t=>{
  const {draw,renderer,packet,submits,buffers}=setup(t,{batch:true});
  const expected=[];
  for (let i=1;i<=65;i++) {
    packet.world[0]=i;
    packet.diffuse[0]=i/128;
    packet.viewport[2]=64+i;
    packet.textureTransform[9]=-i;
    packet.alphaTest.reference=255-i;
    packet.strip=i%2===0;
    expected.push([i,i/128,64+i,-i,255-i,4]);
    await draw();
  }
  assert.equal(submits.length,1);
  renderer.close();
  assert.deepEqual(submits.map(passes=>passes.map(pass=>pass.draws.length)),[[64],[1]]);
  const draws=submits.flat().flatMap(pass=>pass.draws);
  assert.deepEqual(draws.map(d=>d.constants),expected);
  assert.deepEqual(draws.map(d=>d.count),expected.map(([i])=>i%2===0?5:9));
  assert.ok(buffers.every(b=>b.destroyed));
});

test('an occlusion query has an exclusive submission before the next draw',async t=>{
  const {draw,renderer,submits,packet}=setup(t,{batch:true});
  const set={};
  packet.world[0]=1;
  await draw();
  packet.world[0]=2;
  await draw({set,index:0});
  assert.equal(submits.length,2);
  assert.equal(submits[1][0].set,set);
  packet.world[0]=3;
  await draw();
  renderer.flush();
  renderer.flush();
  renderer.close();
  assert.deepEqual(submits.map(rows=>rows.map(row=>row.draws.map(d=>d.query))),
    [[[undefined]],[[0]],[[undefined]]]);
  assert.deepEqual(submits.flat().map(row=>row.draws[0].constants[0]),[1,2,3]);
});

test('attachment changes split passes and scissor reset covers the full attachment',async t=>{
  const {draw,renderer,packet,target,submits}=setup(t,{batch:true});
  const {rtv,dsv}=target;
  packet.scissor=[4,5,6,7];
  await draw();
  packet.scissor=null;
  await draw();
  target.dsv={};
  await draw();
  packet.depth=false;
  await draw();
  packet.color={texture:texture(),mip:1,width:128,height:96};
  packet.scissor=[1,2,3,4];
  await draw();
  packet.scissor=null;
  await draw();
  renderer.flush(packet.color.texture);
  assert.deepEqual(submits.map(rows=>rows.map(row=>row.draws.length)),[[2],[1],[1],[2]]);
  const [a,b,c,d]=submits.flat();
  assert.equal(a.rtv,rtv);
  assert.equal(a.dsv,dsv);
  assert.equal(b.dsv,target.dsv);
  assert.equal(c.dsv,undefined);
  assert.equal(d.rtv.texture,packet.color.texture);
  assert.deepEqual(a.draws.map(x=>x.scissor),[[4,5,6,7],[0,0,640,480]]);
  assert.deepEqual(d.draws.map(x=>x.scissor),[[1,2,3,4],[0,0,128,96]]);
  renderer.close();
});

test('flush retains all earlier buffers and sampled textures even when wrappers are reused',async t=>{
  const {draw,renderer,packet,submits}=setup(t,{batch:true});
  packet.image={texture:texture(),lod:0};
  for (const name of ['vertex','index','image']) {
    const n=submits.length;
    const old={vertex:packet.vertices.buffer,index:packet.indices.buffer,image:packet.image.texture};
    await draw();
    packet.vertices.buffer={};
    packet.indices.buffer={};
    packet.image.texture=texture();
    await draw();
    renderer.flush({});
    assert.equal(submits.length,n);
    renderer.flush(old[name]);
    assert.equal(submits.length,n+1);
    const [first,last]=submits[n][0].draws;
    assert.equal(first[name],old[name]);
    assert.notEqual(last[name],old[name]);
    await draw();
    renderer.flush(old[name]);
    assert.equal(submits.length,n+1);
    renderer.flush();
    assert.equal(submits.length,n+2);
  }
  renderer.close();
});

test('fixed draws separate both depth bias components and reuse the unbiased pipeline',async t=>{
  const {packet,draw,pipelines}=setup(t);
  await draw();
  packet.rasterBias={depthBias:8389,depthBiasSlopeScale:1};
  await draw();
  packet.rasterBias={depthBias:8389,depthBiasSlopeScale:-1};
  await draw();
  packet.rasterBias={depthBias:0,depthBiasSlopeScale:-1};
  await draw();
  delete packet.rasterBias;
  await draw();
  assert.deepEqual(pipelines.map(({depthStencil:s})=>[s.depthBias,s.depthBiasSlopeScale]),
    [[undefined,undefined],[8389,1],[8389,-1],[0,-1]]);
});
