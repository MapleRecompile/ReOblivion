// Store the original D3D DWORDs (including floats and colors) losslessly.
// Stage and sampler keys use the same 64-slot stride as the BF2 executor.
const addresses=[null,'repeat','mirror-repeat','clamp-to-edge'];
const samplerCount=16,lastSamplerKey=13;
const invalid=0x8876086c;
const masks=0xffffffff, one=0x3f800000;
export function defaults() {
  const render=new Map(),stage=new Map(),sampler=new Map();
  for (const [v,keys] of [
    [0,[15,24,26,27,28,29,34,35,36,48,52,57,128,129,130,131,132,133,134,135,139,140,
      143,147,148,151,152,156,157,159,160,163,167,170,174,175,176,180,181,183,184,185,
      194,195,198,199,200,201,202,203,204,205,206]],
    [1,[7,14,16,20,53,54,55,136,137,141,142,145,161,171,173,186,187,188,208,209]],
    [2,[9,19,146,207]],[3,[8,22,172]],[4,[23]],[8,[25,56,189]],[15,[168,190,191,192]],
    [masks,[58,59,60,162,193]],[one,[37,38,154,155,158,178,179,182]],[0x42800000,[166]]
  ]) for (const key of keys) render.set(key,v);
  for (let i=0;i<8;i++) {
    const values={1:i?1:4,2:2,3:1,4:i?1:2,5:2,6:1,7:0,8:0,9:0,10:0,
      11:i,22:0,23:0,24:0,26:1,27:1,28:1,32:0};
    for (const [id,v] of Object.entries(values)) stage.set(i*64+Number(id),v);
  }
  // Pixel samplers only. The active shader model 2 profile has no vertex samplers.
  for (let i=0;i<samplerCount;i++) for (let id=1;id<=lastSamplerKey;id++)
    sampler.set(i*64+id,[1,2,3,5,6,10].includes(id)?1:0);
  return {render,stage,sampler,material:new Float32Array(17),lights:new Map()};
}

const identity=Float32Array.of(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
const validTransform=k=>k===2 || k===3 || (k>=16 && k<=23) || (k>=256 && k<=511);

export function deviceState(com,width,height) {
  const transforms=new Map();
  const clipPlanes=new Float32Array(6*4);
  // D3DMATERIAL9 in SDK order, with immediate ownership of all 17 floats.
  const state=defaults(),{material}=state;
  // Keep the sparse map for validating keys and producing snapshots.
  // Mirror accepted render DWORDs for direct indexing in both draw paths.
  const renderWords=new Uint32Array(Math.max(...state.render.keys())+1);
  for (const [key,value] of state.render) renderWords[key]=value;
  state.renderWords=renderWords;
  // D3DSAMP keys 1..13 are contiguous on all 16 pixel samplers. Keep
  // a compact row for decoding and the original 64-stride map for
  // snapshot keys. Fixed-function draws use the first compact row.
  const samplerWords=new Uint32Array(samplerCount*16);
  const samplerFloats=new Float32Array(samplerWords.buffer);
  const samplerDefaults=state.sampler;
  for (const [key,value] of samplerDefaults) samplerWords[(key>>>6)*16+(key&63)]=value;
  state.sampler=samplerWords;
  function samplerSnapshot() {
    const snapshot=new Map();
    for (const key of samplerDefaults.keys()) snapshot.set(key,samplerWords[(key>>>6)*16+(key&63)]);
    return snapshot;
  }
  // Each submission still resolves the live texture and copies these fields.
  const drawSamplers=Array.from({length:samplerCount},()=>({
    valid:false,u:null,v:null,mag:0,min:0,mip:0,bias:0
  }));
  function drawSampler(index) {
    if (!Number.isInteger(index) || index<0 || index>=drawSamplers.length) return null;
    const slot=drawSamplers[index];
    if (slot.valid) return slot;
    const base=16*index;
    const u=addresses[samplerWords[base+1]],v=addresses[samplerWords[base+2]];
    const mag=samplerWords[base+5],min=samplerWords[base+6],mip=samplerWords[base+7];
    const bias=samplerFloats[base+8];
    if (!u || !v || mag<1 || mag>2 || min<1 || min>2 ||
        mip>2 || !Number.isFinite(bias) || bias< -16 || bias>15.99 ||
        samplerWords[base+9] || samplerWords[base+11]) return null;
    slot.u=u;
    slot.v=v;
    slot.mag=mag;
    slot.min=min;
    slot.mip=mip;
    slot.bias=bias;
    slot.valid=true;
    return slot;
  }
  // Draw packets retain the active equations even if the guest edits
  // a plane or the enable mask before the batch reaches the GPU.
  let activePlanes,activeMask;
  function drawClipPlanes() {
    const mask=renderWords[152];
    if (!mask || !renderWords[136]) return;
    if (activePlanes && mask===activeMask) return activePlanes;
    activeMask=mask;
    activePlanes=clipPlanes.slice();
    for (let i=0;i<6;i++) if (!(mask&(1<<i))) activePlanes.fill(0,4*i,4*i+4);
    return activePlanes;
  }
  const materialBytes=new Uint8Array(material.buffer);
  let viewport=[0,0,width,height,0,one],scissor=[0,0,width,height];
  // GetViewport returns the original DWORDs. Draw packets need numeric
  // depth bounds, already decoded when the guest last set the viewport.
  let minDepth=0,maxDepth=1;
  function light(index,ptr,enable,frame) {
    const current=state.lights.get(index);
    if (ptr!==undefined) {
      if (!com.span(ptr,104,frame)) return invalid;
      const type=com.get(ptr);
      if (type<1 || type>3) return invalid;
    }
    // Sparse DWORD indices are legal. Bound storage independently of the
    // active-light limit and allocate no array based on an untrusted index.
    if (!current && state.lights.size>=4096) return 0x8007000e;
    const row=current??{type:3,values:new Float32Array(25),enabled:false};
    if (ptr!==undefined) {
      row.type=com.get(ptr);
      new Uint8Array(row.values.buffer).set(new Uint8Array(com.view.buffer,com.view.byteOffset+ptr+4,100));
    } else {
      if (!current) {
        row.values.fill(1,0,3);
        row.values[17]=1; // Direction.z, following three colors and position.
      }
      row.enabled=!!enable;
    }
    if (!current) state.lights.set(index,row);
    return 0;
  }
  function matrix(slot,p,frame,multiply) {
    if (!validTransform(slot) || !com.span(p,64,frame)) return invalid;
    // Input may be unaligned and reused by the caller immediately.
    const src=new Float32Array(16);
    for (let i=0;i<16;i++) src[i]=com.view.getFloat32(p+i*4,true);
    if (multiply) {
      const previous=transforms.get(slot)??identity;
      const result=new Float32Array(16);
      // MultiplyTransform premultiplies the previous row-major matrix.
      for (let i=0;i<16;i+=4) for (let j=0;j<4;j++)
        result[i+j]=src[i]*previous[j]+src[i+1]*previous[j+4]+
          src[i+2]*previous[j+8]+src[i+3]*previous[j+12];
      transforms.set(slot,result);
    } else transforms.set(slot,src);
    return 0;
  }
  function setViewport(p,frame) {
    if (!com.span(p,24,frame)) return invalid;
    const data=Array.from({length:6},(_,i)=>com.get(p+i*4));
    const [x,y,w,h]=data;
    const min=com.view.getFloat32(p+16,true),max=com.view.getFloat32(p+20,true);
    if (w===0 || h===0 || x+w>width || y+h>height || !(0<=min && min<=max && max<=1)) return invalid;
    viewport=data;
    minDepth=min;
    maxDepth=max;
    return 0;
  }
  let changes=0,writes=0,debugMonitor=false,debugTokens=0;
  function set(map,key,value) {
    // Every supported key holds a DWORD, including zero and 0xffffffff.
    const previous=map.get(key);
    if (previous===undefined && !map.has(key)) return invalid;
    writes++;
    if (previous!==value) {
      map.set(key,value);
      if (map===state.render) renderWords[key]=value;
      changes++;
    }
    return 0;
  }
  function call(op,a,b,c,frame) {
    switch (op) {
      case 'SetSamplerState': {
        if (!Number.isInteger(a) || a<0 || a>=samplerCount || !Number.isInteger(b) || b<1 || b>lastSamplerKey) return invalid;
        const key=a*16+b;
        writes++;
        if (samplerWords[key]!==c) {
          samplerWords[key]=c;
          drawSamplers[a].valid=false;
          changes++;
        }
        return 0;
      }
      case 'SetRenderState':
        // D3DRS_DEBUGMONITORTOKEN is an event, not a pipeline property.
        if (a===165) {
          debugTokens++;
          if (b===0 || b===1) debugMonitor=b===0;
          return 0;
        }
        return set(state.render,a,b);
      case 'SetTextureStageState': return a>=8 || b>=64?invalid:set(state.stage,a*64+b,c);
      case 'SetTransform': return matrix(a,b,frame,false);
      case 'MultiplyTransform': return matrix(a,b,frame,true);
      case 'GetTransform': return invalid;
      case 'SetClipPlane':
        if (!Number.isInteger(a) || a<0 || a>=6 || !com.span(b,16,frame)) return invalid;
        activePlanes=undefined;
        for (let i=0;i<4;i++) clipPlanes[4*a+i]=com.view.getFloat32(b+4*i,true);
        return 0;
      case 'GetClipPlane': return invalid; // pure-device profile
      case 'SetLight': return light(a,b,undefined,frame);
      case 'LightEnable': return light(a,undefined,b,frame);
      case 'GetLight': case 'GetLightEnable': return invalid;
      case 'SetMaterial':
        if (!com.span(a,material.byteLength,frame)) return invalid;
        materialBytes.set(new Uint8Array(com.view.buffer,com.view.byteOffset+a,material.byteLength));
        return 0;
      case 'GetMaterial': return invalid; // pure-device profile
      case 'SetViewport': return setViewport(a,frame);
      case 'GetViewport':
        if (!com.span(a,24,frame)) return invalid;
        viewport.forEach((v,i)=>com.put(a+i*4,v));
        return 0;
      case 'SetScissorRect': {
        if (!com.span(a,16,frame)) return invalid;
        const rect=Array.from({length:4},(_,i)=>com.get(a+4*i)|0);
        if (rect[0]>rect[2] || rect[1]>rect[3]) return invalid;
        scissor=rect;
        return 0;
      }
      case 'GetScissorRect':
        if (!com.span(a,16,frame)) return invalid;
        scissor.forEach((v,i)=>com.put(a+4*i,v));
        return 0;
      // The only supported creation flags include D3DCREATE_PUREDEVICE.
      case 'GetRenderState': case 'GetTextureStageState': case 'GetSamplerState': return invalid;
    }
  }
  function resetViewport(w,h) {
    width=w;
    height=h;
    viewport=[0,0,w,h,0,one];
    minDepth=0;
    maxDepth=1;
    scissor=[0,0,w,h];
  }
  // Keep the original signed RECT for readback. WebGPU consumes an unsigned
  // origin and extent, strictly inside the attachment even for empty draws.
  function drawScissor() {
    if (!renderWords[174]) return null;
    const [x,y,w,h]=viewport,[l,t,r,b]=scissor;
    const left=Math.min(x+w,Math.max(x,l)),top=Math.min(y+h,Math.max(y,t));
    return [left,top,Math.max(0,Math.min(x+w,r)-left),Math.max(0,Math.min(y+h,b)-top)];
  }
  function clearCoverage(count,ptr,frame) {
    if (!!count!==!!ptr || (count && !com.span(ptr,16*count,frame))) return 'invalid';
    const [x,y,w,h]=drawScissor()??viewport;
    const full=w===width && h===height;
    if (!count) return !w || !h?'empty':full?'full':'partial';
    // Compare signed D3DRECTs in target coordinates. A single covering
    // rectangle permits a loadOp clear even when it extends past the viewport.
    let covered=false,touched=false;
    for (let i=0;i<count;i++,ptr+=16) {
      const left=com.get(ptr)|0,top=com.get(ptr+4)|0,right=com.get(ptr+8)|0,bottom=com.get(ptr+12)|0;
      if (left>right || top>bottom) return 'invalid';
      if (left<=x && top<=y && right>=x+w && bottom>=y+h) covered=true;
      if (Math.max(left,x)<Math.min(right,x+w) && Math.max(top,y)<Math.min(bottom,y+h)) touched=true;
    }
    return covered && full?'full':touched?'partial':'empty';
  }
  const lighting=()=>({lights:new Map([...state.lights].map(([i,l])=>[i,{...l,values:l.values.slice()}])),
    material:material.slice()});
  // Only the synchronous draw decoder reads these live tables. Nothing in
  // the submitted packet may retain them across another guest call.
  return {call,resetViewport,clearCoverage,drawScissor,lighting,drawState:()=>state,drawSampler,
    drawClipPlanes,
    drawViewport:()=>[viewport[0],viewport[1],viewport[2],viewport[3],minDepth,maxDepth],
    stats:()=>({writes,changes,debugTokens,debugMonitor,transforms:[...transforms.keys()],viewport:viewport.slice()}),
    transform:k=>(transforms.get(k)??identity).slice(),snapshot:()=>({
    ...lighting(),render:new Map(state.render),stage:new Map(state.stage),sampler:samplerSnapshot()
  })};
}
