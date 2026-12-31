import {attachmentView} from './texture.mjs';

// A single D9WG variant covers all six D3D9 planes. Disabled planes
// contribute zero distance and never discard a fragment.
const clipPlaneCount=6;

// D3DCOLOR is only usable with the matching BGRA program variant.
export function floatLayout(elements,streams,inputs) {
  return attributeLayout(elements,streams,inputs,false);
}

function attributeLayout(elements,streams,inputs,packed) {
  const formats=['float32','float32x2','float32x3','float32x4'];
  const buffers=new Map(),locations=new Set();
  for (const {usage,usageIndex,location} of inputs) {
    const matches=elements.filter(e=>e[4]===usage && e[5]===usageIndex);
    if (matches.length!==1 || locations.has(location)) throw Error('ambiguous or missing vertex input');
    locations.add(location);
    const [slot,offset,type,method]=matches[0];
    const stream=streams.find(s=>s.slot===slot);
    const color=packed && type===4;
    if (!stream || slot<0 || (!color && !formats[type]) || method || offset<0 || offset%4 ||
        stream.stride%4 || offset+(color?4:4*(type+1))>stream.stride || stream.stride>2048)
      throw Error('unsupported vertex stream or attribute format');
    if (!buffers.has(slot)) buffers.set(slot,{slot,arrayStride:stream.stride,attributes:[]});
    buffers.get(slot).attributes.push({shaderLocation:location,format:color?'unorm8x4':formats[type],offset});
  }
  return [...buffers.values()].sort((a,b)=>a.slot-b.slot);
}

// Compare four raw words per iteration. OR the differences so equal bit
// flips cannot cancel. The scalar tail preserves the exact first mismatch.
function compareWords(last,start,values,i) {
  const end=values.length-3;
  for (;i<end;i+=4) {
    const j=start+i;
    if ((last[j]^values[i]) | (last[j+1]^values[i+1]) |
        (last[j+2]^values[i+2]) | (last[j+3]^values[i+3])) break;
  }
  while (i<values.length && last[start+i]===values[i]) i++;
  return i;
}

function packingViews(target) {
  const {buffer,byteOffset,byteLength}=target;
  return {target,source:null,prefix:null,
    wordsI:null,wordsB:null,sourceI:null,prefixI:null,sourceB:null,prefixB:null,
    words:new Uint32Array(buffer,byteOffset,byteLength/4),
    floats:new Float32Array(buffer,byteOffset,byteLength/4)};
}

// Both register regions are typically 16 bytes. Read fresh words on every
// draw. Leave unaligned, shared and overlapping byte copies to TypedArray.set.
function registerWords(prefix,target) {
  return prefix instanceof Uint8Array && prefix.length===16 && prefix.byteOffset%4===0 &&
    prefix.buffer instanceof ArrayBuffer && prefix.buffer!==target.buffer ? new Uint32Array(prefix.buffer,prefix.byteOffset,4) : null;
}

function copyRegister(target,words,at,prefix,source) {
  if (source && at%4===0 && at>=0 && at+16<=target.length) {
    const p=at/4;
    words[p]=source[0];
    words[p+1]=source[1];
    words[p+2]=source[2];
    words[p+3]=source[3];
  } else target.set(prefix,at);
}

export function packConstants(target,reflection,bank,width,height,alphaTest,images) {
  return pack(packingViews(target),reflection,bank,width,height,alphaTest,images);
}

function pack(views,reflection,bank,width,height,alphaTest,images,planes) {
  const {target,words,floats}=views;
  const {floatRegionBytes:f,intRegionBytes:i,boolRegionBytes:b,uniformBytes,viewportOffset}=reflection;
  const vertex=reflection.kind==='vertex';
  const alpha=reflection.alphaTestOffset>=0;
  const bias=reflection.samplerLodBiasOffset>=0;
  const trailing=f+i+b+(vertex||alpha?16:0);
  const count=bias?reflection.samplerBiasCount:0;
  if (bias && (vertex || !images || reflection.samplerLodBiasOffset!==trailing ||
      !(count>=4 && count<=16 && count%4===0))) throw Error('unsupported sampler bias layout');
  if (alpha!==!!alphaTest || (alpha && (vertex || reflection.alphaTestOffset!==f+i+b)) ||
      target.length!==uniformBytes || trailing+4*count+(planes?planes.byteLength:0)!==uniformBytes ||
      (planes && (!vertex || planes.length!==clipPlaneCount*4 || reflection.clipPlanesOffset!==trailing)) ||
      (vertex && viewportOffset!==f+i+b) || f>bank.F.length || i>bank.I.length || b>bank.B.length)
    throw Error('unsupported shader constant layout');
  if (f) {
    // Reuse only the view. Guest writes can change its contents between
    // consecutive draws, and shader defaults below belong to the copy.
    // Exact-sized banks are already the prefix. Avoid allocating a new
    // subarray every time a batch alternates between captured packets.
    if (bank.F.length===f) target.set(bank.F);
    else {
      if (views.source!==bank.F || views.prefix.length!==f) {
        views.prefix=bank.F.subarray(0,f);
        views.source=bank.F;
      }
      target.set(views.prefix);
    }
  }
  if (i && bank.I.length===i) target.set(bank.I,f);
  else if (i) {
    if (views.sourceI!==bank.I || views.prefixI.length!==i) {
      views.prefixI=bank.I.subarray(0,i);
      views.sourceI=bank.I;
      views.wordsI=registerWords(views.prefixI,target);
    }
    copyRegister(target,words,f,views.prefixI,views.wordsI);
  }
  if (b && bank.B.length===b) target.set(bank.B,f+i);
  else if (b) {
    if (views.sourceB!==bank.B || views.prefixB.length!==b) {
      views.prefixB=bank.B.subarray(0,b);
      views.sourceB=bank.B;
      views.wordsB=registerWords(views.prefixB,target);
    }
    copyRegister(target,words,f+i,views.prefixB,views.wordsB);
  }
  for (const d of reflection.floatDefaults) {
    // The translator produces four-number arrays for DEF. Keep typed
    // arrays on set() for overlapping buffers and raw NaN payloads.
    const v=d.values,at=d.register*4;
    if (Array.isArray(v) && v.length===4 && Number.isInteger(at) && at>=0 && at+4<=floats.length) {
      floats[at]=v[0];
      floats[at+1]=v[1];
      floats[at+2]=v[2];
      floats[at+3]=v[3];
    } else floats.set(v,at);
  }
  for (const d of reflection.intDefaults) words.set(d.values,f/4+d.register*4);
  for (const d of reflection.boolDefaults) words[(f+i)/4+d.register]=+d.value;
  if (vertex) {
    const p=viewportOffset/4;
    floats[p]=width;
    floats[p+1]=height;
    floats[p+2]=floats[p+3]=0;
    if (planes) floats.set(planes,reflection.clipPlanesOffset/4);
  }
  if (alpha) {
    const {reference,func}=alphaTest;
    if (!Number.isInteger(reference) || reference<0 || reference>255 ||
        !Number.isInteger(func) || func<1 || func>8) throw Error('invalid alpha test');
    const p=reflection.alphaTestOffset/4;
    words[p]=reference;
    words[p+1]=func-1;
    words[p+2]=words[p+3]=0;
  }
  if (bias) {
    floats.fill(0,trailing/4);
    for (const {s,bias:value=0} of images) {
      if (!Number.isInteger(s.index) || s.index<0 || s.index>=count || !Number.isFinite(value))
        throw Error('invalid sampler bias');
      floats[trailing/4+s.index]=value;
    }
  }
  return target;
}

// D3DCMPFUNC minus one is the pass mask for less, equal and greater.
// Specialize once per pixel program. Both the mask and reference are dynamic.
const alphaTestDiscard=`
    let a8 = u32(clamp(result.color0.a,0.0,1.0)*255.0+0.5);
    let ref8 = d9c.alpha_test.x;
    let relation = select(select(4u,1u,a8 < ref8),2u,a8 == ref8);
    if ((relation & d9c.alpha_test.y) == 0u) { discard; }`;

export function alphaProgram(translator,ps) {
  return pixelProgram(translator,ps,true,false);
}

export function pixelProgram(translator,ps,alpha,bias,cubeMask=0,clip=false) {
  const options=alpha?{alphaTestUniform:true,alphaTestDiscard}:{};
  if (clip) options.clipPlaneCount=clipPlaneCount;
  if (bias) options.samplerLodBiasUniform=true;
  if (cubeMask) {
    options.legacySamplerTypes={};
    for (let i=0;i<16;i++) if (cubeMask&(1<<i)) options.legacySamplerTypes[i]='cube';
  }
  const result=translator.specializeShader(ps.result,options);
  if (!result.ok || (alpha && !(result.reflection.alphaTestOffset>=0)) ||
      (bias && !(result.reflection.samplerLodBiasOffset>=0)))
    throw Error(result.error??'missing pixel uniform');
  if (cubeMask) {
    const samplers=result.reflection.samplers;
    const base=ps.result.reflection.samplers;
    if (base.length!==samplers.length || base.some((s,i)=>{
      const next=samplers[i];
      return s.index!==next.index || s.textureBinding!==next.textureBinding ||
        s.samplerBinding!==next.samplerBinding || next.depth ||
        next.type!==(cubeMask&(1<<s.index)?'cube':s.type);
    })) throw Error('incompatible cube specialization');
  }
  return result;
}

const comparisons=[null,'never','less','equal','less-equal','greater','not-equal','greater-equal','always'];

export function programLayout(translator,vs,ps,elements,streams,state) {
  const v=vs.result.reflection,p=ps.result.reflection;
  // VS 1.1 uses implicit input semantics from D9WG. As with VS 2,
  // require an unambiguous declaration and a direct varying link.
  const supportedVertex=v.version.major===2 || (v.version.major===1 && v.version.minor===1);
  // The inventory background uses PS 1.3 with two interpolated UVs.
  // D9WG emits r0 as the sole color result for PS 1.x, so reflection
  // contains no explicit oC register for that model.
  const supportedPixel=p.version.major===1 && p.version.minor===3
    ?p.colorOutputs.length===0
    :p.version.major===2 && p.colorOutputs.length===1 && p.colorOutputs[0]===0;
  if (v.kind!=='vertex' || p.kind!=='pixel' || !supportedVertex || !supportedPixel ||
      v.samplers.length || p.samplers.some(s=>!['2d','cube'].includes(s.type)||s.depth) ||
      p.writesDepth)
    throw Error('unsupported shader pair');
  const link=translator.linkShaderSemantics(v,p);
  if (!link.ok || link.link) throw Error(link.error??'shader specialization required');
  const layout=attributeLayout(elements,streams,v.inputs,true);
  const {indexSize,cull,mask,compare}=state;
  if (![2,4].includes(indexSize) || ![1,2,3].includes(cull) || !comparisons[compare] || mask<0 || mask>15)
    throw Error('unsupported strip state');
  return layout;
}

function packedLocations(layout) {
  const locations=[];
  for (const {attributes} of layout) for (const a of attributes)
    if (a.format==='unorm8x4') locations.push(a.shaderLocation);
  return locations;
}

// D9WG appends clip equations after the viewport and computes distances
// from homogeneous oPos. Existing register offsets must not move.
export function vertexProgram(translator,vs,layout,bgraInputLocations=packedLocations(layout),clip=false) {
  if (!clip && !bgraInputLocations.length) return vs.result;
  const options=bgraInputLocations.length?{bgraInputLocations}:{};
  if (clip) options.clipPlaneCount=clipPlaneCount;
  const result=translator.specializeShader(vs.result,options);
  const bytes=vs.result.reflection.uniformBytes;
  if (!result.ok || result.reflection.uniformBytes!==bytes+(clip?clipPlaneCount*16:0) ||
      (clip && result.reflection.clipPlanesOffset!==bytes))
    throw Error(result.error??'invalid vertex variant');
  return result;
}

// D3DBLEND_ZERO through D3DBLEND_SRCALPHASAT. WebGPU
// evaluates color factors using the alpha component for the alpha equation.
const factors=[null,'zero','one','src','one-minus-src','src-alpha','one-minus-src-alpha',
  'dst-alpha','one-minus-dst-alpha','dst','one-minus-dst','src-alpha-saturated'];

export function blendComponent(blend) {
  if (!blend) return;
  const srcFactor=factors[blend.src],dstFactor=factors[blend.dst];
  if (!srcFactor || !dstFactor) throw Error('unsupported blend factors');
  return {srcFactor,dstFactor,operation:blend.operation??'add'};
}

const operations=[null,'keep','zero','replace','increment-clamp','decrement-clamp','invert','increment-wrap','decrement-wrap'];

export function programDepth(state) {
  if (state.depth===false) return;
  const result={format:'depth24plus-stencil8',depthWriteEnabled:state.write,depthCompare:comparisons[state.compare]};
  if (state.rasterBias) Object.assign(result,state.rasterBias);
  const s=state.stencil;
  if (s) {
    const face={compare:comparisons[s.compare],failOp:operations[s.fail],
      depthFailOp:operations[s.depthFail],passOp:operations[s.pass]};
    Object.assign(result,{stencilFront:face,stencilBack:face,
      stencilReadMask:s.readMask,stencilWriteMask:s.writeMask});
  }
  return result;
}

function bindingLayout(device,p,state) {
  // D9WG reserves both constant banks even for a texture-only pixel shader.
  // Auto layout omits statically unused bindings, rejecting that bind group.
  const entries=[
    {binding:0,visibility:GPUShaderStage.VERTEX,buffer:{type:'uniform',hasDynamicOffset:!!state.batch}},
    {binding:1,visibility:GPUShaderStage.FRAGMENT,buffer:{type:'uniform',hasDynamicOffset:!!state.batch}}
  ];
  for (const s of p.samplers) {
    entries.push({binding:s.textureBinding,visibility:GPUShaderStage.FRAGMENT,texture:{viewDimension:s.type}},
      {binding:s.samplerBinding,visibility:GPUShaderStage.FRAGMENT,sampler:{type:'filtering'}});
  }
  const group=device.createBindGroupLayout({entries});
  return {group,layout:device.createPipelineLayout({bindGroupLayouts:[group]})};
}

function remember(entries,key,value) {
  entries.set(key,value);
  if (entries.size>256) entries.delete(entries.keys().next().value);
}

export async function linkStrip(device,translator,vs,ps,elements,streams,state,cache) {
  const layout=programLayout(translator,vs,ps,elements,streams,state);
  if (state.exactStreams && (layout.length!==streams.length ||
      layout.some(({slot},i)=>slot!==streams[i].slot)))
    throw Error('vertex stream layout mismatch');
  const locations=packedLocations(layout);
  const variant=cache && (locations.length || state.clip)?
    cache.id(vs)+(state.clip?':clip:':':')+locations.join(','):undefined;
  let vertex=variant && cache.vertices.get(variant);
  if (!vertex || vertex.translator!==translator || vertex.source!==vs.result) {
    const program=vertexProgram(translator,vs,layout,locations,state.clip);
    const module=program===vs.result?vs.module:device.createShaderModule({code:program.wgsl});
    vertex={source:vs.result,translator,module,reflection:program.reflection};
  }
  const p=ps.result.reflection;
  const {format,indexSize,cull,mask,blend}=state;
  const component=blendComponent(blend);
  // Layouts contain the two constant banks and exactly the ordered
  // sampler bindings. Sizes and texture objects are set by the bind group.
  let key=state.batch?'dynamic':'static';
  if (cache) for (const s of p.samplers)
    key+='|'+s.textureBinding+','+s.samplerBinding+','+s.type;
  const bindings=cache?.layouts.get(key)??bindingLayout(device,p,state);
  const pipeline=await device.createRenderPipelineAsync({
    layout:bindings.layout,multisample:{count:state.sampleCount??1},
    vertex:{module:vertex.module,entryPoint:vertex.reflection.entryPoint,
      buffers:layout.map(({arrayStride,attributes})=>({arrayStride,attributes}))},
    fragment:{module:ps.module,entryPoint:p.entryPoint,targets:[{format,writeMask:mask,
      blend:blend?{color:component,alpha:component}:undefined}]},
    primitive:{...(state.strip===false?{topology:'triangle-list'}:
      {topology:'triangle-strip',stripIndexFormat:indexSize===2?'uint16':'uint32'}),
      frontFace:'cw',cullMode:[null,'none','front','back'][cull]},
    depthStencil:programDepth(state)
  });
  // Publish only after WebGPU has accepted the complete pipeline. A
  // failed variant cannot poison a later state using the same shader.
  if (cache && !cache.closed) {
    if (variant) remember(cache.vertices,variant,vertex);
    remember(cache.layouts,key,bindings);
  }
  return {pipeline,layout,group:bindings.group,vertexReflection:vertex.reflection};
}

export function programRenderer(device,{batch=false,capacity=1024*1024,mergePasses=false,beforeSubmit}={}) {
  const pipelines=new Set(),ids=new WeakMap(),samplers=new Map(),views=new WeakMap();
  const variants=new WeakMap();
  const links={vertices:new Map(),layouts:new Map(),id};
  function pixelVariant(translator,ps,alpha,bias,cubeMask=0,clip) {
    const key=Number(!!alpha)+2*Number(!!bias)+4*Number(clip)+8*cubeMask;
    if (!key) return ps;
    if (!variants.has(ps)) variants.set(ps,Object.create(null));
    const cache=variants.get(ps);
    if (!cache[key]) {
      const result=pixelProgram(translator,ps,alpha,bias,cubeMask,clip);
      cache[key]={result,module:device.createShaderModule({code:result.wgsl})};
    }
    return cache[key];
  }
  let next=0;
  function id(row) {
    const found=ids.get(row);
    if (found!==undefined) return found;
    ids.set(row,++next);
    return next;
  }
  // This index only selects a bucket. Every field must match, including
  // flags and the color format, even when two descriptors collide.
  const buckets=new Array(512);
  let recent,lastVS,lastPS,lastElements;
  function matches(a,packet,vertex,pixel,decl,stride,streamKey,format,sampleCount) {
    const {blend,stencil:s,strip=true,depth=true}=packet;
    return a.vertex===vertex && a.pixel===pixel && a.decl===decl && a.stride===stride &&
      a.streamKey===streamKey && a.format===format && a.sampleCount===sampleCount && a.indexSize===packet.indexSize &&
      a.cull===packet.cull && a.mask===packet.mask && a.compare===packet.compare &&
      a.depthBias===packet.rasterBias?.depthBias && a.slope===packet.rasterBias?.depthBiasSlopeScale &&
      a.write===packet.write && a.clip===!!packet.clipPlanes && a.depth===depth && a.strip===strip &&
      a.alpha===!!packet.alphaTest && a.bias===!!packet.lodBias && a.cube===(packet.cubeMask??0) &&
      a.src===blend?.src && a.dst===blend?.dst && a.operation===blend?.operation && a.stencil===!!s &&
      (!s || a.fail===s.fail && a.depthFail===s.depthFail && a.pass===s.pass &&
        a.stencilCompare===s.compare && a.readMask===s.readMask && a.writeMask===s.writeMask);
  }
  const usage=GPUBufferUsage.UNIFORM|GPUBufferUsage.COPY_DST;
  const arena=batch?device.createBuffer({size:capacity,usage}):null;
  const uniforms=batch?[arena,arena]:[0,1].map(()=>device.createBuffer({size:8192,usage}));
  const staging=batch?new Uint8Array(capacity):null;
  // Last raw texture registered at each sampler position in this encoder.
  // The full used set keeps earlier bindings alive across merged passes.
  const sampled=[];
  const offsets=new Uint32Array(2);
  const alignment=device.limits?.minUniformBufferOffsetAlignment??256;
  const aligned=n=>Math.ceil(n/alignment)*alignment;
  let cursor=0,uploaded=0,enc,open;
  const used=new Set();
  // The GPU buffers are shared by all pipelines, so a per-pipeline
  // dirty flag would reuse stale values on an A -> B -> A switch.
  // In batch mode the last snapshot already lives in staging. Writes
  // only advance cursor until wrap, where both lengths are invalidated.
  const stagedWords=batch?new Uint32Array(staging.buffer,0,Math.floor(staging.byteLength/4)):null;
  const previous=batch?[stagedWords,stagedWords]:uniforms.map(()=>new Uint32Array(2048));
  const lengths=[0,0];
  const stats={draws:0,writes:0,bytes:0,avoidedBytes:0,groups:0};
  if (batch) Object.assign(stats,{submissions:0,uploads:0,uploadBytes:0});
  // Short batches can submit after just a few draws. Append the first
  // resource references without hashing. Bound the linear flush lookup
  // even for large merged passes by spilling subsequent bindings to a Set.
  const firstResources=[];
  function registerResource(resource) {
    if (firstResources.length<32) firstResources.push(resource);
    else used.add(resource);
  }
  // State bindings belong to a pass, but resources and constant ranges
  // remain live until the whole encoder is submitted.
  function endPass() {
    if (!batch || !mergePasses) return flush();
    open?.pass.end();
    open=undefined;
  }
  function clearEncoder(texture) {
    if (!batch || !mergePasses) return;
    if (texture) registerResource(texture);
    return enc??=device.createCommandEncoder();
  }
  function setMergePasses(on) {
    flush();
    mergePasses=!!on;
  }
  function flush(resource) {
    if (!enc || (resource && !firstResources.includes(resource) && !used.has(resource))) return;
    open?.pass.end();
    if (cursor!==uploaded) {
      // A previous submission can end partway through an alignment unit.
      // No subsequent uniform references the gap before its aligned offset.
      const start=aligned(uploaded);
      device.queue.writeBuffer(arena,start,staging,start,cursor-start);
      stats.uploads++;
      stats.uploadBytes+=cursor-start;
      uploaded=cursor;
    }
    beforeSubmit?.();
    device.queue.submit([enc.finish()]);
    // Reuse slot records but release both GPU references on submission.
    // Null samplers can leave holes before the first bound texture.
    for (let i=0;i<sampled.length;i++) {
      const cached=sampled[i];
      if (cached) cached.resource=cached.view=null;
    }
    while (firstResources.length) firstResources.pop();
    if (batch) stats.submissions++;
    enc=open=undefined;
    used.clear();
  }
  function uniform(row,binding,ref,bank,w,h,alphaTest,images,planes) {
    const data=row.scratch[binding];
    pack(row.views[binding],ref,bank,w,h,alphaTest,images,planes);
    const values=row.views[binding].words,last=previous[binding];
    let i=0;
    if (lengths[binding]===values.length) {
      const start=offsets[binding]>>>2;
      // Outdoor vertex constants often change at c0 or c20. A mismatch
      // proves the upload is needed. Only a full comparison permits reuse.
      if (!binding && values.length>=84) {
        while (i<4 && last[start+i]===values[i]) i++;
        if (i===4 && last[start+80]===values[80] && last[start+81]===values[81] &&
            last[start+82]===values[82] && last[start+83]===values[83]) {
          i=compareWords(last,start,values,i);
        }
      } else {
        i=compareWords(last,start,values,i);
      }
      if (i===values.length) {
        stats.avoidedBytes+=data.length;
        return;
      }
    }
    if (batch) {
      offsets[binding]=aligned(cursor);
      last.set(values,offsets[binding]>>>2);
      cursor=offsets[binding]+data.length;
    } else {
      device.queue.writeBuffer(uniforms[binding],0,data);
      last.set(values);
    }
    lengths[binding]=values.length;
    stats.writes++;
    stats.bytes+=data.length;
  }
  function view(texture,mip,single) {
    let cache=views.get(texture);
    if (!cache) { cache=new Map(); views.set(texture,cache); }
    const key=2*mip+(single?1:0);
    let result=cache.get(key);
    if (!result) {
      result=texture.createView({baseMipLevel:mip,mipLevelCount:single?1:undefined});
      cache.set(key,result);
    }
    return result;
  }
  const black=new Map();
  const cubeFaces=new WeakMap();
  function renderView(color) {
    if (color.face===undefined) return view(color.texture,color.mip,true);
    let result=cubeFaces.get(color);
    if (!result) {
      result=attachmentView(color);
      cubeFaces.set(color,result);
    }
    return result;
  }
  function cubeView(image,single) {
    if (image!==null) {
      if (!image?.layout?.cube) throw Error('invalid bound cube texture');
      let cache=views.get(image.texture);
      if (!cache) { cache=new Map(); views.set(image.texture,cache); }
      const key=2*image.lod+(single?1:0);
      let result=cache.get(key);
      if (!result) {
        result=image.texture.createView({dimension:'cube',
          baseMipLevel:image.lod,mipLevelCount:single?1:undefined});
        cache.set(key,result);
      }
      return result;
    }
    return blackView('cube');
  }
  function blackView(dimension) {
    let row=black.get(dimension);
    if (!row) {
      const layers=dimension==='cube'?6:1,size=[1,1,layers];
      const texture=device.createTexture({size,format:'rgba8unorm',
        usage:GPUTextureUsage.COPY_DST|GPUTextureUsage.TEXTURE_BINDING});
      const data=new Uint8Array(4*layers);
      for (let i=3;i<data.length;i+=4) data[i]=255;
      device.queue.writeTexture({texture},data,{bytesPerRow:4,rowsPerImage:1},size);
      row={texture,view:texture.createView({dimension})};
      black.set(dimension,row);
    }
    return row.view;
  }
  const filter=n=>n===2?'linear':'nearest';
  // Three WebGPU address modes per axis, eight filter combinations.
  // Keep the general path for other inputs so the device sees them unchanged.
  const address=x=>x==='repeat'?0:x==='clamp-to-edge'?1:x==='mirror-repeat'?2:-1;
  const modesByAddress=Array.from({length:9},()=>[]);
  function otherModes(u,v) {
    let axis=samplers.get(u);
    if (!axis) samplers.set(u,axis=new Map());
    let modes=axis.get(v);
    if (!modes) axis.set(v,modes=[]);
    return modes;
  }
  function sample({u,v,mip,min,mag}) {
    const a=address(u),b=address(v);
    const modes=a>=0 && b>=0?modesByAddress[a*3+b]:otherModes(u,v);
    // Mip disabled vs nearest is represented by the texture view. The
    // WebGPU sampler itself only distinguishes linear and nearest filters.
    const key=(min===2?1:0)|(mag===2?2:0)|(mip===2?4:0);
    return modes[key]??=device.createSampler({addressModeU:u,addressModeV:v,
      minFilter:filter(min),magFilter:filter(mag),mipmapFilter:filter(mip)});
  }
  // The pipeline fixes uniform buffers, binding numbers and layout. The
  // ordered views and samplers identify everything else. Weak keys avoid
  // pinning old textures when a material disappears. Cap live permutations
  // across all pipelines, even if the guest keeps every texture resident.
  let groups=new WeakMap(),cached=0;
  // Samplers already live for the renderer's lifetime. Keep the first one
  // directly on its view branch and allocate a second lookup only if that
  // view is sampled another way. Texture views always remain weak keys.
  function materialNode(sampler) {
    return {sampler,alternates:null,views:null,group:null};
  }
  function bindGroup(row) {
    let node=groups.get(row);
    if (!node) groups.set(row,node=materialNode(null));
    const entries=row.entries;
    for (let i=2;i<entries.length;i+=2) {
      const texture=entries[i].resource,sampler=entries[i+1].resource;
      const views=node.views??=new WeakMap();
      node=views.get(texture);
      if (!node) views.set(texture,node=materialNode(sampler));
      else if (node.sampler!==sampler) {
        const alternates=node.alternates??=new WeakMap();
        node=alternates.get(sampler);
        if (!node) alternates.set(sampler,node=materialNode(sampler));
      }
    }
    if (node.group) return node.group;
    node.group=device.createBindGroup({layout:row.layout,entries});
    stats.groups++;
    if (++cached===1024) {
      groups=new WeakMap();
      cached=0;
    }
    return node.group;
  }
  function streamSignature(streams) {
    if (!Array.isArray(streams) || streams.length>8) return;
    // Slot and aligned stride give a digit in [1,4096]. Up to four
    // 13-bit digits fit exactly in a Number. Keep longer signatures as text.
    let last=-1,key=streams.length<=4?0:'';
    for (let i=0;i<streams.length;i++) {
      const stream=streams[i];
      if (!stream) return;
      const {slot,stride,offset,vertices}=stream;
      if (!Number.isInteger(slot) || slot<=last || slot>=8 || !vertices?.buffer ||
          !Number.isInteger(stride) || stride<=0 || stride>2048 || stride%4 ||
          !Number.isSafeInteger(offset) || offset<0 || offset%4) return;
      if (typeof key==='number') key=key*8192+slot*512+stride/4;
      else key+=slot+':'+stride+',';
      last=slot;
    }
    return key;
  }
  // Capture row only on insertion. Keeping the callbacks inside
  // draw requires a closure context even on pipeline cache hits in V8.
  function finishLink(row,promise) {
    row.ready=promise.then(({pipeline,group,vertexReflection})=>{
      row.vertexReflection=vertexReflection;
      row.layout=group;
      row.scratch=[new Uint8Array(vertexReflection.uniformBytes),
        new Uint8Array(row.pixel.result.reflection.uniformBytes)];
      row.reserve=aligned(row.scratch[0].length)+row.scratch[1].length;
      if (batch && row.reserve>capacity) throw Error('constant pair exceeds upload buffer');
      row.views=row.scratch.map(packingViews);
      row.entries=uniforms.map((buffer,binding)=>({binding,resource:{buffer,size:row.scratch[binding].length}}));
      row.pipeline=pipeline;
    }).catch(error=>{row.error=String(error);});
  }
  function draw(target,translator,packet) {
    const {vs,ps,elements,constants,color,indexSize,cull,mask,compare,write,viewport,streams}=packet;
    // The host supplies only used D3D slots, in ascending order. Their
    // compact WebGPU positions match the order returned by attributeLayout.
    let streamKey;
    if (streams) {
      streamKey=streamSignature(streams);
      if (!streamKey) return {pending:'WebGPU program: invalid vertex streams'};
    }
    const stride=streams?streams[0].stride:packet.stride;
    const format=color?.texture.format??'bgra8unorm';
    const sampleCount=color?1:target.sampleCount??1;
    const {alphaTest,strip=true,blend,depth=true}=packet;
    const s=packet.stencil;
    // Cache only the most recent identity-to-ID mappings. The pixel
    // identity always belongs to the original, unspecialized shader.
    const vertex=recent && vs===lastVS?recent.fields.vertex:id(vs);
    const pixel=recent && ps===lastPS?recent.fields.pixel:id(ps);
    const decl=recent && elements===lastElements?recent.fields.decl:id(elements);
    let row=recent,slot,bucket;
    if (!row || !matches(row.fields,packet,vertex,pixel,decl,stride,streamKey,format,sampleCount)) {
      // Mix numeric fields to select a bucket. Format and flags may collide.
      slot=(vertex*31+pixel*61+decl*127+stride*19+indexSize+cull*17+mask+compare*29+
        (packet.cubeMask??0)*47+(blend?.src??0)*13+(blend?.dst??0)*37)&511;
      bucket=buckets[slot]??=[];
      row=undefined;
      for (let i=0;i<bucket.length;i++) {
        if (matches(bucket[i].fields,packet,vertex,pixel,decl,stride,streamKey,format,sampleCount)) { row=bucket[i]; break; }
      }
    }
    if (!row) {
      // Cache hits compare the live packet above. Snapshot by value only
      // on insertion, excluding the dynamic stencil reference.
      const fields={vertex,pixel,decl,stride,streamKey,
        format,sampleCount,indexSize,cull,mask,
        depthBias:packet.rasterBias?.depthBias,slope:packet.rasterBias?.depthBiasSlopeScale,
        compare,write,depth,strip,clip:!!packet.clipPlanes,
        alpha:!!alphaTest,bias:!!packet.lodBias,cube:packet.cubeMask??0,src:blend?.src,
        dst:blend?.dst,operation:blend?.operation,stencil:!!s,fail:s?.fail,depthFail:s?.depthFail,
        pass:s?.pass,stencilCompare:s?.compare,readMask:s?.readMask,writeMask:s?.writeMask};
      try { row={slot,fields,pixel:pixelVariant(translator,ps,alphaTest,packet.lodBias,packet.cubeMask,fields.clip)}; }
      catch (error) { return {pending:'WebGPU program: '+error}; }
      finishLink(row,linkStrip(device,translator,vs,row.pixel,elements,streams??[{slot:0,stride}],
        {format,sampleCount,indexSize,cull,mask,compare,write,depth,strip,blend,batch,rasterBias:packet.rasterBias,clip:fields.clip,stencil:s,exactStreams:!!streams},links));
      bucket.push(row);
      pipelines.add(row);
      if (pipelines.size>256) {
        // Global insertion order is also preserved in each bucket.
        const first=pipelines.values().next().value;
        buckets[first.slot].shift();
        pipelines.delete(first);
      }
    }
    // An insertion always makes its own row recent, including while the
    // pipeline is still linking. An older evicted row cannot remain here.
    // Publish all three identities with the selected row. A failed
    // specialization above must leave the previous mappings intact.
    recent=row;
    lastVS=vs;
    lastPS=ps;
    lastElements=elements;
    if (row.error) return {pending:'WebGPU program: '+row.error};
    if (!row.pipeline) return {pending:'io',ready:row.ready};
    const [x,y,width,height,z0,z1]=viewport;
    const rtv=color?renderView(color):target.rtv;
    const dsv=depth?target.dsv:null;
    if (open && (open.rtv!==rtv || open.dsv!==dsv)) endPass();
    // Submit before reusing any byte referenced by a previous draw. The
    // next queue write follows that submission even if the GPU is behind.
    if (batch && aligned(cursor)+row.reserve>capacity) {
      flush();
      lengths.fill(0);
      cursor=uploaded=0;
    }
    uniform(row,0,row.vertexReflection,constants.vs,width,height,undefined,undefined,packet.clipPlanes);
    uniform(row,1,row.pixel.result.reflection,constants.ps,width,height,alphaTest,packet.images);
    // The last group is the common case. Revisit the cache only if one of
    // the views (including mip range) or sampler descriptors changed.
    const entries=row.entries;
    let pos=2;
    for (const item of packet.images) {
      const {image,s,mip}=item;
      let texture;
      if (batch && image?.texture) {
        // Repeated 2D bindings can bypass both texture and mip maps. The
        // raw handle is also the hazard key. Snapshot the descriptor by
        // value because the guest can mutate its image wrapper in place.
        const slot=(pos-2)>>>1,resource=image.texture;
        const cached=sampled[slot]??={resource:null,view:null,key:0};
        if (cached.resource!==resource) {
          registerResource(resource);
          cached.resource=resource;
          cached.view=null;
        }
        if (s.type==='cube') {
          texture=cubeView(image,!mip);
        } else {
          const key=2*image.lod+(mip?0:1);
          if (!cached.view || cached.key!==key) {
            cached.view=view(resource,image.lod,!mip);
            cached.key=key;
          }
          texture=cached.view;
        }
      } else texture=s.type==='cube'?cubeView(image,!mip):
        image===null?blackView('2d'):view(image.texture,image.lod,!mip);
      const sampler=sample(item);
      // createBindGroup consumes its descriptor immediately. Reuse only
      // these two entries, replacing both references on a material change.
      const current=entries[pos],filtering=entries[pos+1];
      if (!current) {
        row.group=null;
        entries[pos]={binding:s.textureBinding,resource:texture};
        entries[pos+1]={binding:s.samplerBinding,resource:sampler};
      } else if (current.resource!==texture || filtering.resource!==sampler) {
        row.group=null;
        current.binding=s.textureBinding;
        current.resource=texture;
        filtering.binding=s.samplerBinding;
        filtering.resource=sampler;
      }
      pos+=2;
    }
    row.group??=bindGroup(row);
    if (!open) {
      enc??=device.createCommandEncoder();
      const pass=enc.beginRenderPass({
        colorAttachments:[{view:rtv,loadOp:'load',storeOp:'store'}],
        depthStencilAttachment:!depth?undefined:{view:dsv,depthLoadOp:'load',depthStoreOp:'store',
          stencilLoadOp:'load',stencilStoreOp:'store'}
      });
      // A new pass starts with the full attachment viewport and depth [0,1].
      // A bound texture level can be smaller than the back buffer, especially
      // on depthless draws. Unknown level dimensions force an explicit set.
      const extent=color??target;
      open={pass,rtv,dsv,scissor:null,pipeline:null,
        group:null,vsOffset:0,psOffset:0,reference:0,
        vertex:null,offset:-1,index:null,indexSize:0,
        x:0,y:0,width:extent.width,height:extent.height,z0:0,z1:1};
      if (color) registerResource(color.texture);
    }
    const {pass}=open;
    // Pipeline, buffers and viewport persist for the lifetime of this pass.
    // Snapshot both offsets by value. The scratch array is reused, and
    // a pipeline switch or a new pass always starts with a fresh binding.
    if (open.pipeline!==row.pipeline) {
      pass.setPipeline(row.pipeline);
      open.pipeline=row.pipeline;
      open.group=null;
    }
    // Scissor and stencil reference persist across pipeline switches.
    if (s && open.reference!==s.reference) {
      pass.setStencilReference(s.reference);
      open.reference=s.reference;
    }
    const primary=streams?streams[0]:packet;
    if (batch) {
      // The open pass already tracks its current buffers. Keep every old
      // binding until flush, even when a wrapper changes in place.
      if (open.vertex!==primary.vertices.buffer) registerResource(primary.vertices.buffer);
      if (open.index!==packet.indices.buffer) registerResource(packet.indices.buffer);
      if (open.group!==row.group || open.vsOffset!==offsets[0] || open.psOffset!==offsets[1]) {
        pass.setBindGroup(0,row.group,offsets,0,2);
        open.group=row.group;
        open.vsOffset=offsets[0];
        open.psOffset=offsets[1];
      }
    } else pass.setBindGroup(0,row.group);
    if (open.x!==x || open.y!==y || open.width!==width || open.height!==height ||
        open.z0!==z0 || open.z1!==z1) {
      pass.setViewport(x,y,width,height,z0,z1);
      open.x=x; open.y=y; open.width=width; open.height=height;
      open.z0=z0; open.z1=z1;
    }
    const rect=packet.scissor;
    if (rect || open.scissor) {
      const extent=color??target;
      if (!rect || (rect[0]===0 && rect[1]===0 && rect[2]===extent.width && rect[3]===extent.height)) {
        if (open.scissor) pass.setScissorRect(0,0,extent.width??target.width,extent.height??target.height);
        open.scissor=null;
      } else {
        // Packets can share a mutable RECT. Retain only its four values.
        const last=open.scissor;
        if (!last || last[0]!==rect[0] || last[1]!==rect[1] || last[2]!==rect[2] || last[3]!==rect[3]) {
          pass.setScissorRect(rect[0],rect[1],rect[2],rect[3]);
          const saved=open.scissor??=[];
          saved[0]=rect[0]; saved[1]=rect[1]; saved[2]=rect[2]; saved[3]=rect[3];
        }
      }
    }
    if (open.vertex!==primary.vertices.buffer || open.offset!==primary.offset) {
      pass.setVertexBuffer(0,primary.vertices.buffer,primary.offset);
      open.vertex=primary.vertices.buffer;
      open.offset=primary.offset;
    }
    if (streams && streams.length>1) {
      const extra=open.extra??=[];
      for (let i=1;i<streams.length;i++) {
        const {vertices:{buffer},offset}=streams[i];
        // Like slot zero, a bound buffer is already tracked until flush.
        // Snapshot the raw handle even when the guest mutates a wrapper.
        const bound=extra[i]??={buffer:null,offset:-1};
        if (bound.buffer!==buffer) {
          if (batch) registerResource(buffer);
        } else if (bound.offset===offset) continue;
        pass.setVertexBuffer(i,buffer,offset);
        bound.buffer=buffer;
        bound.offset=offset;
      }
    }
    if (open.index!==packet.indices.buffer || open.indexSize!==indexSize) {
      pass.setIndexBuffer(packet.indices.buffer,indexSize===2?'uint16':'uint32');
      open.index=packet.indices.buffer;
      open.indexSize=indexSize;
    }
    pass.drawIndexed(strip?packet.primitives+2:packet.primitives*3,1,packet.start,packet.base);
    if (!batch) flush();
    stats.draws++;
    return 0;
  }
  return {draw,flush,endPass,clearEncoder,setMergePasses,stats:()=>({...stats}),close(){
    flush();
    for (const row of black.values()) row.texture.destroy();
    black.clear();
    samplers.clear();
    for (const modes of modesByAddress) modes.length=0;
    for (const buffer of new Set(uniforms)) buffer.destroy();
    links.closed=true;
    links.vertices.clear();
    links.layouts.clear();
    pipelines.clear();
    recent=lastVS=lastPS=lastElements=undefined;
    buckets.fill(undefined);
    groups=new WeakMap();
  }};
}
