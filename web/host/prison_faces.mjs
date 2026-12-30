// TES4 1.0.228, rigid and single-partition face strips. 0x6d4240 takes two extra float3
// channels from NiAdditionalGeometryData (0x745910). Their buffers
// are independent, even on meshes where they happen to be adjacent.
export function prisonFaces({get,valid,mem,retain}) {
  const live=new WeakMap(),words=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  function channel(extra,i,n) {
    const desc=get(extra+20)+28*i,table=get(extra+32);
    if (!valid(desc,28) || !valid(table,8) || get(desc)!==2 || get(desc+4)!==3 || get(desc+8)!==12 ||
        get(desc+12)!==12*n || get(desc+16)!==12 || get(desc+20)!==i || get(desc+24)) return 0;
    const block=get(table+4*i),p=get(block+8);
    return valid(block,12) && get(block)===0xa3f898 && get(block+4)>=12*n && valid(p,12*n)?p/4:0;
  }
  function mutate(buffer,offset,bytes) {
    const index=live.get(buffer);
    if (!index) return;
    if (bytes && !offset && bytes.length===index.length) {
      let i=0;
      while (i<bytes.length && bytes[i]===index[i]) i++;
      if (i===bytes.length) return;
    }
    live.delete(buffer);
  }
  function build(row,verify) {
    const {packet:p,data,bytes,index}=row;
    const head=row.skinned,stride=head?88:72;
    if (!retain || !valid(data,80) || get(data)!==(head?0xa3f038:0xa3e8d8) || get(data+36) ||
        (get(data+44)!==0x80000001 && get(data+44)!==0x80010001) ||
        p.stride!==stride || p.start!==0 || !p.strip || p.indexSize!==2 || !p.primitives ||
        p.primitives>16384) return false;
    const n=get(data+8)&65535,extra=get(data+52);
    let ib,map,weights,bones;
    if (head) {
      const parts=get(row.skin+12),part=get(parts+12);
      if (!valid(row.skin,44) || !valid(parts,16) || get(parts+8)!==1 || !valid(part,44) ||
          (get(part+28)&65535)!==n || get(part+28)>>>16!==p.primitives ||
          get(part+32)>>>16!==1 || (get(part+36)&65535)!==4) return false;
      weights=get(part+8);map=get(part+12);bones=get(part+16);ib=get(part+20);
      if (!valid(weights,n*16) || !valid(map,n*2) || !valid(bones,n*4)) return false;
    } else {
      if ((get(data+64)&65535)!==p.primitives || (get(data+68)&65535)!==1) return false;
      ib=get(data+76);
    }
    const pos=get(data+28),normal=get(data+32),uv=get(data+40);
    if (!n || n>2048 || bytes.length!==stride*n || !valid(pos,12*n) || !valid(normal,12*n) ||
        !valid(uv,8*n) || !valid(extra,44) || get(extra)!==0xa01d6c || (get(extra+12)&65535)!==n ||
        get(extra+16)!==2 || get(extra+36)>>>16!==2 || !valid(ib,2*(p.primitives+2)) ||
        index.length<2*(p.primitives+2) || (!verify && live.get(p.indices.buffer)!==index)) return false;
    const tangent=channel(extra,0,n),bitangent=channel(extra,1,n);
    if (!tangent || !bitangent) return false;
    for (let i=0;i<p.primitives+2;i++) {
      const k=words[ib/2+i];
      if (k>=n || k!==(index[2*i]|index[2*i+1]<<8)) return false;
    }
    // 0x6dbaa0 supplies the same staging area on each dynamic lock.
    // There is no color array. Keep the four words left by the last
    // conversion, including when that mesh had a different stride.
    const manager=get(get(0xae8000)+0x8b0),ptr=get(manager+64);
    if (!valid(manager,256) || get(manager)!==0xa3824c || get(manager+72) ||
        get(manager+76) || get(manager+252) || get(manager+68)<bytes.length ||
        !valid(ptr,bytes.length)) return false;
    const scratch=ptr/4;
    const out=row.faceWords;
    if (!out || out.byteLength!==bytes.length) return false;
    // Only the geometric attributes follow the partition remap.
    // Weights and packed bone indices are already in partition order.
    for (let i=0,a=0;i<n;i++,a+=stride/4) {
      const k=head?words[map/2+i]:i,b=3*k,d=head?a+4:a;
      if (k>=n) return false;
      for (let j=0;j<3;j++) {
        out[a+j]=mem[pos/4+b+j];
        out[d+3+j]=mem[normal/4+b+j];
        out[d+12+j]=mem[tangent+b+j];
        out[d+15+j]=mem[bitangent+b+j];
      }
      if (head) {
        for (let j=0;j<3;j++) out[a+3+j]=mem[weights/4+4*i+j];
        out[a+6]=mem[bones/4+i];
      }
      for (let j=6;j<10;j++) out[d+j]=mem[scratch+d+j];
      out[d+10]=mem[uv/4+2*k];
      out[d+11]=mem[uv/4+2*k+1];
    }
    if (verify) {
      const actual=new Uint32Array(bytes.buffer);
      for (let i=0;i<out.length;i++) if (actual[i]!==out[i]) return false;
      live.set(p.indices.buffer,index);
    }
    row.scratch=scratch;
    return true;
  }
  const rigid=[[0,0,2,0,0,0],[0,12,2,0,3,0],[0,24,3,0,10,0],
    [0,40,1,0,5,0],[0,48,2,0,6,0],[0,60,2,0,7,0]];
  const skinned=[[0,0,2,0,0,0],[0,12,2,0,1,0],[0,24,4,0,2,0],[0,28,2,0,3,0],
    [0,40,3,0,10,0],[0,56,1,0,5,0],[0,64,2,0,6,0],[0,76,2,0,7,0]];
  function verify(row) {
    const layout=row.skinned?skinned:rigid;
    const p=row.packet;
    if (p.offset!==0 || p.streams || !p.elements || p.elements.length!==layout.length ||
        !layout.every((e,i)=>e.every((x,j)=>p.elements[i][j]===x))) return false;
    if (row.faceWords?.byteLength!==row.bytes.length) {
      row.faceWords=new Uint32Array(row.bytes.length/4);
      row.faceBytes=new Uint8Array(row.faceWords.buffer);
    }
    return build(row,true);
  }
  function prepare(row) {
    if (build(row,false)) return retain(row.faceBytes);
  }
  function commit(row,vertices) {
    mem.set(row.faceWords,row.scratch);
    mem[row.data/4+11]&=~0x10000;
    row.retained=vertices;
    row.wrapped=true;
  }
  return {mutate,verify,prepare,commit};
}
