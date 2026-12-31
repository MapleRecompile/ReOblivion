import {dropMarker} from './prison_lists.mjs';
import {prisonCasters} from './prison_casters.mjs';
import {prisonFaces} from './prison_faces.mjs';
import {prisonSkin} from './prison_skin.mjs';

// TES4 1.0.228 exterior CELL records with XCLC under WRLD 0x2c107..0x2c10f,
// plus the seven named ICWaterfront cells in Tamriel. Exclude persistent
// cells and the alternate quest worlds. Adjacent IDs can be unrelated.
const cityCells=new Set([0x2c110,0x2c12c,0x2c6b6,0x2fa9b,0x34e5d,0x35423,0x47c81,0x70abe]);
const cityRanges=[
  0x5f4b,0x5f4e,0x5f6b,0x5f6d,0x14972,0x1497a,0x177f6,0x177fe,0x1bcf3,0x1bdef,
  0x1bfe0,0x1c01f,0x1c299,0x1c2bd,0x2c112,0x2c114,0x2c11c,0x2c11d,0x2c120,0x2c122,
  0x2c128,0x2c129,0x2c130,0x2c133,0x2c135,0x2c136,0x2c138,0x2c13a,0x2c13c,0x2c142,
  0x2c144,0x2c14a,0x2c14c,0x2c15b,0x2c6b3,0x2c6b4,0x3004a,0x3004b,0x38f41,0x38f44,
  0x53841,0x53843,0x5422e,0x5422f,0x67380,0x6738d,0x67391,0x67392,0x67394,0x67395,
  0x673b2,0x673bc,0x673bf,0x673cd,0xca4f6,0xca4f9,0xca4fb,0xca504,0xca506,0xca50b,
  0xca50d,0xca511,0xca514,0xca51b,0xca51d,0xca523,0xca525,0xca528,0xca52a,0xca52e,
  0xca536,0xca546,0x165f2a,0x165f30
];
for (let i=0;i<cityRanges.length;i+=2)
  for (let id=cityRanges[i];id<=cityRanges[i+1];id++) cityCells.add(id);

export function isCityCell(id) { return cityCells.has(id); }

// Opening cell, Merchants Inn and Imperial City, TES4 1.0.228. A mesh can appear
// in multiple passes with a different list of lights in each one.
// [light slots, vertex constant bytes, pixel constant bytes]. The
// 4096-byte vertex bank contains a skinned mesh's bone palette.
// The escort fight can draw nearly 3,000 packets per frame. Each
// combination of mesh, pass and ordered lights needs its own record.
const meshLimit=8192;
const facePasses=new Set([260,263,266,294,374,375,399,401]);
const directSkinPasses=new Set([101,105,125,127,152,154,178,204]);
const splitPasses=new Set([8,101,105,125,127,139,141,152,154,165,167,178,204,236,263,266,287,294,375,401]);
const outdoor=new Map([
  [322,[1,432,288]],
  [139,[1,4096,128]], [141,[1,4096,128]], [165,[2,4096,128]], [167,[2,4096,128]], [287,[1,4096,128]],
  [73,[1,544,48]], [132,[1,544,128]], [134,[1,544,128]], [136,[1,544,128]],
  [159,[2,544,128]], [161,[2,544,128]], [185,[1,544,128]], [189,[1,544,128]],
  [284,[1,544,128]], [286,[1,544,128]], [367,[1,544,80]], [366,[1,224,80]], [72,[1,224,48]]
]);
const layouts=new Map([
  [6,[1,272,16]], [7,[1,272,16]], [8,[1,4096,16]],
  [96,[3,304,80]], [98,[3,416,80]], [100,[3,416,80]],
  [101,[3,4096,80]], [103,[3,4096,112]], [105,[3,4096,80]], [118,[1,400,128]],
  [125,[1,4096,128]], [127,[1,4096,128]], [146,[2,400,128]], [152,[2,4096,128]],
  [154,[2,4096,128]], [172,[1,416,128]], [178,[1,4096,128]],
  [198,[2,416,128]], [202,[2,416,128]], [204,[2,4096,128]], [232,[2,288,64]],
  [234,[2,416,64]], [235,[2,4096,64]], [236,[2,4096,64]],
  [260,[0,64,16]], [261,[0,64,16]], [263,[0,4096,16]],
  [264,[0,80,16]], [266,[0,4096,16]], [269,[0,416,128]],
  [291,[1,416,128]], [293,[1,416,128]], [294,[1,4096,128]],
  [374,[1,384,112]], [375,[1,4096,112]], [399,[0,400,16]], [401,[0,4096,16]]
]);

export function prisonDraws({get,valid,mem,rt,snapshot,track,retain,draw}) {
  const meshes=new Map(),worlds=[],poses=new Map(),buckets=new Uint32Array(512);
  const skin=prisonSkin({get,valid,mem});
  const casters=prisonCasters({get,valid,mem,skin,retain,draw});
  let extraLights=0,skinHits=0,skinShadows=0,maskedShadows=0;
  const skinLights=new Map(),skinMaps=new Map(),model=new Float32Array(13);
  const faces=prisonFaces({get,valid,mem,retain});
  let faceLights=0;
  const streams=new Map();
  const uploads=new Map();
  let streamHits=0,recycled=0,partitions=0;
  // The fixed-function shader drops two references to the same pass
  // (0x6df840). Before its first callback the destructor returns one
  // state node and its list to two large free arrays (0x6d7c60).
  // Match the duplicate check in 0x714c20 without interpreting its
  // per-element loop. Finish only the single pooled stage case below.
  function recycle(shader) {
    if (!valid(shader,0x50) || get(shader)!==0xa37430 || get(shader+0x38)!==1 ||
        !(get(0xae6f20)&1) || get(0xae6f1c)) return;
    const pass=get(shader+0x3c),slots=get(shader+0x44);
    if (!valid(pass,100) || get(pass)!==0xa3607c || get(pass+96)!==2 ||
        !valid(slots,4) || get(slots)!==pass || get(shader+0x48)>>>16!==1 ||
        !rt.guest[pass+0x5d] || get(pass+52) || get(pass+68) || get(pass+72) || get(pass+88)) return;
    const list=get(pass+48);
    if (!valid(list,20) || !rt.guest[list] || get(list+4) || get(list+8) || get(list+12)!==1) return;
    const node=get(list+16),nodes=get(0xae714c),lists=get(0xae7148);
    if (!valid(node,12) || get(node+8) || nodes===lists ||
        !space(nodes,node) || !space(lists,list)) return;
    mem[get(nodes)/4+mem[nodes/4+2]++]=node;
    mem[list/4+3]=mem[list/4+4]=0;
    mem[get(lists)/4+mem[lists/4+2]++]=list;
    mem[pass/4+12]=0;
    recycled++;
    return releaseStage(shader,slots,pass,nodes,lists);
  }
  // 0x6c4d80 -> 0x6c4800 -> 0x6d7390. Only one stage, no heap
  // allocations to release, no final texture reference, no callbacks.
  // Check both remaining free arrays before committing either return.
  function releaseStage(shader,slots,pass,nodes,lists) {
    const table=get(pass+36);
    if (get(pass+32)!==0xa36078 || get(pass+40)>>>16!==1 || (get(pass+44)&65535)!==1 ||
        !valid(table,4) || (get(shader+76)&65535)!==1 ||
        get(pass+56) || get(pass+60) || get(pass+64) || get(pass+76) || get(pass+80) || get(pass+84)) return false;
    const stage=get(table),stages=get(0xae70fc),passes=get(0xae69dc);
    if (!valid(stage,96) || !rt.guest[stage+91] || get(stage+92)!==1 || get(stage+20) ||
        stages===passes || stages===nodes || stages===lists || passes===nodes || passes===lists ||
        !space(stages,stage) || !space(passes,pass)) return false;
    const desc=get(stage+12),texture=get(stage+4);
    if (!valid(desc,184) || (texture && (get(0x9eb07c)!==0xc001a0 || !valid(texture,8) ||
        get(texture+4)<=1 || get(texture+4)>0x7fffffff))) return false;
    const bytes=rt.guest;
    mem[shader/4+19]&=0xffff0000;
    mem[slots/4]=mem[pass/4+24]=mem[stage/4+23]=0;
    // Same aligned decrement as the scalar InterlockedDecrement
    // provider. Guest threads share a single Worker and cannot race it.
    if (texture) mem[texture/4+1]--;
    bytes.fill(0,desc+44,desc+52);
    bytes.fill(0,desc+92,desc+100);
    bytes.fill(0,desc+128,desc+133);
    bytes.fill(0,desc+164,desc+169);
    bytes.fill(0,desc+176,desc+181);
    mem[desc/4+1]=mem[desc/4+13]=mem[desc/4+25]=mem[desc/4+34]=mem[desc/4+43]=0;
    mem[stage/4]=mem[stage/4+1]=mem[stage/4+2]=mem[stage/4+4]=bytes[stage+90]=0;
    mem[get(stages)/4+mem[stages/4+2]++]=stage;
    mem[table/4]=0;
    mem[pass/4+10]&=65535;
    mem[pass/4+11]&=0xffff0000;
    mem[pass/4+5]=mem[pass/4+6]=mem[pass/4+7]=bytes[pass+92]=0;
    mem[get(passes)/4+mem[passes/4+2]++]=pass;
    mem[shader/4+13]=mem[shader/4+14]=mem[shader/4+15]=0;
    return true;
  }
  function space(pool,value) {
    if (!valid(pool,12)) return false;
    const start=get(pool),capacity=get(pool+4),size=get(pool+8);
    if (size>=capacity || capacity>4096 || !valid(start,capacity*4)) return false;
    return !mem.subarray(start/4,start/4+size).includes(value);
  }
  let used=0,frame=0,color,created=0,hits=0,batched=0;
  // In this renderer world space is relative to the camera. Keep the
  // intermediate single-precision stores of the two D3DX matrix products.
  const floats=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const eye=0xb52450/4,round=Math.fround;
  const shadows=new Map(),colors=new Map(),scratch=new Float32Array(16);
  function project(w,out,relative=false,reflection=false) {
    const origin=reflection?0xae8004/4:eye;
    const m=(get(0xae8000)+0x980)/4;
    if (floats[m+27]!==1 || floats[m+31]!==0 || floats[m+24]!==0 || floats[m+25]!==0 ||
        floats[m+17] || floats[m+19] || floats[m+20] || (!reflection && (floats[m+18] || floats[m+22])) ||
        floats[m+23] || floats[m+28] || floats[m+29] || floats[m+3] || floats[m+7] ||
        floats[m+11] || floats[m+15]!==1) return false;
    for (let i=0;i<4;i++) {
      const x=i===3?(relative?w[9]:round(w[9]-floats[origin])):round(w[i]*w[12]);
      const y=i===3?(relative?w[10]:round(w[10]-floats[origin+1])):round(w[i+3]*w[12]);
      const z=i===3?(relative?w[11]:round(w[11]-floats[origin+2])):round(w[i+6]*w[12]);
      const a=round(x*floats[m]+y*floats[m+4]+z*floats[m+8]+(i===3?floats[m+12]:0));
      const b=round(x*floats[m+1]+y*floats[m+5]+z*floats[m+9]+(i===3?floats[m+13]:0));
      const c=round(x*floats[m+2]+y*floats[m+6]+z*floats[m+10]+(i===3?floats[m+14]:0));
      out[i]=a*floats[m+16];
      out[i+4]=b*floats[m+21];
      out[i+8]=(reflection?a*floats[m+18]+b*floats[m+22]:0)+c*floats[m+26]+(i===3?floats[m+30]:0);
      out[i+12]=c;
    }
    return true;
  }
  // 0x7305c0 stores the reciprocal, rotated translation and scaled
  // translation separately. 0x87194d scales the transposed basis before
  // applying it to either the camera or a point light.
  function local(w,at,out,dst) {
    const scale=round(1/w[12]);
    for (let i=0;i<3;i++) {
      const a=w[i],b=w[i+3],c=w[i+6];
      const translation=round(i?c*w[11]+a*w[9]+b*w[10]:c*w[11]+b*w[10]+a*w[9]);
      out[dst+i]=round(a*scale)*floats[at]+round(b*scale)*floats[at+1]+
        round(c*scale)*floats[at+2]-round(translation*scale);
    }
  }
  function sunlight(w,out,at,dir) {
    // 0x871a60 transforms the negated world direction, stores the
    // single-precision result, then calls D3DXVec3Normalize.
    const inv=round(1/w[12]),a=dir?dir[0]:floats[0xb523a0/4],b=dir?dir[1]:floats[0xb523a4/4],c=dir?dir[2]:floats[0xb523a8/4];
    const x=round(a*round(w[0]*inv)+b*round(w[3]*inv)+c*round(w[6]*inv));
    const y=round(a*round(w[1]*inv)+b*round(w[4]*inv)+c*round(w[7]*inv));
    const z=round(a*round(w[2]*inv)+b*round(w[5]*inv)+c*round(w[8]*inv));
    const scale=-1/Math.sqrt(x*x+y*y+z*z);
    if (!Number.isFinite(scale)) return false;
    out[at]=x*scale;out[at+1]=y*scale;out[at+2]=z*scale;
    if (dir) {
      // Pass 322 normalizes the stored float vector again. Folding this
      // into the first normalization changes low bits in pixel c10.
      const a=out[at],b=out[at+1],c=out[at+2],k=1/Math.sqrt(a*a+b*b+c*c);
      if (!Number.isFinite(k)) return false;
      out[at]=a*k;out[at+1]=b*k;out[at+2]=c*k;
    }
    return true;
  }
  function sun(w,out,at) {
    const inv=round(1/w[12]),x=round(w[0]*inv),y=round(w[1]*inv),z=round(w[2]*inv);
    const scale=-1/Math.sqrt(x*x+y*y+z*z);
    if (!Number.isFinite(scale)) return false;
    out[at]=x*scale;out[at+1]=y*scale;out[at+2]=z*scale;
    return true;
  }
  function matches(values,at,n) {
    for (let i=0;i<n;i++) if (scratch[i]!==values[at+i]) return false;
    return true;
  }
  // 0x8713b0 still transforms the second position when the pass only
  // has one light. Its color is black, but c17 remains a shader input.
  // Read the live world position, never the previous mesh's local c17.
  const secondPoint=0xb52330/4;
  function emptyLight(row) {
    const w=row.group.transform;
    if (!row.project || row.scale!==w[12] || row.values[71]!==round(round(0.001)/w[12])) return false;
    const ps=row.packet.constants.ps.F;
    const rgba=new Float32Array(ps.buffer,ps.byteOffset+48,4);
    if (rgba[0]!==0 || rgba[1]!==0 || rgba[2]!==0 || rgba[3]!==1) return false;
    local(w,secondPoint,scratch,0);
    return matches(row.values,68,3);
  }
  function lightPoint(light) {
    const node=get(light+0x100);
    return valid(node,0x180)?(node+0x170)/4:0;
  }
  // 0x871dc3 adds back the camera origin after storing the relative
  // translation. Multiply by the shadow light's matrix, then transpose.
  function shadowMatrix(w,id,out,at,relative=false) {
    if (!(w[12]>0) || !Number.isFinite(w[12]) || !valid(id,0x104) || rt.guest[id+0xf5]) return false;
    const m=id/4+4,origin=0xae8004/4;
    for (let i=0;i<4;i++) {
      const x=i===3?round((relative?w[9]:round(w[9]-floats[origin]))+floats[origin]):round(w[i]*w[12]);
      const y=i===3?round((relative?w[10]:round(w[10]-floats[origin+1]))+floats[origin+1]):round(w[i+3]*w[12]);
      const z=i===3?round((relative?w[11]:round(w[11]-floats[origin+2]))+floats[origin+2]):round(w[i+6]*w[12]);
      for (let j=0;j<4;j++) {
        const k=m+j;
        out[at+i+4*j]=x*floats[k]+y*floats[k+4]+z*floats[k+8]+(i===3?floats[k+12]:0);
      }
    }
    return true;
  }
  // 0x87141f multiplies the already rounded object-space position
  // by the mesh scale for shadow passes. The radius stays in world units.
  function shadowPoint(w,point,out,at) {
    local(w,point,out,at);
    for (let i=at;i<at+3;i++) out[i]*=w[12];
  }
  function skinShadow(row,id,out,verify) {
    const point=lightPoint(id);
    if (!point || !skin.transform(row,model) || !shadowMatrix(model,id,out,verify?0:32,true) ||
        (verify && !matches(row.values,32,16))) return false;
    return skin.light(model,point,out,verify?0:64) && (!verify || matches(row.values,64,3));
  }
  let city=false;
  const pointColors=new Map();
  const live=new Map(); // First uncached draw supplies the current pass constants.
  function activeCell(table) {
    city=false;
    const list=get(0xabee6c),player=get(0xad51d4);
    // HUD must be open, with no message, tutorial, loading or character menu.
    if (!valid(list,176) || rt.view.getUint16(0xabee72,true)<44 || !valid(player,68) ||
        !get(list+12) || get(list) || get(list+140) || get(list+40) ||
        get(list+64) || get(list+68) || get(list+172) ||
        get(0xab3104)!==1024 || get(0xab3108)!==768 || rt.guest[0xad94e4]!==1 ||
        get(get(0xae8000))!==table) return 0;
    const cell=get(player+64);
    const id=valid(cell,16)?get(cell+12):0;
    city=isCityCell(id);
    if (id===0x1fbb9) return id;
    // COC sets the inn cell before the loading screen (1007) closes.
    return (id===0x2c171 || city) && !get(list+24)?id:0;
  }
  function clear() {
    meshes.clear();buckets.fill(0);worlds.length=0;poses.clear();created=frame=used=0;
    casters.reset();
    live.clear();pointColors.clear();streams.clear();
    uploads.clear();
    skinLights.clear();skinMaps.clear();shadows.clear();colors.clear();color=undefined;
  }
  // Long-lived textures also hold reverse links for invalidation. Drop
  // both partitions' links on eviction or before learning a new packet.
  function untrack(row) {
    for (const set of row.bindings) set.delete(row);
    row.bindings.length=0;
  }
  function trim() {
    for (const [obj,entries] of meshes) {
      let keep=0;
      for (const row of entries) {
        if (frame-row.frame<8) entries[keep++]=row;
        else {
          untrack(row);
          created--;
        }
      }
      entries.length=keep;
      if (!keep) meshes.delete(obj);
    }
  }
  function present() {
    if (created>=meshLimit*3/4 && !(frame%16)) trim();
    frame++;
    casters.reset();
    live.clear();pointColors.clear();streams.clear();
    uploads.clear();
    skinLights.clear();skinMaps.clear();shadows.clear();colors.clear();color=undefined;
    poses.clear();buckets.fill(0);used=0;
  }
  function groupFor(obj,previous) {
    const start=(obj+0x14c)>>>2;
    if (previous?.frame===frame) {
      let j=0;
      while (j<13 && previous.world[j]===mem[start+j]) j++;
      if (j===13) return previous;
    }
    // Translation and two rotation entries select candidates only.
    // The entire transform must still match bit for bit this frame.
    const key=mem[start]^mem[start+5]^mem[start+9]^mem[start+10]^mem[start+11];
    const slot=Math.imul(key,0x9e3779b1)>>>23;
    outer:for (let i=buckets[slot];i;i=worlds[i-1].next) {
      const g=worlds[i-1];
      for (let j=0;j<13;j++) if (g.world[j]!==mem[start+j]) continue outer;
      return g;
    }
    const g=worlds[used++]??={world:new Uint32Array(13),lights:new Map()};
    g.next=buckets[slot];
    buckets[slot]=used;
    g.frame=frame;
    g.transform??=new Float32Array(g.world.buffer);
    for (let j=0;j<13;j++) g.world[j]=mem[start+j];
    g.skinSource=g.matrix=g.eye=g.sun=undefined;
    g.shadows?.clear();
    g.lights.clear();
    return g;
  }
  // The two loops in 0x85bdf0 pass EDI as both the list index and
  // the first argument. An empty list only looks up shader 1, which
  // can initialize it lazily. Leave the last call to the guest.
  function skipEmpty(cpu) {
    const sp=cpu[4],parent=cpu[1],first=cpu[7];
    if (!valid(sp,12) || !valid(parent,0x1b40) || cpu[6]!==parent || get(parent)!==0xa585e0 ||
        get(sp+4)!==first || get(sp+8) || !valid(get(0xb4f1b4),8)) return;
    const stop=get(sp)===0x85c40f && first>=4?379:get(sp)===0x85c48d && first>=379?407:0;
    let pass=first;
    while (pass+1<stop && get(parent+0x104+16*pass)===0) pass++;
    if (pass!==first) mem[sp/4+1]=cpu[7]=pass;
  }
  // 0x856300 appends a render item using the same pool that extend()
  // returns nodes to. Only bypass the uncontended, non-growing case.
  function enqueue(list,item) {
    const node=get(0xad7ef0),tail=get(list+8),count=get(list+12);
    if (!valid(node,12) || node===tail || node===get(node) || (get(node) && !valid(get(node),12)) ||
        get(list)!==0xa58594 || count>=1024 ||
        (count ? !valid(tail,12) || get(tail) || !valid(get(list+4),12) : tail || get(list+4))) return 0;
    mem[0xad7ef0/4]=get(node);
    mem[node/4]=0;
    mem[node/4+1]=tail;
    mem[node/4+2]=item;
    mem[tail?tail/4:list/4+1]=node;
    mem[list/4+2]=node;
    mem[list/4+3]=count+1;
    return node;
  }
  function append(cpu) {
    const sp=cpu[4],list=cpu[1],parent=cpu[3],base=sp+16;
    if (!valid(sp,16+0x38) || get(sp)!==0x856308 || get(sp+8)!==0x85d806 ||
        get(sp+12)!==base+0x18 || cpu[6]!==list || !valid(parent,0x1b40) ||
        get(parent)!==0xa585e0 || get(0xad7f08) || get(0xad7f7c) || get(0xad7f04)!==0xffffffff) return;
    const item=get(base+0x18);
    if (!valid(item,16) || (get(item+4)&65535)>=407 || list!==parent+248+16*(get(item+4)&65535) || !valid(list,16)) return;
    const node=enqueue(list,item);
    if (!node) return;
    cpu[0]=node;
    cpu[6]=get(sp+4);
    cpu[4]=base;
    cpu[8]=0x85d806;
    // 0x85d359 walks the material's own list. Follow only the ordinary
    // opaque branch to 0x85d777. Fog (399/401) needs a distance test.
    const alpha=get(base+0x34);
    if (!rt.guest[parent+0x1b38] || rt.guest[base+0x13] || rt.guest[0xb4f535] ||
        (alpha && (!valid(alpha,0x104) || (get(alpha+0x100)&1)))) return;
    let link=get(base+0x14);
    for (let n=0;n<32 && valid(link,12);n++) {
      const ptr=get(link+8);
      if (!valid(ptr,16) || get(ptr)!==get(item) || ptr===item ||
          (get(link) && (!valid(get(link),12) || get(link)===link))) break;
      const pass=get(ptr+4)&65535;
      if (pass<96 || pass>=399 || (!layouts.has(pass) && !(city && outdoor.has(pass)))) break;
      const next=enqueue(parent+248+16*pass,ptr);
      if (!next) break;
      mem[0xb4f500/4]+=16;
      link=get(link);
      mem[base/4+5]=link;
      mem[base/4+6]=ptr;
      cpu[5]=ptr;
      cpu[6]=(cpu[6]&0xffff0000)|pass;
      cpu[0]=next;
    }
  }
  function prepare(sp,obj,item,pass) {
    if (!valid(sp,116) || get(sp+108)!==pass ||
        (pass<=8?get(sp+104)!==0x85be69:get(sp+104)!==0x85c40f && get(sp+104)!==0x85c48d)) return;
    const result=visit(sp,obj,item,pass,false);
    if (result===true) extend(sp,item,pass);
    return result;
  }
  // 0x859af0 walks a NiTList. Once the first item has set up the pass,
  // consume consecutive cache hits in the same cooperative worker turn.
  // Leave the final node for the original loop to remove on return.
  function extend(sp,item,pass) {
    if (get(sp+40)!==0x85a21b ||
        rt.guest[0xb4f19d] || rt.guest[0xb4f526] || get(0xad7f08) || get(0xad7f7c) ||
        get(0xad7f04)!==0xffffffff) return;
    const parent=get(sp+56),list=parent+248+16*pass;
    if (!valid(parent,0x1b40) || get(parent)!==0xa585e0 || rt.guest[parent+0x1b3a] ||
        list!==get(sp+88)+248 || get(list)!==0xa58594 || (get(0xa5859c)!==0x494390 && get(0xa5859c)!==dropMarker)) return;
    let head=get(list+4),next=get(sp+112),count=get(list+12);
    const tail=get(list+8);
    if (!valid(head,12) || !valid(tail,12) || get(tail) || get(head+8)!==item ||
        get(head+4) || get(head)!==next || count>1024 || head===tail) return;
    while (count>1 && valid(next,12) && get(next+4)===head) {
      const after=get(next);
      if (count===2 ? next!==tail : !valid(after,12) || after===head || after===next ||
          get(after+4)!==next) break;
      const ptr=get(next+8),obj=get(ptr),data=get(obj+0x208);
      if (!valid(data,68) || get(get(data)+92)!==0x6f8790 || visit(sp,obj,ptr,pass,true)!==true) break;
      // 0x494390 / 0x444d40 return the old head to the unlocked pool.
      mem[(head+8)/4]=0;
      mem[head/4]=get(0xad7ef0);
      mem[0xad7ef0/4]=head;
      head=next;
      mem[(head+4)/4]=0;
      next=get(head);
      mem[(list+4)/4]=head;
      mem[(list+12)/4]=--count;
      mem[(sp+112)/4]=next;
      mem[0xb4f1a8/4]=ptr;
      mem[0xb4f50c/4]++;
      mem[0xb4f504/4]+=get(data+64)&65535;
      batched++;
    }
  }
  // The sorted landscape loop keeps the current item at the head
  // until its successor has drawn. The reflection loop removes it
  // immediately. In either case leave the final draw to the game.
  function extendTerrain(sp,list) {
    const ret=get(sp),land=ret===0x8b9f75;
    if (!city || (!land && ret!==0x8bbced && ret!==0x8bba68) ||
        !valid(sp,60) || !valid(list,16) || get(list)!==0xa58594 ||
        get(0xad7f04)!==0xffffffff || get(0xad7f08) || get(0xad7f7c)) return;
    const pass=get(0xb4f174),cursor=sp+(land?56:40);
    if (land?pass!==72 && pass!==73 && pass!==366 && pass!==367:pass!==118) return;
    let head=get(list+4),count=get(list+12);
    const tail=get(list+8);
    if (!valid(head,12) || !valid(tail,12) || get(tail) || get(head+4) || count>1024) return;
    while (count>(land?3:2)) {
      const next=get(head);
      if (!valid(next,12) || get(next+4)!==head || next===head) return;
      const node=land?next:head;
      if (node!==get(cursor) || node===tail) return;
      const ptr=get(node+8),obj=get(ptr),data=get(obj+0x208);
      if (!valid(ptr,16) || !valid(data,68) || (get(ptr+4)&65535)!==(land?pass|1:pass) ||
          visit(sp,obj,ptr,pass,true,true)!==true) return;
      mem[(head+8)/4]=0;
      mem[head/4]=get(0xad7ef0);
      mem[0xad7ef0/4]=head;
      head=next;
      mem[head/4+1]=0;
      mem[list/4+1]=head;
      mem[list/4+3]=--count;
      mem[cursor/4]=land?get(head):head;
      batched++;
    }
  }
  function terrain(sp,obj,item,pass) {
    if (!city || !valid(item,16)) return;
    const actual=get(item+4)&65535;
    const caller=get(sp+16)===0x8b9916 && valid(sp,100)?get(sp+96):get(sp+16);
    if (caller===0x8b9cb8 || caller===0x8b9f48) {
      if ((actual!==73 && actual!==367) || (pass!==actual && pass!==actual-1)) return;
    } else if ((caller!==0x8bba45 && caller!==0x8bbc5e && caller!==0x8bbcc4) || pass!==118 || actual!==118) return;
    return visit(sp,obj,item,pass,false,true);
  }
  function visit(sp,obj,item,pass,probe,terrain=false) {
    // Skinned point specular passes can use a different pose light.
    if (city && pass===294) return;
    const layout=layouts.get(pass) ?? (city && outdoor.get(pass)),skinned=layout?.[1]===4096;
    if (!layout || !valid(item,16) || !valid(obj,0x214) ||
        get(obj)!==(skinned?0xa3e100:0xa3e830) || get(item)!==obj ||
        !!get(obj+0x20c)!==skinned || (!(probe && terrain) && get(sp)!==(terrain?0x7316f8:skinned?0x72c138:0x7316b8))) return;
    const count=rt.guest[item+8],list=get(item+12);
    if (!terrain && (get(item+4)&65535)!==pass) return;
    if (count!==layout[0] || (count && !valid(list,count*4))) return;
    const layer=terrain?rt.guest[item+9]:0;
    const view=city?rt.guest[0xb4f535]:0;
    let entries=meshes.get(obj);
    if (!entries) {
      if (created>=meshLimit || probe) return;
      meshes.set(obj,entries=[]);
    }
    let row;
    outer:for (const r of entries) {
      if (r.layer!==layer || r.view!==view || r.pass!==pass || r.flags!==get(item+4) || r.lights.length!==count ||
          r.data!==get(obj+0x208) || r.skin!==get(obj+0x20c) || r.material!==get(obj+0x210)) continue;
      for (let j=0;j<count;j++) if (r.lights[j]!==get(list+j*4)) continue outer;
      row=r;break;
    }
    if (!row) {
      if (created>=meshLimit || probe) return;
      created++;
      entries.push(row={obj,pass,layer,view,skinned,layout,bindings:[],flags:get(item+4),lights:mem.slice(list/4,list/4+count),
        data:get(obj+0x208),skin:get(obj+0x20c),material:get(obj+0x210)});
    }
    row.group=groupFor(obj,row.group);
    if (row.frame===frame) row.multi=true;
    row.frame=frame;
    if (row.packet && !row.multi && frame-row.first>=3) {
      if (pass<=8?casters.replay(row):row.packet.color===color && replay(row)) {
        hits++;
        if (pass===8 && row.second) partitions++;
        return true;
      }
    }
    if (probe) {row.frame=0;return;}
    row.item=item;
    row.draws=0;
    return row;
  }
  // The face meshes stream the same vertices through a circular
  // buffer for each pass. Keep the live range from the lighting draw.
  // Even DISCARD writes only the supplied range in this WebGPU backend.
  function mutate(buffer,offset,bytes) {
    casters.mutate(buffer,offset,bytes);
    faces.mutate(buffer,offset,bytes);
    if (bytes) uploads.set(buffer,{offset,bytes});
    else uploads.delete(buffer);
    for (const [obj,s] of streams) {
      const p=s.packet;
      if (p?.indices.buffer===buffer && bytes && !offset && equalBytes(s.index,bytes)) continue;
      if (!p || p.indices.buffer===buffer || (p.vertices.buffer===buffer && !bytes)) streams.delete(obj);
      else if (p.vertices.buffer===buffer && offset<s.end && offset+bytes.length>s.begin) {
        if (retain) s.wrapped=true;
        else streams.delete(obj);
      }
    }
  }
  function equalBytes(a,b) {
    if (a.length!==b.length) return false;
    for (let i=0;i<a.length;i++) if (a[i]!==b[i]) return false;
    return true;
  }
  // The 16 bytes at +24 (+40 for skins) are diffuse color, unwritten for these
  // meshes. Only ignore them if the actual vertex shader cannot read
  // them. Compare every other word during the warm-up draws.
  function matchesStream(source,p,vb,ib) {
    if (!source?.packet || source.bytes.length!==vb.length || !equalBytes(source.index,ib) ||
        !p.vs.result.reflection.inputs?.length) return false;
    const stride=p.stride,color=stride===88?40:24;
    if (source.packet.stride!==stride) return false;
    for (const {usage,usageIndex} of p.vs.result.reflection.inputs) {
      const e=p.elements.find(e=>e[4]===usage && e[5]===usageIndex);
      if (!e || e[0] || e[3] || e[2]>4 || (e[2]===4 && (stride!==88 || e[1]!==24)) ||
          (e[1]<color+16 && e[1]+(e[2]===4?4:4*(e[2]+1))>color)) return false;
    }
    const a=source.bytes;
    for (let i=0;i<a.length;i+=stride) {
      for (let j=i;j<i+color;j++) if (a[j]!==vb[j]) return false;
      for (let j=i+color+16;j<i+stride;j++) if (a[j]!==vb[j]) return false;
    }
    return true;
  }
  // A retained range starts at base vertex zero. Check the actual
  // indices before drawing from a buffer containing other actors too.
  function withinRange(p,index,count) {
    const size=p.indexSize,end=p.start+(p.strip?p.primitives+2:p.primitives*3);
    if ((size!==2 && size!==4) || end*size>index.length) return false;
    const data=new DataView(index.buffer,index.byteOffset,index.length);
    for (let i=p.start;i<end;i++) {
      if ((size===2?data.getUint16(i*2,true):data.getUint32(i*4,true))>=count) return false;
    }
    return true;
  }
  function faceLighting(pass) {
    return pass===96 || pass===118 || pass===146 || pass===105 || pass===127 || pass===154;
  }
  function streamed(row,p) {
    const vb=uploads.get(p.vertices.buffer),ib=uploads.get(p.indices.buffer);
    const stride=row.skinned?88:72;
    const lighting=faceLighting(row.pass);
    if (!lighting && !facePasses.has(row.pass)) return false;
    if (!valid(row.data,64) || get(row.data)!==(row.skinned?0xa3f038:0xa3e8d8) ||
        get(row.data+44)!==0x80000001 || p.stride!==stride || p.offset!==0 ||
        p.base<0 || p.streams || !vb || !ib || ib.offset!==0 || vb.offset!==p.base*stride ||
        vb.bytes.length!==(get(row.data+8)&65535)*stride) return false;
    row.dynamic=true;
    if (!lighting) {
      const source=streams.get(row.obj);
      if (!matchesStream(source,p,vb.bytes,ib.bytes)) return false;
    } else {
      row.wrapped=false;
      row.retained=undefined;
      row.begin=vb.offset;row.end=vb.offset+vb.bytes.length;
      if (row.bytes?.length!==vb.bytes.length) row.bytes=new Uint8Array(vb.bytes.length);
      row.bytes.set(vb.bytes);
      if (row.index?.length!==ib.bytes.length) row.index=new Uint8Array(ib.bytes.length);
      row.index.set(ib.bytes);
    }
    return true;
  }
  // Some skins split the draw across two bone palettes. Verify that
  // only the palette and geometry bindings change within this pass.
  // The first lighting pass must upload both palettes again every frame.
  function partition(row,p) {
    const a=row.packet;
    if (!a || row.multi || !row.skinned || !splitPasses.has(row.pass) || a.streams || p.streams ||
        a.vertices.buffer===p.vertices.buffer || a.indices.buffer===p.indices.buffer ||
        a.vs!==p.vs || a.ps!==p.ps || a.elements!==p.elements || a.color!==p.color ||
        a.stride!==p.stride || a.offset!==p.offset || a.start!==p.start || a.base!==p.base ||
        a.strip!==p.strip || a.indexSize!==p.indexSize ||
        a.depth!==p.depth || a.compare!==p.compare || a.cull!==p.cull || a.write!==p.write ||
        a.mask!==p.mask || a.blend?.src!==p.blend?.src || a.blend?.dst!==p.blend?.dst ||
        a.lodBias!==p.lodBias || a.cubeMask!==p.cubeMask || a.alphaTest || p.alphaTest ||
        p.scissor || p.stencil || !!p.clipPlanes!==(row.pass===375) || a.images.length!==p.images.length ||
        p.constants.vs.F.length<4096) return false;
    if (p.clipPlanes) {
      if (a.clipPlanes.length!==p.clipPlanes.length) return false;
      for (let i=0;i<p.clipPlanes.length;i++) if (a.clipPlanes[i]!==p.clipPlanes[i]) return false;
    }
    for (let i=0;i<6;i++) if (a.viewport?.[i]!==p.viewport?.[i]) return false;
    for (const stage of ['vs','ps']) for (const key of ['I','B']) {
      const bank=a.constants[stage][key],live=p.constants[stage][key];
      for (let i=0;i<bank.length;i++) if (bank[i]!==live[i]) return false;
    }
    for (let i=0;i<a.images.length;i++) {
      const x=a.images[i],y=p.images[i];
      if (x.image!==y.image || x.mip!==y.mip || x.bias!==y.bias || x.u!==y.u || x.v!==y.v ||
          x.mag!==y.mag || x.min!==y.min) return false;
    }
    for (let i=0;i<672;i++) if (a.constants.vs.F[i]!==p.constants.vs.F[i]) return false;
    if (!equalBytes(a.constants.ps.F,p.constants.ps.F.subarray(0,a.constants.ps.F.length))) return false;
    if (!row.second) {
      row.second=snapshot(p);
      row.first=frame;
      track(row,p);
    } else {
      if (row.second.primitives!==p.primitives || row.second.vertices.buffer!==p.vertices.buffer ||
          row.second.indices.buffer!==p.indices.buffer) return false;
      row.second.constants.vs.F.set(p.constants.vs.F.subarray(0,4096));
    }
    return true;
  }
  function record(row,p) {
    const {pass,group:g,obj,skinned}=row;
    if (++row.draws===2 && partition(row,p)) {
      if (pass<232) {
        const bank=row.second.constants.vs.F;
        row.secondValues??=new Float32Array(bank.buffer,bank.byteOffset,1024);
        if (pass===8) row.ready=row.ready && skin.fill(row,true,true);
        else row.palette=row.palette && skin.fill(row,true,true);
      }
      return;
    }
    if (row.draws!==1) row.multi=true;
    const bytes=p.vs.result.reflection.floatRegionBytes;
    const reflection=city && [72,366,118,146,399].includes(pass) &&
      p.color?.format===21 && p.color.width===256 && p.color.height===256;
    if (row.multi || bytes!==row.layout[1] || p.ps.result.reflection.floatRegionBytes!==row.layout[2] ||
        p.constants.vs.F.length<bytes || p.constants.ps.F.length<row.layout[2] ||
        p.vs.result.reflection.intRegionBytes>16 || p.vs.result.reflection.boolRegionBytes>16 ||
        (!reflection && (p.color?.format!==(pass<=8?114:113) || p.color.width!==1024 || p.color.height!==(pass<=8?1024:768))) ||
        p.scissor || p.stencil || !!p.clipPlanes!==(pass===374 || pass===375)) {
      row.packet=undefined;
      return;
    }
    const stream=streamed(row,p);
    const prev=row.packet;
    if (prev && (prev.vs!==p.vs || prev.ps!==p.ps || (pass>8 && prev.color!==p.color) ||
        prev.vertices.buffer!==p.vertices.buffer || prev.indices.buffer!==p.indices.buffer ||
        prev.start!==p.start || (pass>8 && !stream && prev.base!==p.base) || prev.primitives!==p.primitives)) {
      row.packet=undefined;
    }
    if (pass>8) color=p.color;
    if (!row.packet) {
      untrack(row);
      row.second=row.secondValues=row.specular=row.sunColor=row.pixel=undefined;
      row.packet=snapshot(p);
      row.first=frame;
      const bank=row.packet.constants.vs.F;
      row.values=new Float32Array(bank.buffer,bank.byteOffset,bytes/4);
      track(row,p);
    } else {
      row.packet.constants.vs.F.set(p.constants.vs.F.subarray(0,bytes));
      row.packet.constants.ps.F.set(p.constants.ps.F.subarray(0,row.packet.constants.ps.F.length));
    }
    if (pass<=8) {
      row.packet.base=p.base;
      casters.record(row,p,uploads);
      return;
    }
    if (city && pass===322) {
      const w=g.transform,bank=row.packet.constants.ps.F;
      row.pixel??=new Float32Array(bank.buffer,bank.byteOffset,72);
      const sun=live.get(132);
      row.project=sun?.direction && sun.lights[0]===row.lights[0] &&
        p.primitives===83 && p.alphaTest?.func===5 && p.alphaTest.reference===100 &&
        !p.blend && !p.streams && p.images.length===4 && w[12]>0 &&
        project(w,scratch) && matches(row.values,0,16) &&
        sunlight(w,scratch,0,sun.direction) && matches(row.pixel,40,3);
      local(w,eye,scratch,0);
      row.project=row.project && matches(row.values,56,3) && matches(row.pixel,4,3);
      live.set(pass,row);
      return;
    }
    if (city && (pass===284 || pass===286 || pass===287 || pass===291 || pass===293)) {
      const bank=row.packet.constants.ps.F;
      row.specular??=new Float32Array(bank.buffer,bank.byteOffset+32,4);
      row.attenuated=specular(row,true);
    }
    if (city && !skinned && (reflection || outdoor.has(pass) || pass===118)) {
      const w=g.transform;
      row.outdoor=true;row.reflection=reflection;
      // Distant meshes can inherit a direction from the preceding item.
      if (pass===118) {
        row.origin??=new Float32Array(6);
        for (let i=0;i<3;i++) {
          row.origin[i]=floats[eye+i];
          row.origin[i+3]=w[9+i];
        }
      }
      row.scale=w[12];
      row.project=w[12]>0 && project(w,scratch,false,reflection) && matches(row.values,0,16);
      if (pass!==399) row.project=row.project && sunlight(w,scratch,0) && matches(row.values,52,3);
      if (pass===136 || pass===161 || pass===284 || pass===286 || pass===185 || pass===189) {
        local(w,eye,scratch,0);
        row.project=row.project && matches(row.values,100,3);
      }
      if (pass===132) {
        row.direction??=new Float32Array(3);
        for (let i=0;i<3;i++) row.direction[i]=floats[0xb523a0/4+i];
      }
      live.set(pass,row);
      if (row.lights.length===2) {
        colors.set(row.lights[1],{row,i:1});
        if (pass===159 || pass===161) pointColors.set(row.lights[1],row);
      }
      return;
    }
    if (city && pass===399) live.set(pass,row);
    if (stream) {
      row.packet.base=p.base;
      if (!row.stream) row.first=frame;
      row.stream=true;
      if (faceLighting(pass)) {
        row.faceReady=pass!==127 && faces.verify(row);
        streams.set(obj,row);
      }
    } else row.stream=false;
    if (skinned) {
      if (pass<232) {
        row.palette=skin.fill(row,true);
        row.direct=row.palette && skinLighting(row,true);
        skinLights.set(pass,row);
        g.skinSource=row;
        poses.set(obj,row);
        row.sources??=new Map();
        row.sources.clear();
      } else if (pass===235 || pass===236) {
        row.extra=extraSkin(row,true);
      }
    } else {
      const w=g.transform;
      row.scale=w[12];
      row.project=w[12]>0 && Number.isFinite(w[12]) && project(w,scratch) && matches(row.values,0,16);
      if (row.project && bytes===416) {
        local(w,eye,scratch,0);
        row.project=matches(row.values,100,3);
      }
      if (row.project && pass<232) {
        row.project=sun(w,scratch,0) && matches(row.values,52,3);
      }
      g.matrix=row;
      if (bytes===416) g.eye=row;
    }
    if (pass===374 || pass===375) {
      row.packet.clipPlanes=p.clipPlanes;
      row.packet.images=p.images;
      // Several NPC shadow maps are applied to each receiver in turn.
      // Keep the first live projection for each light across that cycle.
      const id=row.lights[0],rigid=shadows.get(id);
      // The masked shader keeps its own diffuse map at s0. Validate
      // the live s6 binding, clipping and pixel bank against the plain
      // receiver for this light before sharing them across variants.
      const masked=pass===374 && row.stream && p.images.length===2 && p.images[0].s?.index===0;
      if (p.images.length!==1 && !masked) {row.packet=undefined;return;}
      row.shared=undefined;
      if ((masked || skinned) && rigid?.packet && !rigid.multi) {
        const q=rigid.packet,map=p.images.at(-1);
        if (map.s?.index===6 && q.images[0].s?.index===6 && map.image===q.images[0].image &&
            map.image?.layout?.format===114 && (masked?q.vs===p.vs:q.ps===p.ps) &&
            rigid.values[67]===row.values[67] && p.clipPlanes.length===q.clipPlanes.length &&
            p.clipPlanes.every((x,i)=>x===q.clipPlanes[i]) &&
            equalBytes(q.constants.ps.F,row.packet.constants.ps.F)) row.shared={vs:q.vs,ps:q.ps};
      }
      g.shadows??=new Map();
      if (!masked) g.shadows.set(id,row);
      if (skinned) {
        skinMaps.set(id,row);
        row.shadowProject=skinShadow(row,id,scratch,true);
      } else {
        if (!masked) shadows.set(id,row);
        const w=g.transform;
        row.shadowProject=row.project && shadowMatrix(w,id,scratch,0) && matches(row.values,32,16);
        if (row.shadowProject) {
          const point=lightPoint(id);
          if (point) shadowPoint(w,point,scratch,0);
          row.shadowProject=point && matches(row.values,64,3);
        }
      }
      return;
    }
    // The directional light occupies index 0, but its vector is in
    // c13. Point lights start in vertex c16 and pixel c2.
    if (!skinned && pass<232) g.sun=row;
    if ((pass===232 || pass===234) && !row.lights[1]) row.empty=emptyLight(row);
    for (let i=pass<232?1:0;i<row.lights.length;i++) {
      row.refs??=[];
      const id=row.lights[i],entry=row.refs[i]??={row,i};
      if (skinned) {
        if (id) poses.get(obj)?.sources.set(id,entry);
        continue;
      }
      g.lights.set(id || -pass,entry);
      if (id) {
        colors.set(id,entry);
        if (row.project) {
          const point=lightPoint(id);
          if (point) local(g.transform,point,scratch,0);
          if (!point || !matches(row.values,64+4*i,3)) row.project=false;
        }
      }
    }
  }
  // Model-to-camera and light vectors are local to the skeleton, even
  // when two pieces share a material and a light list. Validate against
  // real uploads before computing them for a different skeleton pose.
  function skinLighting(row,verify) {
    const pass=row.pass;
    if (!directSkinPasses.has(pass) ||
        floats[0xb523a0/4]!==1 || floats[0xb523a4/4]!==0 || floats[0xb523a8/4]!==0 ||
        !skin.transform(row,model) || !project(model,scratch,true) ||
        (verify && !matches(row.values,4,16)) || !skin.prepare(model)) return false;
    const v=row.values;
    if (!verify) v.set(scratch,4);
    if (!skin.sun(scratch,0) || (verify && !matches(v,52,3))) return false;
    if (!verify) v.set(scratch.subarray(0,3),52);
    for (let i=1;i<row.lights.length;i++) {
      if (!valid(row.lights[i],0x104)) return false;
      const point=lightPoint(row.lights[i]),at=64+4*i;
      if (!point || !skin.position(point,scratch,0) || (verify && !matches(v,at,3))) return false;
      if (!verify) v.set(scratch.subarray(0,3),at);
    }
    // These fog shaders do not read c25. Still refresh the eye for
    // a later pass that takes its pose from this packet.
    if (verify && (pass===125 || pass===152)) return true;
    if (!skin.position(eye,scratch,0) || (verify && !matches(v,100,3))) return false;
    if (!verify) v.set(scratch.subarray(0,3),100);
    return true;
  }
  // A validated transform needs only the current light and fog values.
  // Otherwise require the same world transform, root and bind pose.
  function skinBase(row) {
    const {pass,packet:p,group:g}=row;
    const src=row.direct?skinLights.get(pass):g.skinSource,q=src?.packet;
    if (!row.palette || row.draws!==(row.second?2:1) || !q || src.multi ||
        !valid(row.skin,44) || src.pass!==pass || src===row || q.vs!==p.vs || q.ps!==p.ps) return false;
    for (let i=0;i<row.lights.length;i++) if (src.lights[i]!==row.lights[i]) return false;
    const v=p.constants.vs.F,live=q.constants.vs.F;
    if (city) {
      v.set(live.subarray(448,544),448);
      v.set(live.subarray(368,400),368);
      p.constants.ps.F.set(q.constants.ps.F.subarray(16,32),16);
    }
    if (row.direct) {
      if (!skinLighting(row,false)) return false;
      // Preserve the current light colors and the fog terms in c23..24.
      if (pass>=125) v.set(live.subarray(368,400),368);
      v.set(live.subarray(304,352),304);
      for (let i=1;i<row.lights.length;i++) row.values[67+4*i]=src.values[67+4*i];
    } else {
      if (!valid(src.skin,44) || get(src.skin+16)!==get(row.skin+16)) return false;
      const a=get(src.skin+8),b=get(row.skin+8);
      if (!valid(a,64) || !valid(b,64)) return false;
      for (let i=3;i<16;i++) if (mem[a/4+i]!==mem[b/4+i]) return false;
      v.set(live.subarray(16,128),16);
      v.set(live.subarray(208,352),208);
      v.set(live.subarray(400,416),400);
    }
    if (!skin.fill(row,false) || (row.second && !skin.fill(row,false,true))) return false;
    p.constants.ps.F.set(q.constants.ps.F.subarray(32,32+row.lights.length*16),32);
    if (row.dynamic ? !drawFace(row) : draw(p)!==0) return false;
    if (row.second) {
      const next=row.second;
      next.constants.vs.F.set(v.subarray(0,672));
      next.constants.ps.F.set(p.constants.ps.F);
      if (draw(next)!==0) {row.packet=undefined;return true;}
      partitions++;
    }
    skinHits++;
    poses.set(row.obj,row);
    row.sources.clear();
    for (let i=1;i<row.lights.length;i++) if (row.lights[i]) row.sources.set(row.lights[i],row.refs[i]);
    return true;
  }
  function drawFace(row) {
    const vertices=faces.prepare(row);
    if (!vertices) return false;
    const packet={...row.packet,vertices,base:0,offset:vertices.offset};
    if (draw(packet)!==0) return false;
    faces.commit(row,vertices);
    streams.set(row.obj,row);
    faceLights++;
    return true;
  }
  // Additional lighting uses the same point colors as the rigid pass.
  // Its c16/c17 positions and unscaled radii belong to this skeleton.
  // Verify both slots against the game before using a cross-mesh source.
  function extraSkin(row,verify) {
    if (!skin.transform(row,model) || !skin.prepare(model)) return false;
    const ps=row.packet.constants.ps.F;
    for (let j=0;j<2;j++) {
      const id=row.lights[j],light=colors.get(id);
      if (!light?.row.packet || light.row.multi || !valid(id,0x104)) return false;
      const node=get(id+0x100),at=64+4*j;
      if (!valid(node,0x2a0) || get(node)!==0x9fef54 ||
          !skin.position(node/4+92,scratch,0)) return false;
      scratch[3]=floats[node/4+167];
      if (!(scratch[3]>0) || !Number.isFinite(scratch[3])) return false;
      const start=32+16*light.i,rgba=light.row.packet.constants.ps.F.subarray(start,start+16);
      if (verify) {
        if (!matches(row.values,at,4) || !equalBytes(rgba,ps.subarray(32+16*j,48+16*j))) return false;
      } else {
        row.values.set(scratch.subarray(0,4),at);
        ps.set(rgba,32+16*j);
      }
    }
    return true;
  }
  // 0x87fd56 scales the three light channels by the shader property's
  // current attenuation (0x87c8cd). The fourth word is copied unscaled.
  // Only accept a direct match on the first property in 0x6fd340's list.
  function specular(row,verify) {
    // Never derive one object's specular color from another object's
    // attenuated result. Point-light diffuse RGB lives in c3, sun in c2.
    const point=row.pass===291 || row.pass===293;
    const source=point?pointColors.get(row.lights[0]):live.get(132);
    if (!source?.packet || source.multi || source.lights[point?1:0]!==row.lights[0]) return false;
    const link=get(row.obj+0x184),state=get(row.obj+0x200);
    if (!valid(link,12) || !valid(state,28)) return false;
    const shader=get(link+8);
    if (!valid(shader,0x284) || get(state+24)!==shader || get(shader)!==0xa5a3c0 ||
        get(0xa5a40c)!==0x8a6780 || get(0xa5a414)!==0x7a3c10) return false;
    const fade=floats[shader/4+160],out=row.specular;
    if (!(fade>=0 && fade<=1)) return false;
    const bank=source.packet.constants.ps.F;
    const rgb=source.sunColor??=new Float32Array(bank.buffer,bank.byteOffset+(point?48:32),4);
    for (let i=0;i<4;i++) {
      const value=i===3?rgb[i]:round(rgb[i]*fade);
      if (!Number.isFinite(value) || (verify && !Object.is(value,out[i]))) return false;
      if (!verify) out[i]=value;
    }
    return true;
  }
  function replayOutdoor(row) {
    const {pass,packet:p,group:g,values:v}=row,w=g.transform;
    const src=live.get(pass),q=src?.packet;
    if (!q || src.multi || q.color!==p.color || q.vs!==p.vs || q.ps!==p.ps ||
        src.lights[0]!==row.lights[0] || !row.project || row.scale!==w[12] || !project(w,v,false,row.reflection)) return false;
    if (pass===118) {
      const direction=get(0xb51760);
      if (!valid(direction,12) || !rt.guest[direction+8]) return false;
    }
    if (row.origin) for (let i=0;i<3;i++) {
      if (row.origin[i]!==floats[eye+i] || row.origin[i+3]!==w[9+i]) return false;
    }
    if (pass!==399 && !sunlight(w,v,52)) return false;
    if (v.length>=100) for (let i=92;i<100;i++) v[i]=src.values[i];
    if (v.length===136) {
      for (let i=0;i<3;i++) {
        for (let j=0;j<3;j++) v[112+i*4+j]=w[i*3+j];
        v[115+i*4]=w[9+i];
      }
      for (let i=128;i<136;i++) v[i]=src.values[i];
      if (pass===136 || pass===161 || pass===284 || pass===286 || pass===185 || pass===189) local(w,eye,v,100);
    }
    const ps=p.constants.ps.F;
    if ((pass===284 || pass===286) && (!row.attenuated || !specular(row,false))) return false;
    if (pass!==399 && pass!==284 && pass!==286) ps.set(q.constants.ps.F.subarray(16,48),16);
    if (row.lights.length===2) {
      const id=row.lights[1],ref=colors.get(id),point=lightPoint(id);
      if (!point || !ref?.row.packet || ref.row.multi) return false;
      local(w,point,v,68);
      const k=32+ref.i*16;
      ps.set(ref.row.packet.constants.ps.F.subarray(k,k+16),48);
    }
    return draw(p)===0;
  }
  // The city foliage pass draws repeated instances of one alpha-tested
  // mesh. Copy this frame's wind, light, fog and material constants from
  // the matching live draw. Recompute the camera and sun in model space.
  function leaves(row) {
    const src=live.get(322),q=src?.packet,p=row.packet,w=row.group.transform,v=row.values;
    if (!q || src===row || src.multi || src.dynamic || !src.project || !row.project ||
        src.lights[0]!==row.lights[0] || q.vs!==p.vs || q.ps!==p.ps || q.color!==p.color ||
        q.vertices.buffer!==p.vertices.buffer || q.indices.buffer!==p.indices.buffer ||
        q.offset!==p.offset || q.base!==p.base || q.start!==p.start || !(w[12]>0)) return false;
    if (q.images.length!==4 || p.images.length!==4) return false;
    for (let i=0;i<4;i++) {
      const x=q.images[i],y=p.images[i];
      if (x.image!==y.image || x.mip!==y.mip || x.bias!==y.bias || x.u!==y.u || x.v!==y.v ||
          x.mag!==y.mag || x.min!==y.min) return false;
    }
    const sun=live.get(132);
    if (!sun?.direction || sun.lights[0]!==row.lights[0]) return false;
    v.set(src.values);
    row.pixel.set(src.pixel);
    if (!project(w,v) || !sunlight(w,row.pixel,40,sun.direction)) return false;
    local(w,eye,v,56);
    for (let i=0;i<3;i++) {
      row.pixel[4+i]=v[56+i];
      for (let j=0;j<3;j++) v[84+i*4+j]=w[i*3+j];
      v[87+i*4]=w[9+i];
    }
    v[99]=w[12];
    return draw(p)===0;
  }
  function replay(row) {
    if (row.pass===322) return !row.dynamic && leaves(row);
    if (row.outdoor) return !row.dynamic && replayOutdoor(row);
    const {pass,group:g,packet:p,obj,skinned}=row;
    const v=p.constants.vs.F,ps=p.constants.ps.F;
    let wrapped;
    const lighting=row.dynamic && faceLighting(pass);
    if (lighting) {
      if (!row.stream || !row.faceReady || row.draws!==1) return false;
    } else if (row.dynamic) {
      if (!row.stream) return false;
      const source=streams.get(obj),q=source?.packet;
      if (!q || source.multi || source.data!==row.data || source.group!==g ||
          q.vertices.buffer!==p.vertices.buffer || q.indices.buffer!==p.indices.buffer ||
          q.start!==p.start || q.primitives!==p.primitives || q.indexSize!==p.indexSize ||
          q.strip!==p.strip || q.stride!==p.stride || get(row.data+44)!==0x80000001) return false;
      p.base=q.base;
      if (source.wrapped) wrapped=source;
    }
    let second;
    if (skinned) {
      if (pass<232) return skinBase(row);
      const pose=poses.get(obj);
      if (!pose?.packet || pose.multi || pose===row) return false;
      if (pass<260 && (!row.extra || pose.skin!==row.skin || pose.group!==g ||
          pose.data!==row.data || pose.draws!==row.draws || pose.packet.primitives!==p.primitives ||
          pose.packet.vertices.buffer!==p.vertices.buffer || pose.packet.indices.buffer!==p.indices.buffer ||
          !extraSkin(row,false))) return false;
      if (row.dynamic && (pose.packet.vertices.buffer!==p.vertices.buffer ||
          pose.packet.indices.buffer!==p.indices.buffer || pose.packet.base!==p.base)) return false;
      if (pose.draws===2 || row.second || pose.second) {
        if (!splitPasses.has(pose.pass) || row.draws!==2 || pose.draws!==2 || !row.second || !pose.second ||
            pose.packet.primitives!==p.primitives || pose.second.primitives!==row.second.primitives ||
            pose.packet.vertices.buffer!==p.vertices.buffer || pose.packet.indices.buffer!==p.indices.buffer ||
            pose.second.vertices.buffer!==row.second.vertices.buffer ||
            pose.second.indices.buffer!==row.second.indices.buffer) return false;
        second=pose.second.constants.vs.F;
      }
      const source=pose.packet.constants.vs.F;
      if (city && pass===287) {
        if (pose.lights[0]!==row.lights[0] || !row.attenuated || !specular(row,false)) return false;
        v.set(source.subarray(208,224),208);v.set(source.subarray(448,544),448);
      }
      v.set(source.subarray(16,80),16);
      v.set(source.subarray(672),672);
      if (city && pass===287) {
        if (!skin.transform(row,model) || !skin.prepare(model) || !skin.position(eye,row.values,100)) return false;
      } else v.set(source.subarray(400,416),400);
    } else {
      const direct=row.project && row.scale===g.transform[12];
      if (g.matrix?.packet && !g.matrix.multi) v.set(g.matrix.packet.constants.vs.F.subarray(0,64));
      else if (!direct || !project(g.transform,row.values)) return false;
      if (v.length===416) {
        if (g.eye?.packet && !g.eye.multi) v.set(g.eye.packet.constants.vs.F.subarray(400,416),400);
        else if (direct) local(g.transform,eye,row.values,100);
        else return false;
      }
    }
    if (city && pass===399) {
      const src=live.get(pass);
      if (!src?.packet || src.multi || src.packet.color!==p.color || src.packet.vs!==p.vs) return false;
      v.set(src.packet.constants.vs.F.subarray(368,400),368);
    }
    if (pass===374 || pass===375) {
      const id=row.lights[0],same=g.shadows?.get(id);
      const masked=p.images.length===2;
      const src=masked?shadows.get(id):same?.pass===pass?same:
        skinned?skinMaps.get(id)??shadows.get(id):shadows.get(id);
      if (!src?.packet || src.multi || src.lights[0]!==id) return false;
      if (masked || src.pass!==pass) {
        const q=src.packet;
        if (!row.shared || src.pass!==374 || !row.shadowProject || q.vs!==row.shared.vs ||
            q.ps!==row.shared.ps || q.images[0].s?.index!==6 || q.images[0].image?.layout?.format!==114)
          return false;
      } else if (src.packet.vs!==p.vs || src.packet.ps!==p.ps || p.images.length!==1) return false;
      // Two skins with identical world transforms can still have
      // different model-to-camera matrices.
      if (skinned && row.shadowProject) {
        if (!skinShadow(row,id,row.values,false)) return false;
        row.values[67]=src.values[67];
      } else if (src.group===g) {
        if (skinned) for (let i=4;i<20;i++) if (row.values[i]!==src.values[i]) return false;
        v.set(src.packet.constants.vs.F.subarray(128,192),128);
        v.set(src.packet.constants.vs.F.subarray(256,272),256);
      } else {
        if (skinned || !row.shadowProject || row.scale!==g.transform[12] ||
            !shadowMatrix(g.transform,id,row.values,32)) return false;
        const point=lightPoint(id);
        if (!point) return false;
        shadowPoint(g.transform,point,row.values,64);
        row.values[67]=src.values[67];
      }
      if (city) v.set(src.packet.constants.vs.F.subarray(368,384),368);
      if (masked) p.images=[p.images[0],src.packet.images[0]];
      else p.images=src.packet.images;
      p.clipPlanes=src.packet.clipPlanes;
      ps.set(src.packet.constants.ps.F);
    } else if (row.lights.length && !row.extra && pass!==287) {
      const first=pass<232?1:0;
      if (first) {
        if (g.sun?.packet && !g.sun.multi && g.sun.lights[0]===row.lights[0])
          v.set(g.sun.packet.constants.vs.F.subarray(208,224),208);
        else if (row.project && row.scale===g.transform[12]) {
          if (!sun(g.transform,row.values,52)) return false;
        } else return false;
      }
      for (let j=first;j<row.lights.length;j++) {
        const id=row.lights[j];
        if (!id && j===1 && row.empty && row.project && row.scale===g.transform[12]) {
          local(g.transform,secondPoint,row.values,68);
          if (!Number.isFinite(row.values[68]+row.values[69]+row.values[70])) return false;
          continue;
        }
        const light=skinned ? poses.get(obj).sources.get(id) : g.lights.get(id || -pass) ?? colors.get(id);
        if (!light?.row.packet || light.row.multi || light.row.skinned!==skinned) return false;
        const {row:source,i}=light,bank=source.packet.constants;
        if (source.group===g) v.set(bank.vs.F.subarray(256+16*i,272+16*i),256+16*j);
        else {
          const point=lightPoint(id);
          if (!row.project || !point || row.scale!==g.transform[12]) return false;
          local(g.transform,point,row.values,64+4*j);
        }
        if (city && (pass===291 || pass===293)) {
          if (!row.attenuated || !specular(row,false)) return false;
        } else ps.set(bank.ps.F.subarray(32+16*i,48+16*i),32+16*j);
      }
    }
    if (lighting) return drawFace(row);
    let packet=p;
    if (wrapped) {
      // Use the CPU copy made when this frame's lighting draw actually
      // uploaded the vertices. Never replace the tracked buffer identity.
      if (!wrapped.retained) {
        if (!withinRange(p,wrapped.index,wrapped.bytes.length/p.stride)) return false;
        wrapped.retained=retain(wrapped.bytes);
        if (!wrapped.retained) return false;
      }
      const vertices=wrapped.retained;
      packet={...p,vertices,base:0,offset:vertices.offset};
    }
    if (draw(packet)!==0) return false;
    if (second) {
      // Same pipeline as the successful first draw. Never retry the
      // whole pair on failure, which would double-blend the first half.
      const q=row.second;
      if (pass===375) {
        q.clipPlanes=p.clipPlanes;
        q.images=p.images;
      }
      q.constants.vs.F.set(v.subarray(0,672));
      q.constants.vs.F.set(second.subarray(672),672);
      q.constants.ps.F.set(ps);
      if (draw(q)!==0) row.packet=undefined;
      else partitions++;
    }
    if (row.extra && row.packet) {
      const sources=poses.get(obj).sources;
      for (let j=0;j<2;j++) sources.set(row.lights[j],row.refs[j]);
      extraLights++;
    }
    if (pass===375 && row.shadowProject) skinShadows++;
    if (pass===374 && p.images.length===2) maskedShadows++;
    if (row.dynamic) streamHits++;
    return true;
  }
  return {recycle,mutate,append,skipEmpty,prepare,terrain,extendTerrain,record,activeCell,present,clear,stats:()=>({hits,created,batched,streamHits,faceLights,recycled,partitions,extraLights,skinHits,skinShadows,maskedShadows,...casters.stats()})};
}
