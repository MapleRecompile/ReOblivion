// Shadow maps use a different camera for each caster. The first real
// draw supplies the target and fade for this light, even if its texture
// came from the render target pool this frame.
export function prisonCasters({get,valid,mem,skin,retain,draw}) {
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const world=new Float32Array(13),projection=new Float32Array(28);
  // Index buffers can be rewritten between shadow passes. Link the
  // validated bytes to the actual GPU buffer, including across frames.
  const indicesByBuffer=new WeakMap();
  function mutate(buffer,offset,bytes) {
    const index=indicesByBuffer.get(buffer);
    if (!index) return;
    if (bytes && !offset && bytes.length>=index.length) {
      let i=0;
      while (i<index.length && index[i]===bytes[i]) i++;
      if (i===index.length) return;
    }
    indicesByBuffer.delete(buffer);
  }
  let source,hits=0,faces=0;
  const round=Math.fround;
  function project(row) {
    const m=(get(0xae8000)+0x980)/4,origin=0xae8004/4;
    const w=row.skinned?world:row.group.transform;
    if ((row.skinned && !skin.transform(row,w)) || w[12]!==1 ||
        f[m+3]!==0 || f[m+7]!==0 || f[m+11]!==0 || f[m+15]!==1) return false;
    for (let i=0;i<4;i++) {
      const x=i<3?w[i]:row.skinned?w[9]:round(w[9]-f[origin]);
      const y=i<3?w[i+3]:row.skinned?w[10]:round(w[10]-f[origin+1]);
      const z=i<3?w[i+6]:row.skinned?w[11]:round(w[11]-f[origin+2]);
      for (let j=0;j<3;j++)
        projection[16+i+4*j]=x*f[m+j]+y*f[m+4+j]+z*f[m+8+j]+(i===3?f[m+12+j]:0);
      for (let j=0;j<4;j++)
        projection[i+4*j]=projection[16+i]*f[m+16+j]+projection[20+i]*f[m+20+j]+
          projection[24+i]*f[m+24+j]+(i===3?f[m+28+j]:0);
    }
    for (let i=0;i<28;i++) if (!Number.isFinite(projection[i])) return false;
    return true;
  }

  // The rigid depth shaders use only position and, for alpha-tested
  // strips, UV0. Check both the declaration and the full index range.
  // Keep the retained stream separate from the game's circular buffer.
  function face(row,vb,ib) {
    const p=row.packet,data=row.data;
    if (!retain || !valid(data,80) || get(data)!==0xa3e8d8 || get(data+44)!==(vb?0x80000001:0x80010001) ||
        p.stride!==72 || p.offset!==0 || p.streams || !p.strip || p.indexSize!==2 ||
        p.start!==0 || (get(data+64)&65535)!==p.primitives || (get(data+68)&65535)!==1) return false;
    const n=get(data+8)&65535,pos=get(data+28),uv=get(data+40),idx=get(data+76);
    const length=2*(p.primitives+2),alpha=row.pass===7;
    if (!n || n>1024 || !valid(pos,n*12) || (alpha && !valid(uv,n*8)) ||
        !valid(idx,length) || !p.vs.result.reflection.inputs?.length) return false;
    if (vb) {
      if (!ib || ib.offset || ib.bytes.length<length || vb.offset!==p.base*72 ||
          vb.bytes.length!==n*72 || vb.bytes.byteOffset%4) return false;
      for (const {usage,usageIndex} of p.vs.result.reflection.inputs) {
        const element=p.elements.find(e=>e[4]===usage && e[5]===usageIndex);
        if (!element || element[0] || element[3] || usageIndex ||
            !(usage===0 && element[1]===0 && element[2]===2 ||
              alpha && usage===5 && element[1]===40 && element[2]===1)) return false;
      }
      if (row.index?.length!==length) row.index=new Uint8Array(length);
      row.index.set(ib.bytes.subarray(0,length));
      if (row.vertices?.length!==n*18) {
        row.vertices=new Uint32Array(n*18);
        row.bytes=new Uint8Array(row.vertices.buffer);
      }
    }
    if (!vb && indicesByBuffer.get(p.indices.buffer)!==row.index) return false;
    if (!row.vertices || row.vertices.length!==n*18 || row.index.length!==length) return false;
    const indices=new Uint16Array(mem.buffer,mem.byteOffset+idx,length/2);
    for (let i=0;i<indices.length;i++) {
      const value=indices[i];
      if (value>=n || value!==(row.index[2*i]|row.index[2*i+1]<<8)) return false;
    }
    const target=row.vertices;
    const actual=vb && new Uint32Array(vb.bytes.buffer,vb.bytes.byteOffset,n*18);
    for (let i=0;i<n;i++) {
      const at=18*i;
      for (let j=0;j<3;j++) target[at+j]=mem[pos/4+3*i+j];
      if (alpha) for (let j=0;j<2;j++) target[at+10+j]=mem[uv/4+2*i+j];
      if (actual && (actual[at]!==target[at] || actual[at+1]!==target[at+1] ||
          actual[at+2]!==target[at+2] || (alpha &&
          (actual[at+10]!==target[at+10] || actual[at+11]!==target[at+11])))) return false;
    }
    return true;
  }
  function record(row,p,uploads) {
    row.ready=false;
    row.packet.color=p.color;
    source=row;
    if (!project(row)) return;
    const start=row.skinned?4:0;
    for (let i=0;i<28;i++) if (projection[i]!==row.values[start+i]) return;
    if (row.skinned) row.ready=!row.dynamic && skin.fill(row,true);
    else if (row.dynamic) {
      const vb=uploads.get(p.vertices.buffer);
      row.ready=!!vb && face(row,vb,uploads.get(p.indices.buffer));
      if (row.ready) indicesByBuffer.set(p.indices.buffer,row.index);
    } else row.ready=row.pass===6 && valid(row.data,48) && get(row.data+44)===1;
  }
  function replay(row) {
    const p=row.packet,q=source?.packet;
    if (!row.ready || !q || source===row || row.draws!==(row.second?2:1) ||
        source.lights[0]!==row.lights[0] || !project(row)) return false;
    let packet=p;
    if (row.skinned) {
      if (row.dynamic || !skin.fill(row,false) || (row.second && !skin.fill(row,false,true))) return false;
    } else if (row.dynamic) {
      if (!face(row)) return false;
      const vertices=retain(row.bytes);
      if (!vertices) return false;
      packet={...p,vertices,base:0,offset:vertices.offset};
    } else if (get(row.data+44)!==1) return false;
    row.values.set(projection,row.skinned?4:0);
    packet.color=q.color;
    p.constants.ps.F.set(q.constants.ps.F);
    if (draw(packet)!==0) return false;
    if (row.second) {
      const next=row.second;
      next.color=q.color;
      next.constants.vs.F.set(p.constants.vs.F.subarray(0,672));
      next.constants.ps.F.set(p.constants.ps.F);
      if (draw(next)!==0) row.packet=undefined;
    }
    hits++;
    if (row.dynamic) {
      // Match the completed upload. The face controller marks the
      // position dirty again on its next update.
      mem[row.data/4+11]&=~0x10000;
      faces++;
    }
    return true;
  }
  return {record,replay,mutate,reset(){source=undefined;},stats:()=>({casters:hits,faces})};
}
