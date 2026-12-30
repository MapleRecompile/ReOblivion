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
  let source,hits=0,faces=0,heads=0;
  const round=Math.fround;
  function project(row) {
    const m=(get(0xae8000)+0x980)/4,origin=0xae8004/4;
    const w=row.skinned?world:row.group.transform;
    if ((row.skinned && !skin.transform(row,w)) || !(w[12]>0) || !Number.isFinite(w[12]) ||
        f[m+3]!==0 || f[m+7]!==0 || f[m+11]!==0 || f[m+15]!==1) return false;
    for (let i=0;i<4;i++) {
      const x=i<3?round(w[i]*w[12]):row.skinned?w[9]:round(w[9]-f[origin]);
      const y=i<3?round(w[i+3]*w[12]):row.skinned?w[10]:round(w[10]-f[origin+1]);
      const z=i<3?round(w[i+6]*w[12]):row.skinned?w[11]:round(w[11]-f[origin+2]);
      for (let j=0;j<3;j++)
        projection[16+i+4*j]=x*f[m+j]+y*f[m+4+j]+z*f[m+8+j]+(i===3?f[m+12+j]:0);
      for (let j=0;j<4;j++)
        projection[i+4*j]=projection[16+i]*f[m+16+j]+projection[20+i]*f[m+20+j]+
          projection[24+i]*f[m+24+j]+(i===3?f[m+28+j]:0);
    }
    for (let i=0;i<28;i++) if (!Number.isFinite(projection[i])) return false;
    return true;
  }

  // The depth shaders need XYZ, XYZ + UV, or XYZ + weights and
  // packed bone indices. Keep only those words in the retained stream.
  // All three layouts are prefixes of the original declarations except
  // for the rigid UV which moves from offset 40 to 12.
  const position=[0,0,2,0,0,0];
  const layouts=[
    [position],
    [position,[0,12,1,0,5,0]],
    [position,[0,12,2,0,1,0],[0,24,4,0,2,0]]
  ];
  const words=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  function declaration(p,layout) {
    const inputs=p.vs.result.reflection.inputs;
    if (inputs?.length!==layout.length) return false;
    for (const [slot,offset,type,method,usage] of layout) {
      const e=p.elements.find(e=>e[4]===usage && !e[5]);
      if (!e || e[0]!==slot || e[1]!==(usage===5?40:offset) || e[2]!==type || e[3]!==method ||
          !inputs.some(i=>i.usage===usage && i.usageIndex===0)) return false;
    }
    return true;
  }
  function face(row,vb,ib) {
    const p=row.packet,data=row.data,head=row.skinned,alpha=row.pass===7;
    const stride=head?88:72,width=head?7:alpha?5:3;
    const layout=layouts[row.pass-6];
    if (!retain || !valid(data,80) || get(data)!==(head?0xa3f038:0xa3e8d8) ||
        (get(data+44)!==0x80000001 && get(data+44)!==0x80010001) ||
        p.stride!==stride || p.offset!==0 || p.streams || !p.strip || p.indexSize!==2 ||
        p.start!==0 || !p.primitives || p.primitives>16384) return false;
    const n=get(data+8)&65535,pos=get(data+28),uv=get(data+40),length=2*(p.primitives+2);
    if (!n || n>2048 || !valid(pos,n*12)) return false;
    let idx,map,weights,bones;
    if (head) {
      // NiSkinPartition has a separate vertex order and strip index list.
      // The fourth weight is implicit in the depth shader.
      const parts=get(row.skin+12),part=get(parts+12);
      if (!valid(parts,16) || get(parts+8)!==1 || !valid(part,44) ||
          (get(part+28)&65535)!==n || get(part+28)>>>16!==p.primitives ||
          get(part+32)>>>16!==1 || (get(part+36)&65535)!==4) return false;
      weights=get(part+8);map=get(part+12);bones=get(part+16);idx=get(part+20);
      if (!valid(weights,n*16) || !valid(map,n*2) || !valid(bones,n*4)) return false;
    } else {
      if ((get(data+64)&65535)!==p.primitives || (get(data+68)&65535)!==1 ||
          (alpha && !valid(uv,n*8))) return false;
      idx=get(data+76);
    }
    if (!valid(idx,length)) return false;
    if (vb) {
      if (!ib || ib.offset || ib.bytes.length<length || vb.offset!==p.base*stride ||
          vb.bytes.length!==n*stride || vb.bytes.byteOffset%4 || !declaration(p,layout)) return false;
      if (row.index?.length!==length) row.index=new Uint8Array(length);
      row.index.set(ib.bytes.subarray(0,length));
      if (row.vertices?.length!==n*width) {
        row.vertices=new Uint32Array(n*width);
        row.bytes=new Uint8Array(row.vertices.buffer);
      }
    } else if (indicesByBuffer.get(p.indices.buffer)!==row.index) return false;
    if (!row.vertices || row.vertices.length!==n*width || row.index.length!==length) return false;
    for (let i=0;i<length/2;i++) {
      const value=words[idx/2+i];
      if (value>=n || value!==(row.index[2*i]|row.index[2*i+1]<<8)) return false;
    }
    const target=row.vertices;
    const actual=vb && new Uint32Array(vb.bytes.buffer,vb.bytes.byteOffset,n*stride/4);
    for (let i=0;i<n;i++) {
      const at=width*i,index=head?words[map/2+i]:i;
      if (index>=n) return false;
      for (let j=0;j<3;j++) target[at+j]=mem[pos/4+3*index+j];
      if (alpha) {
        target[at+3]=mem[uv/4+2*i];
        target[at+4]=mem[uv/4+2*i+1];
      } else if (head) {
        for (let j=0;j<3;j++) target[at+3+j]=mem[weights/4+4*i+j];
        target[at+6]=mem[bones/4+i];
      }
      if (actual) for (let j=0;j<width;j++) {
        const src=stride/4*i+j+(alpha && j>=3?7:0);
        if (actual[src]!==target[at+j]) return false;
      }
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
    if (row.skinned && !skin.fill(row,true)) return;
    if (row.dynamic) {
      const vb=uploads.get(p.vertices.buffer);
      row.ready=!!vb && face(row,vb,uploads.get(p.indices.buffer));
      if (row.ready) indicesByBuffer.set(p.indices.buffer,row.index);
    } else row.ready=row.skinned || row.pass===6 && valid(row.data,48) && get(row.data+44)===1;
  }
  function replay(row) {
    const p=row.packet,q=source?.packet;
    if (!row.ready || !q || source===row || row.draws!==(row.second?2:1) ||
        source.lights[0]!==row.lights[0] || !project(row)) return false;
    let packet=p;
    if (row.skinned && (!skin.fill(row,false) || (row.second && !skin.fill(row,false,true)))) return false;
    if (row.dynamic) {
      if (!face(row)) return false;
      const vertices=retain(row.bytes);
      if (!vertices) return false;
      packet={...p,vertices,base:0,offset:vertices.offset,elements:layouts[row.pass-6],
        stride:row.skinned?28:row.pass===7?20:12};
    } else if (!row.skinned && get(row.data+44)!==1) return false;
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
      if (row.skinned) heads++;
      else faces++;
    }
    return true;
  }
  return {record,replay,mutate,reset(){source=undefined;},stats:()=>({casters:hits,faces,heads})};
}
