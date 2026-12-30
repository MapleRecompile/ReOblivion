// Opening cell, TES4 1.0.228. The same mesh may appear in several
// lighting passes, with a different list of lights in each one.
// [light slots, vertex constant bytes, pixel constant bytes]. The
// 4096-byte vertex bank contains a skinned mesh's bone palette.
const layouts=new Map([
  [96,[3,304,80]], [98,[3,416,80]], [100,[3,416,80]],
  [101,[3,4096,80]], [105,[3,4096,80]], [118,[1,400,128]],
  [146,[2,400,128]], [154,[2,4096,128]], [172,[1,416,128]],
  [198,[2,416,128]], [202,[2,416,128]], [232,[2,288,64]],
  [234,[2,416,64]], [235,[2,4096,64]], [236,[2,4096,64]],
  [260,[0,64,16]], [261,[0,64,16]], [263,[0,4096,16]],
  [264,[0,80,16]], [266,[0,4096,16]], [269,[0,416,128]],
  [291,[1,416,128]], [293,[1,416,128]], [294,[1,4096,128]],
  [374,[1,384,112]], [399,[0,400,16]], [401,[0,4096,16]]
]);

export function prisonDraws({get,valid,mem,rt,snapshot,track,draw}) {
  const meshes=new Map(),worlds=[],poses=new Map();
  let used=0,frame=0,color,created=0,hits=0,batched=0;
  // In this renderer world space is relative to the camera. Keep the
  // intermediate single-precision stores of the two D3DX matrix products.
  const floats=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const eye=0xb52450/4,round=Math.fround;
  const colors=new Map(),scratch=new Float32Array(16);
  function project(w,out) {
    const m=(get(0xae8000)+0x980)/4;
    if (floats[m+27]!==1 || floats[m+31]!==0 || floats[m+24]!==0 || floats[m+25]!==0 ||
        floats[m+17] || floats[m+18] || floats[m+19] || floats[m+20] || floats[m+22] ||
        floats[m+23] || floats[m+28] || floats[m+29] || floats[m+3] || floats[m+7] ||
        floats[m+11] || floats[m+15]!==1) return false;
    for (let i=0;i<4;i++) {
      const x=i===3?round(w[9]-floats[eye]):round(w[i]*w[12]);
      const y=i===3?round(w[10]-floats[eye+1]):round(w[i+3]*w[12]);
      const z=i===3?round(w[11]-floats[eye+2]):round(w[i+6]*w[12]);
      const a=round(x*floats[m]+y*floats[m+4]+z*floats[m+8]+(i===3?floats[m+12]:0));
      const b=round(x*floats[m+1]+y*floats[m+5]+z*floats[m+9]+(i===3?floats[m+13]:0));
      const c=round(x*floats[m+2]+y*floats[m+6]+z*floats[m+10]+(i===3?floats[m+14]:0));
      out[i]=a*floats[m+16];
      out[i+4]=b*floats[m+21];
      out[i+8]=c*floats[m+26]+(i===3?floats[m+30]:0);
      out[i+12]=c;
    }
    return true;
  }
  // TES4 rounds the translation of the inverse transform before
  // applying it to either the camera or a point light.
  function local(w,at,out,dst) {
    for (let i=0;i<3;i++) {
      const a=w[i],b=w[i+3],c=w[i+6];
      out[dst+i]=a*floats[at]+b*floats[at+1]+c*floats[at+2]-round(a*w[9]+b*w[10]+c*w[11]);
    }
  }
  function matches(values,at,n) {
    for (let i=0;i<n;i++) if (scratch[i]!==values[at+i]) return false;
    return true;
  }
  function lightPoint(light) {
    const node=get(light+0x100);
    return valid(node,0x180)?(node+0x170)/4:0;
  }
  function active(table) {
    const list=get(0xabee6c),player=get(0xad51d4);
    // HUD must be open, with no message, tutorial, loading or character menu.
    if (!valid(list,176) || rt.view.getUint16(0xabee72,true)<44 || !valid(player,68) ||
        !get(list+12) || get(list) || get(list+140) || get(list+40) ||
        get(list+64) || get(list+68) || get(list+172) ||
        get(0xab3104)!==1024 || get(0xab3108)!==768 || rt.guest[0xad94e4]!==1 ||
        get(get(0xae8000))!==table) return false;
    const cell=get(player+64);
    return valid(cell,16) && get(cell+12)===0x1fbb9;
  }
  function clear() {
    meshes.clear();worlds.length=0;poses.clear();created=frame=used=0;
    colors.clear();color=undefined;
  }
  function present() {
    frame++;
    colors.clear();color=undefined;
    poses.clear();used=0;
  }
  function groupFor(obj) {
    const start=(obj+0x14c)>>>2;
    outer:for (let i=0;i<used;i++) {
      const g=worlds[i];
      for (let j=0;j<13;j++) if (g.world[j]!==mem[start+j]) continue outer;
      return g;
    }
    const g=worlds[used++]??={world:new Uint32Array(13),lights:new Map()};
    g.transform??=new Float32Array(g.world.buffer);
    for (let j=0;j<13;j++) g.world[j]=mem[start+j];
    g.matrix=g.eye=g.shadow=g.sun=undefined;
    g.lights.clear();
    return g;
  }
  function prepare(sp,obj,item,pass) {
    if (!valid(sp,116) || get(sp+108)!==pass ||
        (get(sp+104)!==0x85c40f && get(sp+104)!==0x85c48d)) return;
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
        list!==get(sp+88)+248 || get(list)!==0xa58594 || get(0xa5859c)!==0x494390) return;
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
  function visit(sp,obj,item,pass,probe) {
    const layout=layouts.get(pass),skinned=layout?.[1]===4096;
    if (!layout || !valid(item,16) || !valid(obj,0x214) ||
        get(obj)!==(skinned?0xa3e100:0xa3e830) || get(item)!==obj ||
        !!get(obj+0x20c)!==skinned || get(sp)!==(skinned?0x72c138:0x7316b8)) return;
    const count=rt.guest[item+8],list=get(item+12);
    if ((get(item+4)&65535)!==pass) return;
    if (count!==layout[0] || (count && !valid(list,count*4))) return;
    let entries=meshes.get(obj);
    if (!entries) {
      if (created>=2048 || probe) return;
      meshes.set(obj,entries=[]);
    }
    let row;
    outer:for (const r of entries) {
      if (r.pass!==pass || r.flags!==get(item+4) || r.lights.length!==count ||
          r.data!==get(obj+0x208) || r.skin!==get(obj+0x20c) || r.material!==get(obj+0x210)) continue;
      for (let j=0;j<count;j++) if (r.lights[j]!==get(list+j*4)) continue outer;
      row=r;break;
    }
    if (!row) {
      if (created>=2048 || probe) return;
      created++;
      entries.push(row={obj,pass,skinned,layout,flags:get(item+4),lights:mem.slice(list/4,list/4+count),
        data:get(obj+0x208),skin:get(obj+0x20c),material:get(obj+0x210)});
    }
    row.group=groupFor(obj);
    if (row.frame===frame) row.multi=true;
    row.frame=frame;
    if (row.packet && !row.multi && frame-row.first>=3 && row.packet.color===color &&
        (!row.dynamic || poses.has(obj)) && replay(row)) {
      hits++;
      return true;
    }
    if (probe) {row.frame=0;return;}
    row.item=item;
    row.draws=0;
    return row;
  }
  function record(row,p) {
    const {pass,group:g,obj,skinned}=row;
    if (++row.draws!==1) row.multi=true;
    const bytes=p.vs.result.reflection.floatRegionBytes;
    if (row.multi || bytes!==row.layout[1] || p.ps.result.reflection.floatRegionBytes!==row.layout[2] ||
        p.constants.vs.F.length<bytes || p.constants.ps.F.length<row.layout[2] ||
        p.vs.result.reflection.intRegionBytes>16 || p.vs.result.reflection.boolRegionBytes>16 ||
        p.color?.format!==113 || p.color.width!==1024 || p.color.height!==768 ||
        p.scissor || p.stencil || !!p.clipPlanes!==(pass===374)) {
      row.packet=undefined;
      return;
    }
    const prev=row.packet;
    if (prev && (prev.vs!==p.vs || prev.ps!==p.ps || prev.color!==p.color ||
        prev.vertices.buffer!==p.vertices.buffer || prev.indices.buffer!==p.indices.buffer ||
        prev.start!==p.start || prev.base!==p.base || prev.primitives!==p.primitives)) {
      row.packet=undefined;
    }
    color=p.color;
    if (!row.packet) {
      row.packet=snapshot(p);
      row.first=frame;
      const bank=row.packet.constants.vs.F;
      row.values=new Float32Array(bank.buffer,bank.byteOffset,bytes/4);
      track(row,p);
    } else {
      row.packet.constants.vs.F.set(p.constants.vs.F.subarray(0,bytes));
      row.packet.constants.ps.F.set(p.constants.ps.F.subarray(0,row.packet.constants.ps.F.length));
    }
    if (skinned) {
      if (pass<232) {
        poses.set(obj,row);
        row.sources??=new Map();
        row.sources.clear();
      }
    } else {
      const w=g.transform;
      row.project=w[12]===1 && project(w,scratch) && matches(row.values,0,16);
      if (row.project && bytes===416) {
        local(w,eye,scratch,0);
        row.project=matches(row.values,100,3);
      }
      if (row.project && pass<232) {
        for (let i=0;i<3;i++) if (row.values[52+i]!==-w[i]) row.project=false;
      }
      g.matrix=row;
      if (bytes===416) g.eye=row;
    }
    if (pass===374) {
      row.packet.clipPlanes=p.clipPlanes;
      row.packet.images=p.images;
      g.shadow=row;
    }
    // The directional light occupies index 0, but its vector is in
    // c13. Point lights start in vertex c16 and pixel c2.
    if (!skinned && pass<232) g.sun=row;
    if (pass===374) return;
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
  function replay(row) {
    const {pass,group:g,packet:p,obj,skinned}=row;
    const v=p.constants.vs.F,ps=p.constants.ps.F;
    if (skinned) {
      const pose=poses.get(obj);
      if (!pose?.packet || pose.multi || pose===row || pass<260) return false;
      const source=pose.packet.constants.vs.F;
      v.set(source.subarray(16,80),16);
      v.set(source.subarray(672),672);
      v.set(source.subarray(400,416),400);
    } else {
      const direct=row.project && g.transform[12]===1;
      if (g.matrix?.packet && !g.matrix.multi) v.set(g.matrix.packet.constants.vs.F.subarray(0,64));
      else if (!direct || !project(g.transform,row.values)) return false;
      if (v.length===416) {
        if (g.eye?.packet && !g.eye.multi) v.set(g.eye.packet.constants.vs.F.subarray(400,416),400);
        else if (direct) local(g.transform,eye,row.values,100);
        else return false;
      }
    }
    if (pass===374) {
      const src=g.shadow;
      if (!src?.packet || src.multi || src.lights[0]!==row.lights[0] || src.pass!==pass ||
          src.packet.ps!==p.ps || p.images.length!==1) return false;
      p.images=src.packet.images;
      p.clipPlanes=src.packet.clipPlanes;
      ps.set(src.packet.constants.ps.F);
      v.set(src.packet.constants.vs.F.subarray(128,192),128);
      v.set(src.packet.constants.vs.F.subarray(256,272),256);
    } else if (row.lights.length) {
      const first=pass<232?1:0;
      if (first) {
        if (g.sun?.packet && !g.sun.multi && g.sun.lights[0]===row.lights[0])
          v.set(g.sun.packet.constants.vs.F.subarray(208,224),208);
        else if (row.project && g.transform[12]===1) {
          for (let i=0;i<3;i++) row.values[52+i]=-g.transform[i];
        } else return false;
      }
      for (let j=first;j<row.lights.length;j++) {
        const id=row.lights[j];
        const light=skinned ? poses.get(obj).sources.get(id) : g.lights.get(id || -pass) ?? colors.get(id);
        if (!light?.row.packet || light.row.multi || light.row.skinned!==skinned) return false;
        const {row:source,i}=light,bank=source.packet.constants;
        if (source.group===g) v.set(bank.vs.F.subarray(256+16*i,272+16*i),256+16*j);
        else {
          const point=lightPoint(id);
          if (!row.project || !point || g.transform[12]!==1) return false;
          local(g.transform,point,row.values,64+4*j);
        }
        ps.set(bank.ps.F.subarray(32+16*i,48+16*i),32+16*j);
      }
    }
    return draw(p)===0;
  }
  return {prepare,record,active,present,clear,stats:()=>({hits,created,batched})};
}
