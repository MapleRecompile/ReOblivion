// XYZ and one UV set, optionally with normals and/or packed diffuse.
// Other cascades and programmable shaders must not fall through this path.
const invalid=0x8876086c;
const biasBits=new Uint32Array(1),biasFloat=new Float32Array(biasBits.buffer);
const unsupported=reason=>({pending:'D3D9 indexed draw: '+reason});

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

export function indexedDraw(target,buffers,textures,state,fvf,depth,color,args,program) {
  const [primitive,rawBase,min,count,start,primitives]=args,base=rawBase|0;
  if (!count || !primitives || primitives>0xfffff) return invalid;
  const colorOnly=fvf===0x142,colored=colorOnly || fvf===0x152,normalOnly=fvf===0x112,strip=primitive===5;
  if ((!strip && primitive!==4) || (program?program.elements.some(e=>e[0]!==0):
      (!colored && !normalOnly && fvf!==0x102))) return unsupported('topology or layout');
  if (!depth && !program && !color) return unsupported('attachments');
  const vertices=buffers.binding(0),indices=buffers.binding(-1);
  if (!vertices || !indices) return invalid;
  const {offset,stride,buffer:vb}=vertices,ib=indices.buffer;
  const indexSize=ib.format===101?2:4;
  if ((program?(!stride || stride%4):stride!==(colorOnly?24:colored?36:normalOnly?32:20)) || offset%4) return unsupported('stride or offset');
  if (min+count>0x100000000 || base+min<0 || offset+(base+min+count)*stride>vb.size ||
      (start+(strip?primitives+2:primitives*3))*indexSize>ib.size || vb.lock || ib.lock) return invalid;
  // WebGPU reserves the largest strip index as restart. D3D9 permits
  // it as a vertex, so exclude ranges that could reference that value.
  if (strip && min+count>=2**(indexSize*8)) return unsupported('strip restart index');
  const {render,stage,sampler,material,lights}=state.drawState();
  let blend;
  if (render.get(27)) {
    const src=render.get(19),dst=render.get(20);
    if (render.get(171)!==1 || !(src>=1 && src<=10 && dst>=1 && dst<=10))
      return unsupported(program?'programmable blend mode':'blend mode');
    blend={src,dst};
  }
  const func=render.get(25);
  if (render.get(15) && !(func>=1 && func<=8)) return unsupported('alpha compare');
  const alphaTest=render.get(15) && func!==8?{func,reference:render.get(24)&255}:null;
  if (program) {
    const zEnable=render.get(7);
    if (zEnable && !depth) return unsupported('attachments');
    let stencil;
    if (render.get(52)) {
      if (!depth || render.get(185) || [53,54,55,56].some(k=>!(render.get(k)>=1 && render.get(k)<=8)))
        return unsupported('programmable render state: stencil');
      stencil={fail:render.get(53),depthFail:render.get(54),pass:render.get(55),compare:render.get(56),
        reference:render.get(57)&255,readMask:render.get(58)&255,writeMask:render.get(59)&255};
    }
    if (![0,1].includes(zEnable) || render.get(8)!==3 || render.get(9)!==2 || !(render.get(23)>=1 && render.get(23)<=8) ||
        [28,152,175,194,195,206].some(k=>render.get(k)))
      return unsupported('programmable render state');
    const images=[];
    let lodBias=false,cubeMask=0;
    for (let s of program.ps.result.reflection.samplers) {
      const read=id=>sampler.get(64*s.index+id);
      const address=v=>[null,'repeat','mirror-repeat','clamp-to-edge'][v];
      const u=address(read(1)),v=address(read(2)),mip=read(7);
      biasBits[0]=read(8);
      const bias=biasFloat[0];
      if (!u || !v || ![1,2].includes(read(5)) || ![1,2].includes(read(6)) ||
          mip>2 || !Number.isFinite(bias) || bias< -16 || bias>15.99 || read(9) || read(11)) return unsupported('programmable sampler '+s.index);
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
      images.push({image,s,u,v,mip,mag:read(5),min:read(6),bias});
    }
    const error=vb.ensure() || ib.ensure();
    if (error) return error;
    const viewport=state.drawViewport();
    return target.drawProgrammable({...program,images,lodBias,cubeMask,alphaTest,blend,strip,vertices:vb.gpu,indices:ib.gpu,color,
      offset,stride,start,base,primitives,indexSize,viewport,
      scissor:state.drawScissor(),cull:render.get(22),compare:!zEnable && stencil?8:render.get(23),
      stencil,depth:!!zEnable || !!stencil,write:!!zEnable && !!render.get(14),
      mask:render.get(168)&(color?.opaque?7:15)});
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
    if (stage.get(11) || ![0,2].includes(stage.get(24)) || stage.get(28)!==1 || render.get(128) ||
        ![1,2,3].includes(sampler.get(1)) || ![1,2,3].includes(sampler.get(2)) ||
        ![1,2].includes(sampler.get(5)) || ![1,2].includes(sampler.get(6)) ||
        sampler.get(7)>2 || sampler.get(8) || sampler.get(9) || sampler.get(11))
      return unsupported('texture coordinates or sampler '+JSON.stringify({
        fvf,stage:[11,24,28].map(i=>stage.get(i)),wrap:render.get(128),
        sampler:[1,2,5,6,7,8,9,10,11].map(i=>sampler.get(i)),
        lighting:render.get(137),blend,primitives}));
    if (stage.get(24)===2) textureTransform=state.transform(16);
    filter={u:sampler.get(1),v:sampler.get(2),mag:sampler.get(5),min:sampler.get(6)};
    mipFilter=sampler.get(7);
    repeat=sampler.get(1)===1;
    image=textures.sample(0);
    if (image===false) return invalid;
    if (color && image.texture===color.texture) return unsupported('render target feedback');
    if (image.layout.cube) return unsupported('fixed cube texture');
    if (image.layout.format===28) return unsupported('alpha-only texture');
  } else if (stage.get(1)!==2 || stage.get(2)!==0 || stage.get(4)!==2 || stage.get(5)!==0)
    return unsupported('texture cascade');
  if (render.get(8)!==3 || render.get(9)!==2 || render.get(26) ||
      render.get(28) || render.get(52) || render.get(136)!==1 || render.get(151) ||
      render.get(152) || render.get(156) || render.get(167) ||
      render.get(175) || render.get(194) || render.get(195) || render.get(206) || render.get(7)!==1)
    return unsupported('render state');
  const cull=render.get(22),compare=render.get(23),mask=render.get(168);
  if (cull<1 || cull>3 || compare<1 || compare>8 || mask>15) return invalid;
  const diffuse=new Float32Array([1,1,1,1]),world=state.transform(256);
  let lighting;
  if ((colored || normalOnly) && render.get(137)) {
    // No normal means no directional term. Keep ambient, emission
    // and the selected material/vertex alpha independent of the world matrix.
    const normal=colorOnly?new Float32Array(12):normalMatrix(world);
    // A packed color in the declaration need not be a lighting source.
    // Ignore the specular selector while SPECULARENABLE is off.
    const fromMaterial=normalOnly || !render.get(141) ||
      (render.get(145)===0 && render.get(147)===0 && render.get(148)===0);
    if (!normal || render.get(29) ||
        (!fromMaterial && (render.get(145)!==1 || render.get(147)!==1 || render.get(148)!==0)))
      return unsupported('lit vertex colors');
    const enabled=[...lights.values()].filter(l=>l.enabled);
    // With lighting enabled but no active lights, vertex diffuse still
    // modulates global ambient and the material contributes emission.
    if (enabled.length>2 || enabled.some(l=>l.type!==3)) return unsupported('directional lighting');
    const ambient=render.get(139);
    lighting={normal,ambient:Array.from({length:3},(_,i)=>((ambient>>>(16-i*8))&255)/255),
      direct:[0,0,0],toward:[0,0,0],emissive:material.slice(12,15),normalize:!!render.get(143)};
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
  } else if (render.get(137)) {
    // A missing normal removes direct light, leaving ambient and emissive.
    const ambient=render.get(139);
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
  return target.drawIndexed({color,depth,vertices:vb.gpu,indices:ib.gpu,indexSize,base,offset,start,primitives,
    scissor:state.drawScissor(),viewport,world,view:state.transform(2),
    projection:state.transform(3),textureTransform,colored,colorOnly,normalOnly,strip,lighting,repeat,mipFilter,filter,nullStage,image,diffuse,alphaTest,blend,cull,compare,mask,write:depth && !!render.get(14)});
}
