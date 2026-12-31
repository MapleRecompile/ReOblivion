// XYZ and one UV set, optionally with normals and/or packed diffuse.
// Other cascades and programmable shaders must not fall through this path.
const blendOps=[null,'add','subtract','reverse-subtract','min','max'];
const invalid=0x8876086c;
const unsupported=reason=>({pending:'D3D9 indexed draw: '+reason});

// D3DRS_DEPTHBIAS and SLOPESCALEDEPTHBIAS are floats stored as DWORDs.
// Convert normalized D3D depth units to the nominal D24 integer grid.
// The underlying depth24plus implementation may have higher precision.
const biasBits=new Uint32Array(2),biasValues=new Float32Array(biasBits.buffer);
function rasterBias(render) {
  if (!(render[175] || render[195])) return;
  biasBits[0]=render[195];
  biasBits[1]=render[175];
  const constant=biasValues[0],slope=biasValues[1];
  if (!Number.isFinite(constant) || !Number.isFinite(slope)) return false;
  const units=Math.max(-2147483648,Math.min(2147483647,Math.round(constant*0xffffff)));
  if (units || slope) return {depthBias:units,depthBiasSlopeScale:slope};
}

// D3D's linear world rows become WGSL columns. The cofactor matrix
// divided by the determinant transforms normals, including non-uniform scale.
// WGSL mat3x3f columns each occupy 16 bytes in the uniform buffer.
export function normalMatrix(m) {
  if (m[3]!==0 || m[7]!==0 || m[11]!==0 || m[15]!==1) return null;
  const [a,b,c,,d,e,f,,g,h,i]=m;
  const A=e*i-f*h,B=f*g-d*i,C=d*h-e*g;
  const det=a*A+b*B+c*C;
  if (!det || !Number.isFinite(det)) return null;
  const n=new Float32Array([A/det,B/det,C/det,0,
    (c*h-b*i)/det,(a*i-c*g)/det,(b*g-a*h)/det,0,
    (b*f-c*e)/det,(c*d-a*f)/det,(a*e-b*d)/det,0]);
  return n.every(Number.isFinite)?n:null;
}

// Use bits 0..13 and 16..29 for D3DDECLUSAGE with indices 0 and 1.
// A wider signature then needs only one pass through the declaration.
// Other indices and short signatures use the general matcher below.
function primarySlots(elements,inputs) {
  let needed=0;
  for (let i=0;i<inputs.length;i++) {
    const {usage,usageIndex}=inputs[i];
    if ((usageIndex!==0 && usageIndex!==1) || !Number.isInteger(usage) || usage<0 || usage>13) return -1;
    needed|=1<<(usage+16*usageIndex);
  }
  let found=0,mask=0;
  for (let i=0;i<elements.length;i++) {
    const e=elements[i],usage=e[4],index=e[5];
    if ((index!==0 && index!==1) || !Number.isInteger(usage) || usage<0 || usage>13) continue;
    const bit=1<<(usage+16*index);
    if (!(needed&bit)) continue;
    const slot=e[0];
    if ((found&bit) || !Number.isInteger(slot) || slot<0 || slot>7) return 0;
    mask|=1<<slot;
    found|=bit;
  }
  return needed===found?mask:0;
}

// Only bind streams actually consumed by the vertex shader. D3D declarations
// can describe additional semantics for other programs using the same mesh.
function vertexBindings(program,buffers) {
  // The declaration and buffer providers both accept slots 0 through 7.
  // Resolve current semantics every time, then fetch unique slots in order.
  const {elements}=program,inputs=program.vs.result.reflection.inputs;
  let mask=inputs.length>=5?primarySlots(elements,inputs):-1,count=0;
  if (mask===-1) {
    mask=0;
    for (let i=0;i<inputs.length;i++) {
      const {usage,usageIndex}=inputs[i];
      let slot=-1;
      for (let j=0;j<elements.length;j++) {
        const e=elements[j];
        if (e[4]!==usage || e[5]!==usageIndex) continue;
        if (slot!==-1 || !Number.isInteger(e[0]) || e[0]<0 || e[0]>7) return;
        slot=e[0];
      }
      if (slot===-1) return;
      const bit=1<<slot;
      if (!(mask&bit)) count++;
      mask|=bit;
    }
  } else {
    for (let bits=mask;bits;bits&=bits-1) count++;
  }
  // Allocate only the used slots. Visit and clear the lowest set bit
  // each time so sparse streams still bind in ascending D3D slot order.
  const bindings=new Array(count);
  for (let i=0;mask;i++,mask&=mask-1) {
    const slot=31-Math.clz32(mask&-mask);
    bindings[i]={slot,binding:buffers.binding(slot)};
  }
  return bindings;
}

export function indexedDraw(target,buffers,textures,state,fvf,depth,color,args,program,declarations) {
  const [primitive,rawBase,min,count,start,primitives]=args,base=rawBase|0;
  if (!count || !primitives || primitives>0xfffff) return invalid;
  const colorOnly=fvf===0x142,colored=colorOnly || fvf===0x152,normalOnly=fvf===0x112,strip=primitive===5;
  if ((!strip && primitive!==4) || (!program && !colored && !normalOnly && fvf!==0x102)) {
    const elements=program?.elements??declarations?.elements();
    return unsupported('topology or layout '+JSON.stringify({
      primitive,fvf,base,min,count,start,primitives,programmable:!!program,elements,
      streams:[...new Set(elements?.map(e=>e[0])??[0])].map(i=>{
        const b=buffers.binding(i);
        return [i,b?.stride,b?.offset,b?.buffer.size,b?.buffer.format];
      })}));
  }
  if (!depth && !program && !color) return unsupported('attachments');
  let bindings;
  if (program && program.elements.some(e=>e[0]!==0)) {
    bindings=vertexBindings(program,buffers);
    if (!bindings?.length) return unsupported('ambiguous or missing vertex input');
  }
  const vertices=bindings?bindings[0].binding:buffers.binding(0),indices=buffers.binding(-1);
  if (!vertices || !indices) return invalid;
  const {offset,stride,buffer:vb}=vertices,ib=indices.buffer;
  const indexSize=ib.format===101?2:4;
  if ((program?(!stride || stride%4):stride!==(colorOnly?24:colored?36:normalOnly?32:20)) || offset%4) return unsupported('stride or offset');
  if (min+count>0x100000000 || base+min<0 || offset+(base+min+count)*stride>vb.size ||
      (start+(strip?primitives+2:primitives*3))*indexSize>ib.size || vb.lock || ib.lock) return invalid;
  if (bindings) for (let i=1;i<bindings.length;i++) {
    const b=bindings[i].binding;
    if (!b || b.buffer.lock) return invalid;
    if (!b.stride || b.stride%4 || b.offset%4) return unsupported('stride or offset');
    if (b.offset+(base+min+count)*b.stride>b.buffer.size) return invalid;
  }
  // WebGPU reserves the largest strip index as restart. D3D9 permits
  // it as a vertex, so exclude ranges that could reference that value.
  if (strip && min+count>=2**(indexSize*8)) return unsupported('strip restart index');
  const {renderWords:render,stage,sampler,material,lights}=state.drawState();
  let blend;
  if (render[27]) {
    const src=render[19],dst=render[20];
    const op=render[171];
    if (!(src>=1 && src<=(program?11:10) && dst>=1 && dst<=10) ||
        (op!==1 && !(program && blendOps[op])))
      return unsupported(program?'programmable blend mode':'blend mode');
    // MIN/MAX ignore both D3D factors. WebGPU requires ONE for both.
    blend=op>=4?{src:2,dst:2}:{src,dst};
    if (op!==1) blend.operation=blendOps[op];
  }
  const func=render[25];
  if (render[15] && !(func>=1 && func<=8)) return unsupported('alpha compare');
  const alphaTest=render[15] && func!==8?{func,reference:render[24]&255}:null;
  if (program) {
    // TES4 leaves ZENABLE set for its R32F shadow map after character
    // creation. Without a bound depth surface only color is written.
    const zEnable=!depth && color?.format===114 && render[7]===1?0:render[7];
    if (zEnable && !depth) return unsupported('attachments');
    let stencil;
    if (render[52]) {
      if (!depth || render[185] || [53,54,55,56].some(k=>!(render[k]>=1 && render[k]<=8)))
        return unsupported('programmable render state: stencil');
      stencil={fail:render[53],depthFail:render[54],pass:render[55],compare:render[56],
        reference:render[57]&255,readMask:render[58]&255,writeMask:render[59]&255};
    }
    if ((zEnable!==0 && zEnable!==1) || render[8]!==3 || render[9]!==2 || !(render[23]>=1 && render[23]<=8) ||
        render[28] || (render[152]&~63) || render[194] || render[206])
      return unsupported('programmable render state');
    const bias=rasterBias(render);
    if (bias===false) return unsupported('programmable render state: depth bias');
    const samplers=program.ps.result.reflection.samplers,images=new Array(samplers.length);
    let lodBias=false,cubeMask=0;
    for (let i=0;i<samplers.length;i++) {
      let s=samplers[i];
      const decoded=state.drawSampler(s.index);
      if (!decoded) return unsupported('programmable sampler '+s.index);
      const {u,v,mip,mag,min,bias}=decoded;
      const image=textures.sample(s.index);
      // D9WG can rebuild sampling expressions from the prepared shader.
      // Specialize only the current draw. The next one can rebind a 2D view.
      if (s.type==='2d' && !s.depth && image?.layout?.cube && s.index>=0 && s.index<16) {
        cubeMask|=1<<s.index;
        s={...s,type:'cube'};
      }
      // A null binding is distinct from a busy or invalid resource (false).
      // Never treat an incompatible 2D binding as an empty cube.
      if (s.type==='cube') {
        if (image!==null && (!image?.layout?.cube || (color && image.texture===color.texture))) {
          const reason=!image?'unavailable':!image.layout.cube?'2D '+image.layout.width+'x'+image.layout.height+' format '+image.layout.format:'feedback face '+color.face;
          return unsupported('bound cube sampler '+s.index+' '+reason);
        }
      } else if (image!==null || s.type!=='2d') {
        if (!image || image.layout.cube || image.layout.format===28 || (color && image.texture===color.texture)) {
          const reason=!image?'unavailable':image.layout.cube?'cube':image.layout.format===28?'A8':'feedback';
          return unsupported('programmable texture '+s.index+' '+reason);
        }
      }
      if (bias) lodBias=true;
      images[i]={image,s,u,v,mip,mag,min,bias};
    }
    const error=vb.ensure() || ib.ensure();
    if (error) return error;
    let streams;
    if (bindings) {
      // Validation is complete. Replace the private bindings in place so
      // the packet owns the array and contains only GPU stream descriptors.
      streams=bindings;
      for (let i=0;i<streams.length;i++) {
        const {slot,binding}=streams[i];
        if (binding.buffer!==vb) {
          const error=binding.buffer.ensure();
          if (error) return error;
        }
        streams[i]={slot,stride:binding.stride,offset:binding.offset,vertices:binding.buffer.gpu};
      }
    }
    const viewport=state.drawViewport();
    const {vs,ps,elements,constants}=program;
    return target.drawProgrammable({vs,ps,elements,constants,images,lodBias,cubeMask,alphaTest,blend,strip,streams,vertices:vb.gpu,indices:ib.gpu,color,
      offset,stride,start,base,primitives,indexSize,viewport,clipPlanes:render[152]?state.drawClipPlanes():undefined,
      scissor:state.drawScissor(),cull:render[22],compare:!zEnable && stencil?8:render[23],
      stencil,rasterBias:zEnable?bias:undefined,depth:!!zEnable || !!stencil,write:!!zEnable && !!render[14],
      mask:render[168]&(color?.opaque?7:15)});
  }
  // D3DTA_TEXTURE as COLORARG1 with a null texture stops the cascade.
  // Do not validate unused samplers or replace a locked texture with diffuse.
  const nullStage=stage.get(2)===2 && !textures.bound(0);
  if (!nullStage && stage.get(65)!==1) return unsupported('texture cascade');
  let image,textureTransform,repeat=false,mipFilter=0,filter;
  if (nullStage) {
    image=null;
  } else if (stage.get(1)===4 && stage.get(2)===2 && stage.get(3)===0 &&
      stage.get(4)===4 && stage.get(5)===2 && stage.get(6)===0) {
    if (stage.get(11) || ![0,2].includes(stage.get(24)) || stage.get(28)!==1 || render[128] ||
        ![1,2,3].includes(sampler[1]) || ![1,2,3].includes(sampler[2]) ||
        ![1,2].includes(sampler[5]) || ![1,2].includes(sampler[6]) ||
        sampler[7]>2 || sampler[8] || sampler[9] || sampler[11])
      return unsupported('texture coordinates or sampler '+JSON.stringify({
        fvf,stage:[11,24,28].map(i=>stage.get(i)),wrap:render[128],
        sampler:[1,2,5,6,7,8,9,10,11].map(i=>sampler[i]),
        lighting:render[137],blend,primitives}));
    if (stage.get(24)===2) textureTransform=state.transform(16);
    filter={u:sampler[1],v:sampler[2],mag:sampler[5],min:sampler[6]};
    mipFilter=sampler[7];
    repeat=sampler[1]===1;
    image=textures.sample(0);
    if (image===false) return invalid;
    if (color && image.texture===color.texture) return unsupported('render target feedback');
    if (image.layout.cube) return unsupported('fixed cube texture');
    if (image.layout.format===28) return unsupported('alpha-only texture');
  } else if (stage.get(1)!==2 || stage.get(2)!==0 || stage.get(4)!==2 || stage.get(5)!==0)
    return unsupported('texture cascade');
  if (render[8]!==3 || render[9]!==2 || render[26] ||
      render[28] || render[52] || render[136]!==1 || render[151] ||
      render[152] || render[156] || render[167] ||
      render[194] || render[206] || (render[7]!==0 && render[7]!==1))
    return unsupported('render state');
  // A bound surface does not imply depth testing. ZENABLE also gates writes.
  depth=depth && render[7]===1;
  const bias=rasterBias(render);
  if (bias===false) return unsupported('render state: depth bias');
  const cull=render[22],compare=render[23],mask=render[168];
  if (cull<1 || cull>3 || compare<1 || compare>8 || mask>15) return invalid;
  const diffuse=new Float32Array([1,1,1,1]),world=state.transform(256);
  let lighting;
  if ((colored || normalOnly) && render[137]) {
    // No normal means no directional term. Keep ambient, emission
    // and the selected material/vertex alpha independent of the world matrix.
    const normal=colorOnly?new Float32Array(12):normalMatrix(world);
    // A packed color in the declaration need not be a lighting source.
    // Ignore the specular selector while SPECULARENABLE is off.
    const fromMaterial=normalOnly || !render[141] ||
      (render[145]===0 && render[147]===0 && render[148]===0);
    if (!normal || render[29] ||
        (!fromMaterial && (render[145]!==1 || render[147]!==1 || render[148]!==0)))
      return unsupported('lit vertex colors');
    const enabled=[...lights.values()].filter(l=>l.enabled);
    // With lighting enabled but no active lights, vertex diffuse still
    // modulates global ambient and the material contributes emission.
    if (enabled.length>2 || enabled.some(l=>l.type!==3)) return unsupported('directional lighting');
    const ambient=render[139];
    lighting={normal,ambient:Array.from({length:3},(_,i)=>((ambient>>>(16-i*8))&255)/255),
      direct:[0,0,0],toward:[0,0,0],emissive:material.slice(12,15),normalize:!!render[143]};
    for (const [index,{values}] of enabled.entries()) {
      const direction=values.slice(15,18),length=Math.hypot(...direction);
      if (!length || !Number.isFinite(length)) return invalid;
      const light=index===0?lighting:(lighting.second={});
      light.toward=direction.map(x=>-x/length);
      light.direct=values.slice(0,3);
      for (let i=0;i<3;i++) {
        lighting.ambient[i]+=values[8+i];
        if (fromMaterial) light.direct[i]*=material[i];
      }
    }
    if (fromMaterial) {
      if (colored) lighting.material=true;
      diffuse[3]=material[3];
      for (let i=0;i<3;i++) lighting.ambient[i]*=material[4+i];
    }
  } else if (render[137]) {
    // A missing normal removes direct light, leaving ambient and emissive.
    const ambient=render[139];
    for (let i=0;i<3;i++) {
      let total=((ambient>>>(16-i*8))&255)/255;
      for (const light of lights.values()) {
        if (!light.enabled) continue;
        if (light.type!==3) return unsupported('non-directional light');
        total+=light.values[8+i];
      }
      diffuse[i]=Math.max(0,Math.min(1,material[12+i]+total*material[4+i]));
    }
    diffuse[3]=Math.max(0,Math.min(1,material[3]));
  }
  if (!target.drawIndexed) return unsupported('missing backend');
  const error=vb.ensure() || ib.ensure();
  if (error) return error;
  const viewport=state.drawViewport();
  return target.drawIndexed({color,depth,rasterBias:depth?bias:undefined,vertices:vb.gpu,indices:ib.gpu,indexSize,base,offset,start,primitives,
    scissor:state.drawScissor(),viewport,world,view:state.transform(2),
    projection:state.transform(3),textureTransform,colored,colorOnly,normalOnly,strip,lighting,repeat,mipFilter,filter,nullStage,image,diffuse,alphaTest,blend,cull,compare,mask,write:depth && !!render[14]});
}
