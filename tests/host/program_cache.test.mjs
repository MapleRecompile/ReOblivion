import {test} from 'node:test';
import assert from 'node:assert/strict';
import {programRenderer} from '../../web/gpu/programmable.mjs';

function setup(t,options) {
  for (const [name,flags] of Object.entries({GPUShaderStage:{VERTEX:1,FRAGMENT:2},GPUBufferUsage:{UNIFORM:1,COPY_DST:2},
      GPUTextureUsage:{TEXTURE_BINDING:4,COPY_DST:2}})) {
    if (globalThis[name]) continue;
    globalThis[name]=flags;
    t.after(()=>{delete globalThis[name];});
  }
  const layouts=[],writes=[],groups=[],textures=[],pipelines=[],passes=[];
  const commands=[],scissors=[],dynamic=[],bound=[];
  const references=[],samplerOptions=[];
  const bindings={pipelines:[],vertices:[],indices:[],viewports:[],draws:0};
  const pass={setStencilReference(value){references.push(value);},setPipeline(p){bindings.pipelines.push(p);},setBindGroup(i,g,offsets,start,count){
    bound.push(g.id);
    if (offsets) dynamic.push([...offsets.slice(start,start+count)]);
  },setViewport(...args){bindings.viewports.push(args);},setScissorRect(...region){scissors.push(region);},setVertexBuffer(...args){bindings.vertices.push(args);},
    setIndexBuffer(...args){bindings.indices.push(args);},drawIndexed(){bindings.draws++;},end(){}};
  const device={
    createBuffer:()=>({destroy(){}}),
    createTexture(desc) {
      const row={desc,destroy(){this.destroyed=true;},createView:options=>({options})};
      textures.push(row);
      return row;
    },
    createSampler(options){samplerOptions.push(options);return {options};},
    createBindGroup(desc){groups.push(structuredClone(desc.entries.slice(2)));return {id:groups.length};},
    createBindGroupLayout:({entries})=>entries,
    createPipelineLayout:({bindGroupLayouts})=>bindGroupLayouts,
    createRenderPipelineAsync:async({layout,depthStencil,vertex})=>{
      layouts.push(vertex.buffers);
      pipelines.push(depthStencil);
      assert.deepEqual(layout[0].map(e=>e.binding),[0,1,...ps.result.reflection.samplers.flatMap(s=>[s.textureBinding,s.samplerBinding])]);
      assert.equal(layout[0][1].buffer.type,'uniform');
      assert.equal(layout[0][0].buffer.hasDynamicOffset,!!options?.batch);
      assert.equal(layout[0][1].buffer.hasDynamicOffset,!!options?.batch);
      assert.equal(layout[0][2].texture.viewDimension,s.type);
      return {getBindGroupLayout:i=>layout[i]};
    },
    createCommandEncoder:()=>({beginRenderPass:desc=>{passes.push(desc);return pass;},finish:()=>({})}),
    queue:{writeBuffer(buffer,offset,bytes,start=0,count=bytes.length){
        writes.push({buffer,offset,bytes:bytes.slice(start,start+count)});
        commands.push('write');
      },
      writeTexture({texture},bytes,layout,size){Object.assign(texture,{bytes,layout,size});},
      submit(){commands.push('submit');}}
  };
  const reflection={version:{major:2},floatDefaults:[],intDefaults:[],boolDefaults:[],
    floatRegionBytes:16,intRegionBytes:0,boolRegionBytes:0,uniformBytes:16,samplers:[]};
  const vs={result:{reflection:{...reflection,kind:'vertex',inputs:[{usage:0,usageIndex:0,location:0}],
    viewportOffset:16,uniformBytes:32}}};
  const s={type:'cube',textureBinding:2,samplerBinding:3};
  const ps={result:{reflection:{...reflection,kind:'pixel',samplers:[s],colorOutputs:[0]}}};
  const bank=()=>({F:new Uint8Array(16),I:new Uint8Array(),B:new Uint8Array()});
  const packet={vs,ps,stride:12,elements:[[0,0,2,0,0,0]],images:[{image:null,s,u:'repeat',
    v:'repeat',mip:2,min:2,mag:2}],constants:{vs:bank(),ps:bank()},indexSize:2,strip:true,write:true,
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{},indices:{},offset:0,start:0,base:0,primitives:3};
  const renderer=programRenderer(device,options);
  const target={rtv:{},dsv:{},width:640,height:480};
  const translator={linkShaderSemantics:()=>({ok:true})};
  async function draw() {
    let status=renderer.draw(target,translator,packet);
    if (status.pending==='io') {
      await status.ready;
      status=renderer.draw(target,translator,packet);
    }
    assert.equal(status,0);
  }
  return {draw,renderer,packet,device,translator,layouts,bindings,references,samplerOptions,writes,groups,textures,pipelines,passes,commands,scissors,dynamic,bound};
}

test('clip planes specialize both stages and update vertex uniforms within a merged pass',async t=>{
  const {draw,renderer,device,translator,packet,writes,dynamic,pipelines}=setup(t,{batch:true,mergePasses:true});
  const modules=[];
  device.createShaderModule=({code})=>{modules.push(code);return {code};};
  translator.specializeShader=({reflection},options)=>{
    assert.deepEqual(options,{clipPlaneCount:6});
    const {kind,uniformBytes}=reflection;
    return {ok:true,wgsl:kind,reflection:kind==='vertex'?
      {...reflection,clipPlanesOffset:uniformBytes,uniformBytes:uniformBytes+96}:reflection};
  };
  await draw();
  packet.clipPlanes=new Float32Array(24);
  packet.clipPlanes[23]=-2;
  await draw();
  packet.clipPlanes[23]=3;
  await draw();
  packet.clipPlanes=undefined;
  await draw();
  renderer.flush();
  assert.equal(pipelines.length,2);
  assert.deepEqual(modules.sort(),['pixel','vertex']);
  const data=new Float32Array(writes[0].bytes.buffer);
  const constants=i=>data.slice(dynamic[i][0]/4+4,dynamic[i][0]/4+8);
  assert.deepEqual([...constants(1)],[640,480,0,0]);
  assert.equal(data[dynamic[1][0]/4+8+23],-2);
  assert.equal(data[dynamic[2][0]/4+8+23],3);
  assert.deepEqual([...constants(3)],[640,480,0,0]);
  renderer.close();
});

test('an unbound programmable cube provides six opaque black faces and is released',async t=>{
  const {draw,renderer,packet,textures,groups}=setup(t);
  await draw();
  await draw();
  assert.equal(textures.length,1);
  const [cube]=textures;
  assert.deepEqual(cube.desc.size,[1,1,6]);
  assert.deepEqual(cube.size,[1,1,6]);
  assert.equal(cube.layout.rowsPerImage,1);
  assert.deepEqual([...cube.bytes],Array(6).fill([0,0,0,255]).flat());
  assert.equal(groups[0][0].resource.options.dimension,'cube');
  packet.images[0].image={};
  await assert.rejects(draw(),/bound cube/);
  renderer.close();
  assert.equal(cube.destroyed,true);
});

test('uniform reuse follows the actual shared buffer across pipeline and value changes',async t=>{
  const {draw,renderer,packet,writes,groups}=setup(t);
  await draw();
  await draw();
  assert.deepEqual(renderer.stats(),{draws:2,writes:2,bytes:48,avoidedBytes:48,groups:1});
  packet.constants.ps.F[0]=3;
  await draw();
  assert.equal(groups.length,1);
  assert.equal(writes[2].bytes[0],3);
  packet.compare=3;
  packet.constants.ps.F[0]=4;
  await draw();
  packet.compare=4;
  packet.constants.ps.F[0]=3;
  await draw();
  assert.deepEqual(writes.map(row=>row.bytes[0]),[0,0,3,4,3]);
  assert.equal(groups.length,2);
  assert.equal(writes[2].buffer,writes[4].buffer);
  packet.viewport[2]=320;
  await draw();
  assert.equal(writes.length,6);
  assert.equal(new Float32Array(writes[5].bytes.buffer)[4],320);
  assert.equal(renderer.stats().avoidedBytes+renderer.stats().bytes,6*48);
  renderer.close();
});

test('float prefixes track the guest view, in-place mutations and the active region',async t=>{
  const {draw,renderer,packet,writes}=setup(t);
  const {ps}=packet.constants,reflection=packet.ps.result.reflection;
  reflection.floatRegionBytes=reflection.uniformBytes=32;
  const backing=Uint8Array.from({length:97},(_,i)=>i);
  ps.F=backing.subarray(1,49);
  await draw();
  assert.deepEqual(writes.at(-1).bytes,backing.slice(1,33));
  ps.F[40]=255;
  await draw();
  assert.equal(writes.length,2); // The write is outside the active region.
  ps.F[31]=254;
  await draw();
  assert.equal(writes.length,3);
  assert.deepEqual(writes.at(-1).bytes,backing.slice(1,33));
  ps.F=backing.subarray(49);
  await draw();
  assert.deepEqual(writes.at(-1).bytes,backing.slice(49,81));
  ps.I=new Uint8Array(32).fill(7);
  reflection.floatRegionBytes=0;
  reflection.intRegionBytes=32;
  await draw();
  assert.deepEqual(writes.at(-1).bytes,ps.I);
  reflection.floatRegionBytes=16;
  reflection.intRegionBytes=16;
  await draw();
  assert.deepEqual(writes.at(-1).bytes,Uint8Array.of(...backing.slice(49,65),...ps.I.slice(0,16)));
  ps.F=new Uint8Array(15);
  await assert.rejects(draw(),/unsupported shader constant layout/);
  renderer.close();
});

test('bind group reuse is invalidated by image, mip and sampler changes',async t=>{
  const {draw,renderer,packet,groups}=setup(t);
  const item=packet.images[0];
  item.s.type='2d';
  const texture=()=>({createView:options=>({options})});
  item.image={texture:texture(),lod:0};
  await draw();
  await draw();
  assert.equal(groups.length,1);
  item.image.lod=1;
  await draw();
  assert.equal(groups[1][0].resource.options.baseMipLevel,1);
  item.mag=1;
  await draw();
  assert.equal(groups[2][1].resource.options.magFilter,'nearest');
  item.image.texture=texture();
  await draw();
  assert.equal(groups.length,4);
  item.mip=0;
  await draw();
  assert.equal(groups[4][0].resource.options.mipLevelCount,1);
  assert.equal(renderer.stats().writes,2);
  renderer.close();
});

test('switching depth off separates pipelines and omits the depth attachment',async t=>{
  const {draw,renderer,packet,pipelines,passes}=setup(t);
  packet.write=false;
  for (const depth of [true,false,true]) {
    packet.depth=depth;
    await draw();
    assert.equal(!!passes.at(-1).depthStencilAttachment,depth);
  }
  assert.deepEqual(pipelines.map(Boolean),[true,false]);
  assert.equal(renderer.stats().groups,2);
  renderer.close();
});

test('dynamic uniforms snapshot live constants, reuse equal values and reset the scissor',async t=>{
  const {draw,renderer,packet,writes,commands,groups,dynamic,scissors}=setup(t,{batch:true});
  packet.scissor=[10,20,30,40];
  packet.constants.vs.F[0]=8;
  await draw();
  packet.scissor=null;
  packet.constants.ps.F[0]=42;
  await draw();
  packet.constants.ps.F[0]=73;
  packet.constants.vs.F[0]=9;
  await draw();
  await draw();
  assert.deepEqual(commands,[]);
  assert.deepEqual(scissors,[[10,20,30,40],[0,0,640,480]]);
  assert.deepEqual(dynamic,[[0,256],[0,512],[768,1024]]);
  renderer.flush();
  renderer.flush();
  assert.deepEqual(commands,['write','submit']);
  assert.equal(groups.length,1);
  assert.deepEqual(dynamic.map(pair=>pair.map(offset=>writes[0].bytes[offset])),[[8,0],[8,42],[9,73]]);
  assert.equal(renderer.stats().uploadBytes,1040);
  renderer.close();
});

test('pixel uniform comparisons catch every lane, matching bit flips and trailing words',async t=>{
  for (const batch of [false,true]) {
    const {draw,renderer,packet,writes}=setup(t,{batch});
    const bank=new Uint32Array(11);
    packet.constants.ps.F=new Uint8Array(bank.buffer);
    Object.assign(packet.ps.result.reflection,{floatRegionBytes:bank.byteLength,uniformBytes:bank.byteLength});
    await draw();
    renderer.flush();
    for (const indices of [[0],[1],[2],[3],[4,5],[4,5,6,7],[8],[9],[10]]) {
      const before=writes.length;
      for (const i of indices) bank[i]^=0x80000000;
      await draw();
      await draw();
      renderer.flush();
      assert.equal(writes.length,before+1);
      assert.deepEqual(writes.at(-1).bytes,packet.constants.ps.F);
    }
    renderer.close();
  }
});

test('previous uniforms survive flush, preserve NaN bits and reset both banks on wrap',async t=>{
  const {draw,renderer,packet,writes,dynamic}=setup(t,{batch:true,capacity:1553});
  const vs=new Uint32Array(packet.constants.vs.F.buffer);
  const ps=new Uint32Array(packet.constants.ps.F.buffer);
  vs[3]=0x7f800001;
  ps[3]=0x80000000;
  await draw();
  renderer.flush();
  vs[3]=0x7f800002;
  await draw();
  renderer.flush();
  ps[3]=0;
  await draw();
  renderer.flush();
  vs[3]=0x7f800001;
  ps[3]=0x80000000;
  await draw();
  await draw();
  renderer.close();
  assert.deepEqual(dynamic,[[0,256],[512,256],[512,768],[1024,1280],[0,256]]);
  assert.deepEqual(writes.map(w=>w.offset),[0,512,768,1024,0]);
  assert.deepEqual(writes.map(w=>w.bytes.length),[272,32,16,272,272]);
  assert.equal(renderer.stats().uploadBytes,864);
  const values=new Uint32Array(389);
  for (const {offset,bytes} of writes) new Uint8Array(values.buffer).set(bytes,offset);
  assert.deepEqual([0,256,512,768,1024,1280].map(i=>values[i/4+3]),
    [0x7f800001,0x80000000,0x7f800002,0,0x7f800001,0x80000000]);
  assert.equal(renderer.stats().writes,8);
});

test('arena wrap submits outstanding readers before overwriting both constant banks',async t=>{
  const {draw,renderer,packet,commands,writes,dynamic}=setup(t,{batch:true,capacity:784});
  await draw();
  packet.constants.ps.F[0]=5;
  await draw();
  assert.deepEqual(commands,[]);
  packet.constants.ps.F[0]=9;
  await draw();
  assert.deepEqual(commands,['write','submit']);
  renderer.close();
  assert.deepEqual(commands,['write','submit','write','submit']);
  assert.deepEqual(dynamic,[[0,256],[0,512],[0,256]]);
  assert.equal(writes[0].bytes[512],5);
  assert.equal(writes[1].bytes[256],9);
});

test('merged passes rebind unchanged state and flush resources from earlier attachments',async t=>{
  const {draw,renderer,packet,commands,bindings,passes,dynamic,references}=setup(t,{batch:true,mergePasses:true});
  const texture=()=>({format:'bgra8unorm',createView:()=>({})});
  const source=texture(),target=texture(),vb={},ib={};
  packet.images[0].s.type='2d';
  packet.stencil={compare:3,fail:1,pass:1,depthFail:1,readMask:255,writeMask:255,reference:7};
  for (const resource of [vb,ib,source,target]) {
    const before=renderer.stats().submissions;
    packet.vertices.buffer=vb;
    packet.indices.buffer=ib;
    packet.images[0].image={texture:source,lod:0};
    packet.color={texture:target,width:640,height:480,mip:0};
    await draw();
    packet.color=null;
    await draw();
    // Replace every binding before the third pass. None of the first
    // pass's resources can be released until the whole encoder is sent.
    packet.vertices.buffer={};
    packet.indices.buffer={};
    packet.images[0].image={texture:texture(),lod:0};
    packet.color={texture:texture(),width:640,height:480,mip:0};
    await draw();
    renderer.flush({});
    assert.equal(renderer.stats().submissions,before);
    renderer.flush(resource);
    assert.equal(renderer.stats().submissions,before+1);
  }
  renderer.close();
  assert.deepEqual(commands,['write','submit','submit','submit','submit']);
  assert.equal(passes.length,12);
  assert.deepEqual(bindings.viewports,[]);
  for (const list of [bindings.pipelines,bindings.vertices,bindings.indices,dynamic,references])
    assert.equal(list.length,passes.length);
});

test('uniform wrap submits all ended passes before reusing offsets and close drains the tail',async t=>{
  const {draw,renderer,packet,dynamic,writes,commands}=setup(t,{batch:true,mergePasses:true,capacity:784});
  await draw();
  packet.depth=false;
  packet.constants.ps.F[0]=5;
  await draw();
  assert.deepEqual(commands,[]);
  packet.depth=true;
  packet.constants.ps.F[0]=9;
  await draw();
  assert.deepEqual(commands,['write','submit']);
  assert.equal(writes[0].bytes[512],5);
  renderer.close();
  assert.deepEqual(commands,['write','submit','write','submit']);
  assert.equal(writes[1].bytes[256],9);
  assert.deepEqual(dynamic,[[0,256],[0,512],[0,256]]);
  assert.equal(renderer.stats().submissions,2);
});

test('changing pass merging drains queued work and never delays unbatched draws',async t=>{
  for (const batch of [true,false]) {
    const {renderer,draw,packet,commands}=setup(t,{batch,mergePasses:true});
    const count=()=>commands.filter(cmd=>cmd==='submit').length;
    await draw();
    packet.depth=false;
    await draw();
    assert.equal(count(),batch?0:2);
    renderer.setMergePasses(false);
    assert.equal(count(),batch?1:2);
    await draw();
    packet.depth=true;
    await draw();
    assert.equal(count(),batch?2:4);
    renderer.setMergePasses(true);
    assert.equal(count(),batch?3:4);
    await draw();
    packet.depth=false;
    await draw();
    renderer.flush();
    renderer.flush();
    renderer.close();
    assert.equal(count(),batch?4:6);
  }
});

test('flush on live resources, switching attachment and switching depth preserves pass order',async t=>{
  const {draw,renderer,packet,commands,passes,writes}=setup(t,{batch:true});
  const texture=()=>({createView:()=>({})});
  const source=texture();
  packet.images[0].image={texture:source,lod:0};
  packet.images[0].s.type='2d';
  packet.vertices.buffer={};
  packet.indices.buffer={};
  packet.color={texture:texture(),width:640,height:480,mip:0};
  for (const resource of [packet.vertices.buffer,packet.indices.buffer,source,packet.color.texture]) {
    await draw();
    const before=commands.length;
    renderer.flush({});
    assert.equal(commands.length,before);
    renderer.flush(resource);
    assert.equal(commands.at(-1),'submit');
  }
  assert.equal(writes.length,1);
  await draw();
  packet.color.texture=texture();
  await draw();
  packet.depth=false;
  await draw();
  assert.equal(passes.length,7);
  assert.ok(!passes.at(-1).depthStencilAttachment);
  renderer.close();
  assert.equal(renderer.stats().submissions,7);
  assert.deepEqual(commands,['write',...Array(7).fill('submit')]);
});

test('cube sampling and face rendering use separate views across a pass change',async t=>{
  const {draw,renderer,packet,passes,groups}=setup(t,{batch:true});
  const texture={createView:options=>({options})};
  packet.images[0].image={texture,layout:{cube:true},lod:0};
  await draw();
  assert.equal(groups[0][0].resource.options.dimension,'cube');
  packet.images[0].image=null;
  for (const face of [0,5]) {
    packet.color={texture,mip:1,face};
    await draw();
    await draw();
    assert.deepEqual(passes.at(-1).colorAttachments[0].view.options,{
      baseMipLevel:1,mipLevelCount:1,dimension:'2d',baseArrayLayer:face,arrayLayerCount:1});
  }
  assert.equal(passes.length,3);
  renderer.close();
});

test('null 2D samplers reuse a single opaque black pixel',async t=>{
  const {draw,renderer,packet,textures,groups}=setup(t);
  packet.images[0].s.type='2d';
  await draw();
  await draw();
  assert.equal(textures.length,1);
  assert.deepEqual(textures[0].size,[1,1,1]);
  assert.deepEqual([...textures[0].bytes],[0,0,0,255]);
  assert.equal(groups[0][0].resource.options.dimension,'2d');
  renderer.close();
  assert.ok(textures[0].destroyed);
});

test('revisiting a material binds the original ordered views with fresh dynamic offsets',async t=>{
  const {draw,renderer,packet,bound,dynamic,groups}=setup(t,{batch:true});
  const [first]=packet.images;
  first.s.type='2d';
  const second={...first,s:{type:'2d',textureBinding:4,samplerBinding:5}};
  packet.ps.result.reflection.samplers.push(second.s);
  packet.images.push(second);
  const texture=name=>({createView:({baseMipLevel})=>({name,baseMipLevel})});
  const a=texture('a'),b=texture('b');
  first.image={texture:a,lod:0};
  second.image={texture:b,lod:0};
  await draw();
  second.mag=1;
  await draw();
  second.mag=2;
  second.image.lod=1;
  await draw();
  second.image.lod=0;
  [first.image,second.image]=[second.image,first.image];
  await draw();
  [first.image,second.image]=[second.image,first.image];
  packet.constants.ps.F[0]=11;
  renderer.flush();
  await draw();
  assert.deepEqual(bound,[1,2,3,4,1]);
  // The device snapshots the resource tuple when each group is created.
  // Returning to the first material must preserve both slots and their order.
  assert.deepEqual(groups.map(entries=>entries.map(({binding,resource:r})=>
    [binding,r.options?.magFilter??r.name,r.baseMipLevel??0])),[
    [[2,'a',0],[3,'linear',0],[4,'b',0],[5,'linear',0]],
    [[2,'a',0],[3,'linear',0],[4,'b',0],[5,'nearest',0]],
    [[2,'a',0],[3,'linear',0],[4,'b',1],[5,'linear',0]],
    [[2,'b',0],[3,'linear',0],[4,'a',0],[5,'linear',0]]
  ]);
  assert.notDeepEqual(dynamic.at(-1),dynamic[0]);
  assert.equal(renderer.stats().groups,4);
  renderer.close();
});

test('each sampler of a shared view keeps its own later material choices',async t=>{
  const {draw,renderer,packet,bound}=setup(t,{batch:true});
  const [first]=packet.images;
  first.s.type='2d';
  const second={...first,s:{type:'2d',textureBinding:4,samplerBinding:5}};
  packet.ps.result.reflection.samplers.push(second.s);
  packet.images.push(second);
  // Both slots use the same fallback view. Revisit every combination in
  // a different order, including multiple alternate samplers at slot zero.
  for (const order of [[0,1,2,3,4,5],[3,0,5,4,1,2]]) {
    for (const id of order) {
      first.u=['repeat','mirror-repeat','clamp-to-edge'][id>>1];
      second.mag=1+(id&1);
      await draw();
      assert.equal(bound.at(-1),id+1);
    }
    renderer.flush();
  }
  assert.equal(renderer.stats().groups,6);
  renderer.close();
});

test('the material cache rotates after 1024 distinct groups without dropping draws',async t=>{
  const {draw,renderer,packet,bound}=setup(t,{batch:true});
  const item=packet.images[0];
  item.s.type='2d';
  const image=()=>({texture:{createView:()=>({})},lod:0});
  const first=image();
  item.image=first;
  await draw();
  for (let i=1;i<1024;i++) {
    item.image=image();
    await draw();
  }
  item.image=first;
  await draw();
  await draw();
  assert.equal(bound.length,1025);
  assert.deepEqual(bound.slice(-2),[1024,1025]);
  assert.equal(renderer.stats().draws,1026);
  renderer.close();
});

test('skip exact duplicates but preserve changed groups, offsets, stencil and pass boundaries',async t=>{
  const {draw,renderer,packet,references,bindings,dynamic,bound}=setup(t,{batch:true});
  const stencil=packet.stencil={compare:3,fail:1,pass:1,depthFail:1,readMask:255,writeMask:255,reference:7};
  await draw();
  await draw();
  // A new stencil reference alone must not cause a new bind group.
  stencil.reference=2;
  await draw();
  packet.constants.vs.F[0]++;
  await draw();
  packet.constants.ps.F[0]++;
  await draw();
  packet.images[0].u='clamp-to-edge';
  await draw();
  await draw();
  renderer.flush();
  await draw();
  renderer.flush();
  assert.deepEqual(references,[7,2,2]);
  assert.deepEqual(bound,[1,1,1,2,2]);
  assert.deepEqual(dynamic,[[0,256],[512,256],[512,768],[512,768],[512,768]]);
  assert.equal(bindings.draws,8);
  assert.equal(renderer.stats().draws,8);
  renderer.close();
});

test('programmable stencil references are dynamic but masks and operations select a pipeline',async t=>{
  const {packet,draw,renderer,references,pipelines}=setup(t,{batch:true});
  await draw();
  const s=packet.stencil={compare:3,fail:1,pass:1,depthFail:1,readMask:255,writeMask:255,reference:0};
  await draw();
  s.reference=5;
  await draw();
  s.pass=3;
  s.writeMask=15;
  await draw();
  delete packet.stencil;
  await draw();
  renderer.flush();
  // The initial reference is zero. Changing the pipeline keeps the five.
  assert.deepEqual(references,[5]);
  assert.equal(pipelines.length,3);
  assert.equal(pipelines[0].stencilFront,undefined);
  assert.equal(pipelines[1].stencilFront.compare,'equal');
  assert.equal(pipelines[1].stencilBack.passOp,'keep');
  assert.equal(pipelines[2].stencilWriteMask,15);
  assert.equal(pipelines[2].stencilBack.passOp,'replace');
});

test('sampler keys separate both address axes and all three filters, with mip range on the view',async t=>{
  const {draw,renderer,packet,samplerOptions,groups}=setup(t,{batch:true});
  const item=packet.images[0];
  item.s.type='2d';
  item.image={texture:{createView:options=>({options})},lod:1};
  const modes=['repeat','mirror-repeat','clamp-to-edge'];
  const filter=n=>n===2?'linear':'nearest';
  for (const u of modes) for (const v of modes)
    for (const min of [1,2]) for (const mag of [1,2]) for (const mip of [0,1,2]) {
      Object.assign(item,{u,v,min,mag,mip});
      const before=samplerOptions.length;
      await draw();
      const [{resource:texture},{resource:sampler}]=groups.at(-1);
      assert.deepEqual(texture.options,{baseMipLevel:1,mipLevelCount:mip?undefined:1});
      assert.deepEqual(sampler.options,{addressModeU:u,addressModeV:v,
        minFilter:filter(min),magFilter:filter(mag),mipmapFilter:filter(mip)});
      assert.equal(samplerOptions.length,before+(mip===1?0:1));
    }
  assert.equal(samplerOptions.length,3*3*2*2*2);
  assert.equal(groups.length,3*3*2*2*3);
  renderer.close();
});

test('unknown address modes stay distinct from the compact sampler table',async t=>{
  const {draw,renderer,packet,samplerOptions,bound}=setup(t,{batch:true});
  const item=packet.images[0];
  item.s.type='2d';
  item.image={texture:{createView:options=>({options})},lod:0};
  item.min=item.mag=item.mip=1;
  await draw();
  for (const [u,v] of [['unrecognized','repeat'],['repeat','unrecognized'],['repeat','repeat']]) {
    // The fake device accepts invalid address descriptors. A real WebGPU
    // device can reject them, so these must never hit a valid cached mode.
    Object.assign(item,{u,v});
    await draw();
  }
  item.min=77;
  await draw();
  item.u='unrecognized';
  await draw();
  assert.deepEqual(bound,[1,2,3,1,2]);
  assert.deepEqual(samplerOptions.map(x=>[x.addressModeU,x.addressModeV]),[
    ['repeat','repeat'],['unrecognized','repeat'],['repeat','unrecognized']
  ]);
  assert.ok(samplerOptions.every(x=>x.minFilter==='nearest'));
  renderer.close();
});

test('a pass retains replaced buffers and textures until flush, even through wrapper aliases',async t=>{
  const {draw,renderer,packet}=setup(t,{batch:true});
  const item=packet.images[0],alias={};
  const texture=()=>({createView:()=>alias});
  const first=texture(),second=texture(),vb={},ib={};
  item.s.type='2d';
  item.image={texture:first,lod:0};
  packet.vertices.buffer=vb;
  packet.indices.buffer=ib;
  let submitted=0;
  for (const resource of [vb,ib,first,second]) {
    packet.vertices={buffer:vb};
    packet.indices={buffer:ib};
    item.image.texture=first;
    await draw();
    packet.vertices.buffer=ib;
    packet.indices.buffer=vb;
    item.image.texture=second;
    await draw();
    await draw();
    renderer.flush({});
    assert.equal(renderer.stats().submissions,submitted);
    renderer.flush(resource);
    assert.equal(renderer.stats().submissions,++submitted);
  }
  renderer.close();
});

test('sampled textures remain hazards across merged passes and register again after submission',async t=>{
  const {draw,renderer,packet,bindings}=setup(t,{batch:true,mergePasses:true});
  const item=packet.images[0],view={};
  const first={createView:()=>view},second={createView:()=>view};
  item.s.type='2d';
  item.image={texture:first,lod:0};
  await draw();
  await draw();
  renderer.endPass();
  item.image.texture=second;
  await draw();
  item.image=null;
  await draw();
  item.image={texture:second,lod:0};
  await draw();
  renderer.flush({});
  assert.equal(renderer.stats().submissions,0);
  renderer.flush(first);
  assert.equal(renderer.stats().submissions,1);
  await draw();
  renderer.flush(first);
  assert.equal(renderer.stats().submissions,1);
  renderer.flush(second);
  assert.equal(renderer.stats().submissions,2);
  assert.equal(bindings.draws,6);
  renderer.close();
});

test('new passes inherit only the full attachment viewport and default depth range',async t=>{
  const {draw,renderer,packet,bindings}=setup(t,{batch:true,mergePasses:true});
  const {viewports}=bindings;
  packet.depth=false;
  await draw();
  const texture={format:'bgra8unorm',createView:()=>({})};
  packet.color={texture,mip:1,width:320,height:240};
  packet.viewport=[0,0,320,240,0,1];
  await draw();
  assert.deepEqual(viewports,[]);
  packet.viewport[4]=0.25;
  await draw();
  await draw();
  renderer.endPass();
  await draw();
  assert.deepEqual(viewports,[[0,0,320,240,0.25,1],[0,0,320,240,0.25,1]]);
  packet.viewport[4]=0;
  await draw();
  packet.color={texture,mip:0,width:640,height:480};
  await draw();
  assert.deepEqual(viewports.slice(2),[[0,0,320,240,0,1],[0,0,320,240,0,1]]);
  packet.color={texture:{...texture},mip:0};
  packet.viewport=[0,0,640,480,0,1];
  await draw();
  packet.color=null;
  await draw();
  assert.deepEqual(viewports.slice(4),[[0,0,640,480,0,1]]);
  renderer.close();
});

test('encoder state changes only when a binding changes and starts fresh on the next pass',async t=>{
  const {draw,renderer,packet,bindings,dynamic}=setup(t,{batch:true});
  const {vertices,indices,pipelines,viewports}=bindings;
  const v0={id:1},v1={id:2},i0={id:3},i1={id:4};
  packet.vertices.buffer=v0;
  packet.indices.buffer=i0;
  await draw();
  await draw();
  assert.deepEqual(viewports,[]);
  const changes=[10,12,320,240,0.25,0.75];
  for (let i=0;i<6;i++) {
    packet.viewport[i]=changes[i];
    await draw();
    assert.deepEqual(viewports.at(-1),packet.viewport);
  }
  packet.viewport=changes.slice();
  await draw();
  assert.equal(viewports.length,6);
  assert.deepEqual(vertices,[[0,v0,0]]);
  assert.deepEqual(indices,[[i0,'uint16']]);
  assert.equal(pipelines.length,1);
  packet.offset=48;
  await draw();
  packet.vertices.buffer=v1;
  packet.indices.buffer=i1;
  await draw();
  packet.indexSize=4;
  await draw();
  await draw();
  assert.equal(pipelines.length,2);
  assert.notEqual(pipelines[0],pipelines[1]);
  assert.deepEqual(vertices,[[0,v0,0],[0,v0,48],[0,v1,48]]);
  assert.deepEqual(indices,[[i0,'uint16'],[i1,'uint16'],[i1,'uint32']]);
  renderer.flush();
  await draw();
  assert.equal(pipelines.length,3);
  assert.equal(pipelines[1],pipelines[2]);
  assert.equal(vertices.length,4);
  assert.equal(indices.length,4);
  assert.equal(viewports.length,7);
  assert.deepEqual(dynamic,[[0,256],[512,256],[768,256],[768,256],[768,256]]);
  assert.equal(renderer.stats().draws,14);
  renderer.close();
});

test('identical factors with additive and reverse subtract operations use separate pipelines',async t=>{
  const {renderer,packet,draw,bindings,device}=setup(t,{batch:true});
  const create=device.createRenderPipelineAsync,blends=[];
  device.createRenderPipelineAsync=desc=>{
    blends.push(desc.fragment.targets[0].blend);
    return create(desc);
  };
  packet.blend={src:5,dst:2};
  await draw();
  packet.blend.operation='reverse-subtract';
  await draw();
  delete packet.blend.operation;
  await draw();
  assert.equal(blends.length,2);
  for (const channel of ['color','alpha']) {
    assert.equal(blends[0][channel].operation,'add');
    assert.deepEqual(blends[1][channel],{srcFactor:'src-alpha',dstFactor:'one',operation:'reverse-subtract'});
  }
  assert.equal(bindings.pipelines.at(-1),bindings.pipelines[0]);
  renderer.close();
});

test('pipeline lookup distinguishes colliding flags, target formats and mutable blend factors',async t=>{
  const {renderer,packet,draw,bindings,pipelines}=setup(t,{batch:true});
  await draw();
  const first=bindings.pipelines.at(-1);
  packet.write=false;
  await draw();
  assert.equal(pipelines.at(-1).depthWriteEnabled,false);
  packet.strip=false;
  await draw();
  packet.color={texture:{format:'rgba8unorm',createView:()=>({})},width:640,height:480,mip:0};
  await draw();
  packet.blend={src:5,dst:6};
  await draw();
  const blended=bindings.pipelines.at(-1);
  packet.blend.src=3;
  await draw();
  assert.equal(new Set(bindings.pipelines).size,6);
  packet.blend.src=5;
  await draw();
  assert.equal(bindings.pipelines.at(-1),blended);
  Object.assign(packet,{write:true,strip:true,color:null,blend:null});
  await draw();
  assert.equal(bindings.pipelines.at(-1),first);
  assert.equal(pipelines.length,6);
  renderer.close();
});

test('evicting the oldest of 257 pipelines preserves a later collision in the same bucket',async t=>{
  const {renderer,packet,draw,bindings,pipelines}=setup(t,{batch:true});
  const original=packet.elements;
  await draw();
  const first=bindings.pipelines.at(-1);
  packet.write=false;
  await draw();
  const second=bindings.pipelines.at(-1);
  assert.notEqual(first,second);
  for (let i=0;i<255;i++) {
    packet.elements=original.slice();
    await draw();
  }
  assert.equal(pipelines.length,257);
  packet.elements=original;
  await draw();
  assert.equal(bindings.pipelines.at(-1),second);
  assert.equal(pipelines.length,257);
  packet.write=true;
  await draw();
  assert.notEqual(bindings.pipelines.at(-1),first);
  assert.equal(pipelines.length,258);
  packet.write=false;
  await draw();
  assert.notEqual(bindings.pipelines.at(-1),second);
  assert.equal(pipelines.length,259);
  renderer.close();
});

test('recent pipeline lookup distinguishes individual descriptor changes and restores earlier rows',async t=>{
  const {renderer,packet,draw,bindings,pipelines}=setup(t,{batch:true});
  async function verify(obj,changes) {
    await draw();
    const first=bindings.pipelines.at(-1);
    for (const [key,value] of Object.entries(changes)) {
      const before=pipelines.length,original=obj[key];
      obj[key]=value;
      await draw();
      assert.equal(pipelines.length,before+1,key);
      assert.notEqual(bindings.pipelines.at(-1),first,key);
      await draw();
      assert.equal(pipelines.length,before+1,key);
      obj[key]=original;
      await draw();
      assert.equal(bindings.pipelines.at(-1),first,key);
      assert.equal(pipelines.length,before+1,key);
    }
  }
  await verify(packet,{vs:{...packet.vs},ps:{...packet.ps},elements:packet.elements.slice(),
    stride:16,indexSize:4,cull:3,mask:15,compare:5,write:false,depth:false,strip:false,
    color:{texture:{format:'rgba8unorm',createView:()=>({})},width:640,height:480,mip:0}});
  packet.blend={src:5,dst:6};
  await verify(packet.blend,{src:3,dst:2});
  packet.stencil={fail:1,depthFail:1,pass:1,compare:3,reference:0,readMask:255,writeMask:255};
  await verify(packet.stencil,{fail:2,depthFail:2,pass:2,compare:4,readMask:1,writeMask:1});
  renderer.close();
});

test('recent pipelines cannot hide an unavailable alpha, bias or cube specialization',async t=>{
  const {renderer,packet,draw,pipelines}=setup(t,{batch:true});
  await draw();
  for (const [key,value] of [['alphaTest',{func:3,reference:42}],['lodBias',true],['cubeMask',1]]) {
    packet[key]=value;
    const translator={specializeShader(){throw Error('unavailable '+key);}};
    const result=renderer.draw({},translator,packet);
    assert.deepEqual(result,{pending:'WebGPU program: Error: unavailable '+key});
    delete packet[key];
    await draw();
    assert.equal(pipelines.length,1);
  }
  renderer.close();
});

test('rejected specializations cannot pair new shader or declaration identities with old IDs',async t=>{
  const {renderer,packet,draw,pipelines,bindings,translator}=setup(t,{batch:true});
  const reject={specializeShader(){throw Error('unavailable');}};
  await draw();
  const original=bindings.pipelines[0];
  for (const key of ['vs','ps','elements']) {
    const old=packet[key],count=pipelines.length;
    packet[key]=key==='elements'?old.slice():{...old};
    packet.alphaTest={func:3,reference:42};
    assert.match(renderer.draw({},reject,packet).pending,/unavailable/);
    delete packet.alphaTest;
    const pending=renderer.draw({},translator,packet);
    assert.equal(pending.pending,'io',key);
    assert.equal(renderer.draw({},translator,packet).ready,pending.ready);
    await pending.ready;
    await draw();
    assert.notEqual(bindings.pipelines.at(-1),original);
    packet[key]=old;
    await draw();
    assert.equal(bindings.pipelines.at(-1),original);
    assert.equal(pipelines.length,count+1);
  }
  renderer.close();
});

test('out-of-order pipeline completion keeps the earlier error separate from the new vertex shader',async t=>{
  const {renderer,packet,device,translator,bindings}=setup(t,{batch:true});
  const target={rtv:{},dsv:{}},attempt=()=>renderer.draw(target,translator,packet);
  const pending=[];
  device.createRenderPipelineAsync=()=>new Promise((resolve,reject)=>pending.push({resolve,reject}));
  const original=packet.vs,alternate={...original},pipeline={};
  const first=attempt();
  packet.vs=alternate;
  const second=attempt();
  assert.equal(pending.length,2);
  pending[1].resolve(pipeline);
  await second.ready;
  assert.equal(attempt(),0);
  packet.vs=original;
  assert.equal(attempt().ready,first.ready);
  pending[0].reject(Error('first shader failed'));
  await first.ready;
  assert.match(attempt().pending,/first shader failed/);
  packet.vs=alternate;
  assert.equal(attempt(),0);
  assert.equal(bindings.pipelines[0],pipeline);
  assert.ok(bindings.pipelines.every(p=>p===pipeline));
  assert.equal(bindings.draws,2);
  renderer.close();
});

test('pipeline retries share only matching pending work and preserve link failures',async t=>{
  const {renderer,packet,draw,pipelines}=setup(t,{batch:true});
  const target={rtv:{},dsv:{}},translator={linkShaderSemantics:()=>({ok:true})};
  const attempt=()=>renderer.draw(target,translator,packet);
  const first=attempt();
  assert.equal(first.pending,'io');
  assert.equal(attempt().ready,first.ready);
  packet.write=false;
  const second=attempt();
  assert.equal(second.pending,'io');
  assert.notEqual(first.ready,second.ready);
  packet.write=true;
  assert.equal(attempt().ready,first.ready);
  await Promise.all([first.ready,second.ready]);
  await draw();
  packet.indexSize=3;
  const invalid=attempt();
  assert.equal(invalid.pending,'io');
  await invalid.ready;
  assert.match(attempt().pending,/unsupported strip state/);
  packet.indexSize=2;
  await draw();
  assert.equal(pipelines.length,2);
  renderer.close();
});

test('sparse input streams use compact WebGPU slots and snapshot all strides',async t=>{
  const {renderer,packet,draw,bindings,layouts}=setup(t,{batch:true});
  const pos={name:'position'},uv={name:'uv'},next={name:'other uv'};
  packet.vs.result.reflection.inputs.unshift({usage:5,usageIndex:0,location:1});
  packet.elements=[[7,0,1,0,5,0],[1,0,2,0,0,0],[3,0,2,0,3,0]];
  packet.streams=[
    {slot:1,stride:12,offset:16,vertices:{buffer:pos}},
    {slot:7,stride:8,offset:32,vertices:{buffer:uv}}
  ];
  delete packet.vertices;
  delete packet.stride;
  delete packet.offset;
  await draw();
  await draw();
  assert.deepEqual(layouts,[[{arrayStride:12,attributes:[{shaderLocation:0,format:'float32x3',offset:0}]},
    {arrayStride:8,attributes:[{shaderLocation:1,format:'float32x2',offset:0}]}]]);
  assert.deepEqual(bindings.vertices,[[0,pos,16],[1,uv,32]]);
  const original=bindings.pipelines[0];
  packet.streams[1].offset=40;
  await draw();
  packet.streams[1].vertices.buffer=next;
  await draw();
  assert.equal(layouts.length,1);
  assert.deepEqual(bindings.vertices.slice(2),[[1,uv,40],[1,next,40]]);
  packet.streams[1].stride=16;
  await draw();
  assert.equal(layouts[1][1].arrayStride,16);
  packet.streams[1].stride=8;
  await draw();
  assert.equal(bindings.pipelines.at(-1),original);
  assert.equal(layouts.length,2);
  renderer.flush(uv);
  assert.equal(renderer.stats().submissions,1);
  await draw();
  assert.deepEqual(bindings.vertices.slice(-2),[[0,pos,16],[1,next,40]]);
  renderer.flush(pos);
  assert.equal(renderer.stats().submissions,2);
  await draw();
  renderer.flush(next);
  assert.equal(renderer.stats().submissions,3);
  assert.equal(bindings.draws,8);
  renderer.close();
});

test('secondary streams retain replaced buffers across merged passes until submission',async t=>{
  const {renderer,packet,draw,bindings}=setup(t,{batch:true,mergePasses:true});
  const first={name:'first'},second={name:'second'};
  packet.vs.result.reflection.inputs.push({usage:5,usageIndex:0,location:1});
  packet.elements.push([5,0,1,0,5,0]);
  packet.streams=[
    {slot:0,stride:12,offset:0,vertices:{buffer:{}}},
    {slot:5,stride:8,offset:0,vertices:{buffer:first}}
  ];
  const uv=packet.streams[1];
  for (let i=0;i<40;i++) await draw();
  uv.offset=8;
  await draw();
  uv.vertices.buffer=second;
  await draw();
  renderer.endPass();
  await draw();
  assert.deepEqual(bindings.vertices.filter(([slot])=>slot===1),
    [[1,first,0],[1,first,8],[1,second,8],[1,second,8]]);
  renderer.flush({});
  assert.equal(renderer.stats().submissions,0);
  renderer.flush(first);
  assert.equal(renderer.stats().submissions,1);
  await draw();
  renderer.flush(first);
  assert.equal(renderer.stats().submissions,1);
  renderer.flush(second);
  assert.equal(renderer.stats().submissions,2);
  renderer.close();
});

test('four to eight streams retain every stride bit, including the last slot',async t=>{
  const {renderer,packet,draw,bindings,layouts}=setup(t,{batch:true});
  for (const count of [4,5,8]) {
    const slots=Array.from({length:count},(_,i)=>8-count+i);
    packet.vs.result.reflection.inputs=slots.map(slot=>({usage:5,usageIndex:slot,location:slot}));
    packet.elements=slots.map(slot=>[slot,0,0,0,5,slot]);
    packet.streams=slots.map(slot=>({slot,offset:0,stride:2048,vertices:{buffer:{}}}));
    await draw();
    const original=bindings.pipelines.at(-1);
    for (let i=1;i<count;i++) {
      const before=layouts.length;
      packet.streams[i].stride=2044;
      await draw();
      assert.equal(layouts.length,before+1);
      assert.equal(layouts.at(-1)[i].arrayStride,2044);
      packet.streams[i].stride=2048;
      await draw();
      assert.equal(bindings.pipelines.at(-1),original);
      assert.equal(layouts.length,before+1);
    }
  }
  renderer.close();
});

test('switching a single nonzero D3D stream and the default stream restores slot zero',async t=>{
  const {renderer,packet,draw,bindings}=setup(t,{batch:true});
  const first={name:'regular'},second={name:'sparse'};
  packet.vertices.buffer=first;
  const original=packet.elements;
  await draw();
  packet.elements=[[4,0,2,0,0,0]];
  packet.streams=[{slot:4,stride:12,offset:24,vertices:{buffer:second}}];
  await draw();
  packet.elements=original;
  delete packet.streams;
  await draw();
  assert.deepEqual(bindings.vertices,[[0,first,0],[0,second,24],[0,first,0]]);
  assert.equal(bindings.draws,3);
  renderer.close();
});

test('mismatched slots cannot reuse a pipeline or bind a compact stream to the wrong input',async t=>{
  const {renderer,packet,draw,bindings}=setup(t,{batch:true});
  const stream=slot=>({slot,stride:12,offset:0,vertices:{buffer:{}}});
  packet.elements=[[2,0,2,0,0,0]];
  packet.streams=[stream(2)];
  await draw();
  const target={rtv:{},dsv:{}},translator={linkShaderSemantics:()=>({ok:true})};
  const attempt=()=>renderer.draw(target,translator,packet);
  for (const streams of [[],[null],[stream(2),stream(2)],[stream(3),stream(2)],
    [{...stream(2),offset:1}],[{...stream(2),stride:0}],[{...stream(2),vertices:null}]]) {
    packet.streams=streams;
    assert.match(attempt().pending,/invalid vertex streams/);
  }
  for (const streams of [[stream(1)],[stream(1),stream(2)]]) {
    packet.streams=streams;
    const result=attempt();
    assert.equal(result.pending,'io');
    await result.ready;
    assert.match(attempt().pending,/vertex stream/);
  }
  assert.equal(bindings.draws,1);
  packet.streams=[stream(2)];
  await draw();
  assert.equal(bindings.draws,2);
  renderer.close();
});

function packedLinks(t) {
  const fixture=setup(t,{batch:true});
  const {packet,device,translator}=fixture;
  const locations=[],variants=[],groups=[],layouts=[];
  const create=device.createRenderPipelineAsync;
  const declaration=packet.elements=[[0,0,2,0,0,0],[0,12,4,0,10,0]];
  packet.stride=16;
  packet.vs.result.reflection.inputs.push({usage:10,usageIndex:0,location:1});
  translator.specializeShader=(source,{bgraInputLocations})=>{
    locations.push(bgraInputLocations);
    return {...source,ok:true,wgsl:'packed '+bgraInputLocations.join(',')};
  };
  device.createShaderModule=({code})=>({code});
  device.createBindGroupLayout=({entries})=>{groups.push(entries);return entries;};
  device.createPipelineLayout=({bindGroupLayouts})=>{layouts.push(bindGroupLayouts);return bindGroupLayouts;};
  device.createRenderPipelineAsync=desc=>{
    variants.push(desc.vertex.module);
    return create(desc);
  };
  return {...fixture,declaration,locations,variants,bindLayouts:groups,pipelineLayouts:layouts};
}

test('clipped packed colors preserve swizzling and have separate cached shader variants',async t=>{
  const {packet,draw,renderer,translator,variants}=packedLinks(t);
  const options=[];
  translator.specializeShader=({reflection},flags)=>{
    options.push(flags);
    const clipped=reflection.kind==='vertex' && flags.clipPlaneCount;
    return {ok:true,wgsl:reflection.kind,reflection:clipped?
      {...reflection,clipPlanesOffset:32,uniformBytes:128}:reflection};
  };
  await draw();
  packet.clipPlanes=new Float32Array(24);
  await draw();
  packet.write=false;
  await draw();
  packet.clipPlanes=undefined;
  await draw();
  assert.deepEqual(options,[{bgraInputLocations:[1]},{clipPlaneCount:6},
    {bgraInputLocations:[1],clipPlaneCount:6}]);
  assert.notEqual(variants[0],variants[1]);
  assert.equal(variants[1],variants[2]);
  assert.equal(variants[0],variants[3]);
  renderer.close();
});

test('packed vertex modules follow the shader and BGRA locations, not render state',async t=>{
  const {packet,draw,renderer,declaration,locations,variants,bindLayouts,pipelineLayouts}=packedLinks(t);
  await draw();
  packet.write=false;
  await draw();
  packet.blend={src:5,dst:6};
  await draw();
  packet.elements=[[0,0,4,0,0,0],[0,4,2,0,10,0]];
  await draw();
  packet.elements=declaration;
  packet.cull=3;
  await draw();
  packet.vs={...packet.vs};
  await draw();
  assert.deepEqual(locations,[[1],[0],[1]]);
  assert.equal(variants.length,6);
  for (const i of [1,2,4]) assert.equal(variants[i],variants[0]);
  for (const i of [3,5]) assert.notEqual(variants[i],variants[0]);
  assert.equal(bindLayouts.length,1);
  assert.equal(pipelineLayouts.length,1);
  renderer.close();
});

test('layout reuse respects each binding number, dimension and renderer lifetime',async t=>{
  for (let n=0;n<2;n++) {
    const {packet,draw,renderer,bindLayouts,pipelineLayouts}=packedLinks(t);
    const s=packet.images[0].s;
    for (const [mask,type,textureBinding,samplerBinding] of [
      [1,'cube',2,3],[2,'2d',2,3],[3,'2d',4,3],[4,'2d',4,5],[5,'cube',2,3]
    ]) {
      packet.mask=mask;
      Object.assign(s,{type,textureBinding,samplerBinding});
      await draw();
    }
    assert.equal(pipelineLayouts.length,4);
    assert.deepEqual(bindLayouts.map(entries=>[entries[2].texture.viewDimension,entries[2].binding,entries[3].binding]),
      [['cube',2,3],['2d',2,3],['2d',4,3],['2d',4,5]]);
    renderer.close();
  }
});

test('rejected pipeline creation publishes no shared layout or vertex module',async t=>{
  const {draw,packet,renderer,device,locations,bindLayouts}=packedLinks(t);
  const create=device.createRenderPipelineAsync;
  device.createRenderPipelineAsync=async()=>{throw Error('rejected pipeline');};
  await assert.rejects(draw(),/rejected pipeline/);
  device.createRenderPipelineAsync=create;
  packet.write=false;
  await draw();
  assert.deepEqual(locations,[[1],[1]]);
  assert.equal(bindLayouts.length,2);
  renderer.close();
});

test('vertex and layout caches release the oldest entry after 256 successful links',async t=>{
  const {packet,draw,renderer,locations,bindLayouts}=packedLinks(t);
  const original=packet.vs,s=packet.images[0].s;
  await draw();
  for (let i=1;i<=256;i++) {
    packet.vs={...original};
    s.samplerBinding=3+i;
    await draw();
  }
  packet.vs=original;
  s.samplerBinding=3;
  await draw();
  assert.equal(locations.length,258);
  assert.equal(bindLayouts.length,258);
  renderer.close();
});

test('int and bool views follow writes, changed offsets and register counts',async t=>{
  const {draw,renderer,packet,writes}=setup(t);
  t.after(()=>renderer.close());
  const ref=packet.ps.result.reflection,bank=packet.constants.ps;
  Object.assign(ref,{intRegionBytes:16,boolRegionBytes:16,uniformBytes:48});
  const data=Uint8Array.from({length:96},(_,i)=>i);
  bank.I=data.subarray(4,36);
  bank.B=data.subarray(52,84);
  async function check() {
    await draw();
    const n=ref.intRegionBytes;
    assert.deepEqual(writes.at(-1).bytes.subarray(16),
      new Uint8Array([...bank.I.slice(0,n),...bank.B.slice(0,32-n)]));
  }
  await check();
  bank.I[15]=255;
  bank.B[0]=203;
  await check();
  bank.I=data.subarray(8,40);
  bank.B=data.subarray(48,80);
  await check();
  ref.intRegionBytes=32;
  ref.boolRegionBytes=0;
  await check();
  ref.intRegionBytes=0;
  ref.boolRegionBytes=32;
  await check();
  bank.B=data.subarray(0,31);
  await assert.rejects(draw(),/unsupported shader constant layout/);
});

test('one material traversal tracks a later sampler even after a null binding and pass change',async t=>{
  const {draw,renderer,packet}=setup(t,{batch:true,mergePasses:true});
  const s={type:'2d',index:5,textureBinding:4,samplerBinding:5};
  const view={},first={createView:()=>view},second={createView:()=>view};
  packet.ps.result.reflection.samplers.push(s);
  const item={...packet.images[0],s,image:{texture:first,lod:0}};
  packet.images.push(item);
  // Every material walk must resolve and retain the same two resources.
  let visits=0;
  const images=packet.images;
  packet.images={*[Symbol.iterator]() { visits++; yield* images; }};
  await draw();
  renderer.endPass();
  item.image.texture=second;
  await draw();
  assert.equal(visits,2);
  renderer.flush(second);
  assert.equal(renderer.stats().submissions,1);
  item.image.texture=first;
  await draw();
  renderer.flush(second);
  assert.equal(renderer.stats().submissions,1);
  renderer.flush(first);
  assert.equal(renderer.stats().submissions,2);
  renderer.close();
});

test('merged encoder tracks resources on both sides of the short registration list',async t=>{
  const {draw,renderer,packet}=setup(t,{batch:true,mergePasses:true});
  const clears=Array.from({length:34},()=>({}));
  const vb={},ib={},source={createView:()=>({})};
  packet.vertices.buffer=vb;
  packet.indices.buffer=ib;
  packet.images[0].s.type='2d';
  packet.images[0].image={texture:source,lod:0};
  let submissions=0;
  for (const hazard of [clears[0],clears[31],clears[32],clears[33],source,vb,ib]) {
    for (const texture of clears) renderer.clearEncoder(texture);
    await draw();
    renderer.endPass();
    renderer.flush({});
    assert.equal(renderer.stats().submissions,submissions);
    renderer.flush(hazard);
    assert.equal(renderer.stats().submissions,++submissions);

    // Submitting an encoder must release both early and late references.
    const lone={};
    renderer.clearEncoder(lone);
    for (const stale of [...clears,source,vb,ib]) renderer.flush(stale);
    assert.equal(renderer.stats().submissions,submissions);
    renderer.flush(lone);
    assert.equal(renderer.stats().submissions,++submissions);
  }
  renderer.close();
});

test('a sparse sampler slot registers the same texture again after each submit',async t=>{
  const {draw,renderer,packet}=setup(t,{batch:true,mergePasses:true});
  const first=packet.images[0],s={type:'2d',textureBinding:4,samplerBinding:5};
  packet.ps.result.reflection.samplers.push(s);
  const source={createView:()=>({})};
  packet.images.push({...first,s,image:{texture:source,lod:0}});
  // The null first cube leaves a hole in the per-encoder sampler list.
  // Repeat with a clear-only encoder between draws and with a full spill set.
  for (let i=0;i<4;i++) {
    if (i===2) for (let j=0;j<33;j++) renderer.clearEncoder({});
    await draw();
    renderer.flush(source);
    assert.equal(renderer.stats().submissions,i*2+1);
    const clear={};
    renderer.clearEncoder(clear);
    renderer.flush(source);
    assert.equal(renderer.stats().submissions,i*2+1);
    renderer.flush(clear);
    assert.equal(renderer.stats().submissions,i*2+2);
  }
  renderer.close();
});

test('vertex constant probes only reject reuse and never hide a changed word',async t=>{
  for (const count of [76,80,96]) {
    const {draw,renderer,packet,writes}=setup(t,{batch:true});
    const bank=new Uint32Array(count);
    packet.constants.vs.F=new Uint8Array(bank.buffer);
    Object.assign(packet.vs.result.reflection,{floatRegionBytes:bank.byteLength,
      viewportOffset:bank.byteLength,uniformBytes:bank.byteLength+16});
    await draw();
    renderer.flush();
    for (const at of [0,3,4,79,80,81,82,83,84,count-1].filter(i=>i<count)) {
      const before=writes.length;
      bank[at]^=0x7f800001;
      await draw();
      await draw();
      renderer.flush();
      assert.equal(writes.length,before+1);
      assert.deepEqual(writes.at(-1).bytes.slice(0,bank.byteLength),packet.constants.vs.F);
    }
    renderer.close();
  }
});

test('the last sampled 2D view follows mutable LOD, mip range and texture across merged passes',async t=>{
  const {draw,renderer,packet,bound,groups,commands}=setup(t,{batch:true,mergePasses:true});
  const item=packet.images[0];
  item.s.type='2d';
  const texture=id=>({createView:options=>({id,...options})});
  const a=texture('a'),b=texture('b');
  const image=item.image={texture:a,lod:0};
  await draw();
  await draw();
  image.lod=2;
  await draw();
  item.mip=0;
  await draw();
  renderer.endPass();
  await draw();
  image.texture=b;
  await draw();
  image.texture=a;
  await draw();
  renderer.flush(b);
  assert.equal(commands.at(-1),'submit');
  await draw();
  renderer.flush(a);
  assert.equal(commands.filter(x=>x==='submit').length,2);
  assert.deepEqual(bound,[1,2,3,3,4,3,3]);
  assert.deepEqual(groups.map(entries=>entries[0].resource),[
    {id:'a',baseMipLevel:0,mipLevelCount:undefined},
    {id:'a',baseMipLevel:2,mipLevelCount:undefined},
    {id:'a',baseMipLevel:2,mipLevelCount:1},
    {id:'b',baseMipLevel:2,mipLevelCount:1}
  ]);
  renderer.close();
});

test('dynamic scissor and stencil follow the pass across pipelines, mutations and resets',async t=>{
  const {packet,draw,renderer,references,scissors,bindings,passes}=setup(t,{batch:true,mergePasses:true});
  const stencil=packet.stencil={compare:3,fail:1,pass:1,depthFail:1,readMask:255,writeMask:255,reference:0};
  packet.scissor=[0,0,640,480];
  await draw();
  assert.deepEqual(scissors,[]);
  const rect=packet.scissor=[2,3,50,60];
  stencil.reference=17;
  await draw();
  stencil.pass=3;
  await draw();
  delete packet.stencil;
  await draw();
  packet.stencil=stencil;
  await draw();
  rect[2]=0;
  await draw();
  packet.scissor=[2,3,0,60];
  await draw();
  packet.scissor=null;
  stencil.reference=0;
  await draw();
  packet.color={texture:{format:'bgra8unorm',createView:()=>({})},width:320,height:240,mip:1};
  packet.viewport=[0,0,320,240,0,1];
  stencil.reference=17;
  packet.scissor=[2,3,0,60];
  await draw();
  packet.scissor=[0,0,320,240];
  await draw();
  renderer.flush();
  await draw();
  renderer.close();
  assert.equal(bindings.draws,11);
  assert.equal(passes.length,3);
  assert.deepEqual(references,[17,0,17,17]);
  assert.deepEqual(scissors,[[2,3,50,60],[2,3,0,60],[0,0,640,480],[2,3,0,60],[0,0,320,240]]);
});

test('depth bias changes select distinct pipelines and resetting restores the original',async t=>{
  const {packet,draw,renderer,pipelines}=setup(t,{batch:true});
  await draw();
  packet.rasterBias={depthBias:8389,depthBiasSlopeScale:1};
  await draw();
  packet.rasterBias={depthBias:8389,depthBiasSlopeScale:2};
  await draw();
  packet.rasterBias={depthBias:-8389,depthBiasSlopeScale:2};
  await draw();
  delete packet.rasterBias;
  await draw();
  renderer.flush();
  assert.deepEqual(pipelines.map(p=>[p.depthBias,p.depthBiasSlopeScale]),
    [[undefined,undefined],[8389,1],[8389,2],[-8389,2]]);
});
