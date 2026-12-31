import {test} from 'node:test';
import assert from 'node:assert/strict';
import {display} from '../../web/gpu/display.mjs';
import {region,textureLayout} from '../../web/gpu/texture.mjs';

async function ready(call) {
  const first=call();
  if (first?.pending!=='io') return first;
  await first.ready;
  return call();
}

export async function fixture(t,options={batch:true,mergePasses:true}) {
  for (const [name,value] of Object.entries({GPUShaderStage:{VERTEX:1,FRAGMENT:2},
    GPUBufferUsage:{UNIFORM:1,COPY_DST:2},GPUTextureUsage:{RENDER_ATTACHMENT:1,COPY_DST:2,COPY_SRC:4,TEXTURE_BINDING:8}})) {
    if (globalThis[name]) continue;
    globalThis[name]=value;
    t.after(()=>{delete globalThis[name];});
  }
  const passes=[],events=[],screen={createView(){return {texture:this};}};
  // Each submitted array represents one finished command encoder. Reject
  // overlapping passes or an attachment destroyed before its submission.
  function createCommandEncoder() {
    const commands=[],textures=[];
    let active=false,finished=false;
    function idle() {assert.ok(!active && !finished);}
    return {
      beginRenderPass(desc) {
        idle();
        active=true;
        passes.push(desc);
        for (const attachment of [...desc.colorAttachments,desc.depthStencilAttachment])
          if (attachment) textures.push(attachment.view.texture);
        let pipeline,count=0;
        return {setPipeline(p){
          if (p.kind!=='gamma') {
            assert.equal(desc.colorAttachments[0].view.texture.sampleCount,p.samples);
            if (desc.depthStencilAttachment)
              assert.equal(desc.depthStencilAttachment.view.texture.sampleCount,p.samples);
          }
          pipeline=p;
        },setBindGroup(){},setVertexBuffer(){},setIndexBuffer(){},
          setViewport(){},draw(n){assert.equal(n,3);assert.equal(pipeline.kind,'gamma');count++;},drawIndexed(){assert.ok(active && pipeline);count++;},
          end(){
            assert.ok(active);
            active=false;
            commands.push(count?pipeline.kind:'clear');
          }};
      },
      copyTextureToTexture(src,dst,size) {
        idle();
        assert.equal(src.texture,target.colorTexture());
        assert.equal(dst.texture,screen);
        assert.deepEqual(size,[64,48]);
        commands.push('present');
      },
      finish() {
        idle();
        finished=true;
        return {commands,textures};
      }
    };
  }
  const context={configure(){},unconfigure(){},getCurrentTexture:()=>screen};
  const device={limits:{maxBufferSize:65536},lost:new Promise(()=>{}),pushErrorScope(){},popErrorScope:async()=>null,
    createTexture:({format,sampleCount=1})=>({format,sampleCount,createView(){return {texture:this};},destroy(){this.destroyed=true;}}),
    createBuffer:()=>({destroy(){}}),createShaderModule:()=>({}),createBindGroup:()=>({}),
    createPipelineLayout:()=>({}),createBindGroupLayout:()=>({}),
    createRenderPipeline:()=>({kind:'gamma',getBindGroupLayout:()=>({})}),
    createRenderPipelineAsync:async({layout,multisample})=>({samples:multisample.count,kind:layout==='auto'?'fixed':'program',getBindGroupLayout:()=>({})}),
    createCommandEncoder,queue:{writeBuffer(){},writeTexture(){events.push('upload');},
      submit(buffers) {
        for (const {commands,textures} of buffers) {
          assert.ok(textures.every(texture=>!texture.destroyed));
          events.push(commands);
        }
      }}};
  const target=display(device,{getContext:()=>context},options);
  target.shaders={translator:{linkShaderSemantics:()=>({ok:true})}};
  assert.equal(await ready(()=>target.resize(64,48)),0);
  const ref={version:{major:2},floatDefaults:[],intDefaults:[],boolDefaults:[],samplers:[],
    floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:16};
  const bank=()=>({F:new Uint8Array(16),I:new Uint8Array(),B:new Uint8Array()});
  const packet={vertices:{buffer:{}},indices:{buffer:{}},indexSize:2,strip:true,
    offset:0,start:0,base:0,primitives:2,viewport:[0,0,64,48,0,1],mask:15,cull:1,compare:8,write:true};
  const program={...packet,elements:[[0,0,2,0,0,0]],stride:12,images:[],constants:{vs:bank(),ps:bank()},
    vs:{result:{reflection:{...ref,kind:'vertex',inputs:[{usage:0,usageIndex:0,location:0}],
      viewportOffset:16,uniformBytes:32}}},ps:{result:{reflection:{...ref,kind:'pixel',colorOutputs:[0]}}}};
  const matrix=new Float32Array(16);
  const fixed={...packet,world:matrix,view:matrix,projection:matrix,diffuse:[1,1,1,1]};
  const draw=async()=>assert.equal(await ready(()=>target.drawProgrammable(program)),0);
  const drawFixed=async()=>assert.equal(await ready(()=>target.drawIndexed(fixed)),0);
  return {events,passes,target,draw,drawFixed,program,fixed,device};
}

test('depth rebinding and clears share the programmable encoder until Present',async t=>{
  const {events,passes,target,draw}=await fixture(t);
  const first=target.depthView(),other=await ready(()=>target.createDepthSurface(64,48));
  await draw();
  target.bindDepthSurface(other);
  assert.equal(target.clear(7,0x12345678,0.25,0x12a),0);
  await draw();
  target.bindDepthSurface();
  assert.equal(target.clear(4,0,0,5),0);
  await draw();
  assert.deepEqual(events,[]);
  assert.equal(target.programStats().submissions,0);
  assert.equal(target.present(),0);
  assert.deepEqual(events,[['program','clear','program','clear','program'],['present']]);
  assert.equal(target.programStats().submissions,1);
  assert.equal(target.programStats().draws,3);
  assert.equal(target.programStats().uploads,1);
  const views=[first,other.dsv,other.dsv,first,first];
  passes.forEach((p,i)=>assert.equal(p.depthStencilAttachment.view,views[i]));
  assert.deepEqual(passes[1].colorAttachments[0].clearValue,[0x34/255,0x56/255,0x78/255,1]);
  assert.equal(passes[1].depthStencilAttachment.depthClearValue,0.25);
  assert.equal(passes[1].depthStencilAttachment.stencilClearValue,42);
  assert.deepEqual(passes[3].colorAttachments,[]);
  assert.equal(passes[3].depthStencilAttachment.depthLoadOp,'load');
  other.destroy();
  target.close();
});

test('a clear alone retains its render texture until upload or destruction',async t=>{
  const {events,target,draw}=await fixture(t);
  await draw();
  target.flush();
  const layout=textureLayout(64,48,1,21);
  const gpu=await ready(()=>target.createRenderTexture(layout));
  const color={texture:gpu.texture,mip:0,width:64,height:48};
  target.clear(1,0,1,0,color);
  target.clear(2,0,1,0);
  target.flush({});
  assert.deepEqual(events,[['program']]);
  gpu.upload(0,region(layout,layout.levels[0]),new Uint8Array(layout.bytes));
  assert.deepEqual(events,[['program'],['clear','clear'],'upload']);
  target.clear(1,0,1,0,color);
  gpu.destroy();
  assert.equal(gpu.texture.destroyed,true);
  assert.deepEqual(events.at(-1),['clear']);
  assert.equal(target.programStats().submissions,3);
  assert.equal(target.programStats().uploads,1);
  target.close();
});

test('replacing a scratch depth attachment drains its clears before destruction',async t=>{
  const {events,passes,target,draw}=await fixture(t);
  await draw();
  target.flush();
  const small={width:32,height:24};
  target.clear(2,0,1,0,small);
  target.clear(4,0,1,0,small);
  const first=passes[1].depthStencilAttachment.view;
  assert.equal(passes[2].depthStencilAttachment.view,first);
  assert.deepEqual(events,[['program']]);
  target.clear(6,0,1,0,{width:16,height:12});
  assert.deepEqual(events,[['program'],['clear','clear']]);
  assert.equal(first.texture.destroyed,true);
  assert.notEqual(passes[3].depthStencilAttachment.view,first);
  target.flush();
  target.flush();
  target.close();
  assert.deepEqual(events.slice(2),[['clear']]);
});

test('the display remembers opt-in before its first program and drains ended passes on toggle or close',async t=>{
  const {events,target,draw}=await fixture(t,{batch:true});
  target.setMergePasses(true);
  target.clear(7,0,1,0);
  assert.equal(target.programStats(),undefined);
  assert.deepEqual(events,[['clear']]);
  await draw();
  target.clear(2,0,1,0);
  assert.equal(events.length,1);
  target.setMergePasses(false);
  assert.deepEqual(events.at(-1),['program','clear']);
  await draw();
  target.clear(1,0,1,0);
  assert.deepEqual(events.slice(2),[['program'],['clear']]);
  target.setMergePasses(true);
  target.clear(2,0,1,0);
  assert.equal(events.length,4);
  target.close();
  assert.deepEqual(events.slice(4),[['clear']]);
});

test('fixed draws submit on both sides of programmable batches and before clears',async t=>{
  const {events,target,draw,drawFixed}=await fixture(t,{batch:true,fixedBatch:true,mergePasses:true});
  await draw();
  target.clear(1,0,1,0);
  await drawFixed();
  assert.deepEqual(events,[['program','clear']]);
  await draw();
  assert.deepEqual(events.at(-1),['fixed']);
  await drawFixed();
  target.clear(1,0,1,0);
  assert.deepEqual(events.slice(2),[['program'],['fixed']]);
  target.flush();
  target.close();
  assert.deepEqual(events.slice(4),[['clear']]);
});

test('nonlinear gamma affects only Present and identity restores direct copies',async t=>{
  const {target,events,passes}=await fixture(t);
  const original=target.colorTexture();
  const ramp=Uint16Array.from({length:768},(_,i)=>(i&255)*257);
  target.setGammaRamp(ramp);
  target.present();
  ramp[512+64]=100;
  target.setGammaRamp(ramp);
  target.present();
  assert.notEqual(passes.at(-1).colorAttachments[0].view.texture,original);
  assert.equal(original,target.colorTexture());
  ramp[512+64]=64*257;
  target.setGammaRamp(ramp);
  target.present();
  assert.deepEqual(events,[['present'],['gamma'],['present']]);
  target.close();
});

test('4x pipelines survive single-sample texture passes, gamma and same-size reset',async t=>{
  const {target,draw,drawFixed,program,fixed,passes}=await fixture(t);
  await draw();
  await drawFixed();
  assert.equal(await ready(()=>target.resize(64,48,4)),0);
  const resolved=target.colorTexture(),main=target.depthView();
  target.clear(7,0,1,0);
  const msaa=passes.at(-1).colorAttachments[0].view.texture;
  assert.equal(main.texture.sampleCount,4);
  assert.equal(msaa.sampleCount,4);
  assert.equal(resolved.sampleCount,1);
  await draw();
  await drawFixed();
  const gpu=await ready(()=>target.createRenderTexture(textureLayout(64,48,1,21)));
  const color={texture:gpu.texture,mip:0,width:64,height:48};
  program.color=fixed.color=color;
  target.clear(7,0,1,0,color);
  await draw();
  await drawFixed();
  delete program.color;
  delete fixed.color;
  await draw();
  await drawFixed();
  target.setGammaRamp(new Uint16Array(768));
  target.present();
  const attachment=passes.at(-2).colorAttachments[0];
  assert.equal(attachment.view.texture,msaa);
  assert.equal(attachment.resolveTarget.texture,resolved);
  assert.equal(await ready(()=>target.resize(64,48)),0);
  assert.ok(msaa.destroyed && main.texture.destroyed && resolved.destroyed);
  await draw();
  await drawFixed();
  gpu.destroy();
  target.close();
});

test('NOOVERWRITE appends preserve a batch, but ordinary writes still submit it',async t=>{
  const {target,events,program,draw}=await fixture(t);
  const vb=program.vertices=await ready(()=>target.createBuffer(false,128));
  const changes=[];
  target.beforeMutation=(resource,upload)=>changes.push([resource,upload]);
  await draw();
  vb.upload(64,new Uint8Array(16),true);
  assert.deepEqual(events,[]);
  vb.upload(0,new Uint8Array(16));
  assert.deepEqual(events,[['program']]);
  assert.deepEqual(changes,[[vb.buffer,true],[vb.buffer,true]]);
  vb.destroy();
  target.close();
});

test('identical full index writes keep pending draws and still notify the tracker',async t=>{
  const {device,target,draw,program,events}=await fixture(t);
  const ib=program.indices=await ready(()=>target.createBuffer(true,16));
  const data=new Uint8Array(16);
  let writes=0,notifications=0;
  device.queue.writeBuffer=buffer=>{if (buffer===ib.buffer) writes++;};
  target.beforeMutation=(buffer,upload,offset,bytes)=>{
    if (buffer===ib.buffer && upload) {
      assert.equal(bytes.buffer,data.buffer);
      notifications++;
    }
  };
  ib.upload(0,data);
  await draw();
  ib.upload(0,data);
  assert.deepEqual(events,[]);
  assert.deepEqual([writes,notifications],[1,2]);
  data[15]=1;
  ib.upload(0,data);
  assert.deepEqual(events,[['program']]);
  ib.upload(12,data.subarray(0,4));
  ib.upload(0,data,true);
  ib.upload(0,data,true);
  assert.deepEqual([writes,notifications],[4,6]);
  target.beforeMutation=undefined;
  ib.upload(0,data);
  target.beforeMutation=()=>{};
  ib.upload(0,data);
  assert.equal(writes,6);
  target.close();
});

test('retained vertex ranges never wrap until Present submits their readers',async t=>{
  const {target,device}=await fixture(t);
  const writes=[];
  device.queue.writeBuffer=(buffer,offset,data)=>writes.push([buffer,offset,data]);
  const bytes=new Uint8Array(72);
  assert.equal(target.retainVertices(bytes),undefined);
  await new Promise(resolve=>setImmediate(resolve));
  const a=target.retainVertices(bytes),b=target.retainVertices(bytes);
  assert.equal(a.buffer,b.buffer);
  assert.deepEqual(writes,[[a.buffer,0,bytes],[a.buffer,72,bytes]]);
  assert.equal(target.retainVertices(new Uint8Array(65536)),undefined);
  assert.equal(target.retainVertices(new Uint8Array(3)),undefined);
  assert.equal(writes.length,2);
  target.present();
  assert.deepEqual(target.retainVertices(bytes),a);
  target.close();
});

test('retained geometry falls back after an allocation failure',async t=>{
  const {target,device}=await fixture(t);
  let scopes=0,attempts=0;
  device.popErrorScope=async()=>++scopes===2?{message:'out of memory'}:null;
  const allocate=device.createBuffer;
  device.createBuffer=desc=>{attempts++;return allocate(desc);};
  device.queue.writeBuffer=()=>assert.fail('unexpected upload');
  const data=new Uint8Array(72);
  assert.equal(target.retainVertices(data),undefined);
  await new Promise(resolve=>setImmediate(resolve));
  assert.equal(target.retainVertices(data),undefined);
  target.present();
  assert.equal(target.retainVertices(data),undefined);
  assert.equal(attempts,1);
  target.close();
});

test('retained face uploads are snapshotted and merged before each programmable submission',async t=>{
  const {target,device,events,program,draw}=await fixture(t);
  await draw();
  const bytes=new Uint8Array(48).fill(1);
  assert.equal(target.retainVertices(bytes),undefined);
  await new Promise(resolve=>setImmediate(resolve));
  const first=target.retainVertices(bytes);
  const writes=[];
  device.queue.writeBuffer=(buffer,offset,data,start,length)=>{
    if (buffer===first.buffer) writes.push([events.length,offset,data.slice(start,start+length)]);
  };
  program.vertices=first;
  await draw();
  bytes.fill(2);
  program.vertices=target.retainVertices(bytes);
  program.offset=program.vertices.offset;
  await draw();
  assert.deepEqual(writes,[]);
  target.flush(first.buffer);
  assert.deepEqual(writes,[[0,0,new Uint8Array(96).fill(1).fill(2,48)]]);
  bytes.fill(3);
  program.vertices=target.retainVertices(bytes);
  program.offset=program.vertices.offset;
  await draw();
  target.present();
  assert.deepEqual(writes[1],[1,96,bytes]);
  assert.equal(target.retainVertices(bytes).offset,0);
  target.close();
});

test('stream appends coalesce only adjacent snapshots and publish before reuse or submission',async t=>{
  const {target,device,events,program,draw}=await fixture(t);
  const vb=program.vertices=await ready(()=>target.createBuffer(false,128));
  const other=await ready(()=>target.createBuffer(false,128));
  const writes=[],notices=[];
  target.beforeMutation=(buffer,upload,at,bytes)=>{if (upload) notices.push([buffer,at,bytes[0]]);};
  device.queue.writeBuffer=(buffer,at,data,start=0,length=data.length)=>{
    if (buffer===vb.buffer || buffer===other.buffer)
      writes.push([buffer,at,events.length,data.slice(start,start+length)]);
  };
  await draw();
  const data=new Uint8Array(16).fill(1);
  vb.upload(32,data,true);
  vb.upload(48,data.fill(2),true);
  assert.deepEqual(writes,[]);
  vb.upload(80,data.fill(3),true);
  assert.deepEqual(writes,[[vb.buffer,32,0,new Uint8Array(32).fill(1).fill(2,16)]]);
  other.upload(0,data.fill(4),true);
  assert.deepEqual(writes[1],[vb.buffer,80,0,new Uint8Array(16).fill(3)]);
  other.upload(0,data.fill(5));
  assert.deepEqual(writes.slice(2),[4,5].map(n=>[other.buffer,0,0,new Uint8Array(16).fill(n)]));
  vb.upload(96,data.fill(6),true);
  target.present();
  assert.deepEqual(writes[4],[vb.buffer,96,0,data]);
  assert.deepEqual(notices.map(([,at,n])=>[at,n]),[[32,1],[48,2],[80,3],[0,4],[0,5],[96,6]]);
  vb.destroy();other.destroy();target.close();
});

test('retained uploads compare every word and invalidate abandoned snapshots',async t=>{
  const {target,device,program,draw}=await fixture(t);
  await draw();
  const a=new Uint8Array(48),b=new Uint8Array(12288),c=new Uint8Array(48);
  assert.equal(target.retainVertices(a),undefined);
  await new Promise(resolve=>setImmediate(resolve));
  const writes=[];
  device.queue.writeBuffer=(buffer,offset,data,start,length)=>{
    if (buffer===program.vertices.buffer) writes.push([offset,length??data.length]);
  };
  async function frame() {
    for (const bytes of [a,b,c]) {
      program.vertices=target.retainVertices(bytes);
      program.offset=program.vertices.offset;
      await draw();
    }
    target.present();
    return writes.splice(0);
  }
  assert.deepEqual(await frame(),[[0,12384]]);
  assert.deepEqual(await frame(),[]);
  a[47]=c[47]=1;
  assert.deepEqual(await frame(),[[0,48],[12336,48]]);
  b[1]=1;
  target.retainVertices(a);
  target.retainVertices(b);
  target.present();
  assert.deepEqual(await frame(),[[0,12384]]);
  target.setMergePasses(false);
  a[47]=2;
  await frame();
  target.setMergePasses(true);
  a[47]=1;
  assert.deepEqual(await frame(),[[0,48]]);
  target.close();
});
