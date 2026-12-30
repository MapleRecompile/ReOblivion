// The renderer already shadows texture and sampler states. In the
// ordinary pass loop, check a whole descriptor against that shadow
// before entering the individual virtual setters. A changed state
// must run the original setter, including its D3D call.
export function prisonStates({get,valid,mem}) {
  const bytes=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
  const words=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  function same(manager,stage,op,value) {
    const slot=words[0xae7180/2+op];
    return slot>=8 || get(manager+0x920+64*stage+8*slot)===value;
  }
  function unchanged(manager,stage,desc,first) {
    for (let i=first;i<8;i++) {
      const value=bytes[desc+92+i]?get(desc+60+i*4):
        bytes[desc+44+i]?get(desc+12+i*4):undefined;
      if (value===undefined) continue;
      const op=words[0xae71c4/2+i];
      if (op>32 || !same(manager,stage,op,value)) return false;
    }
    return true;
  }
  function samplers(manager,stage,desc) {
    for (let i=0;i<5;i++) {
      const value=bytes[desc+164+i]?get(desc+144+i*4):
        bytes[desc+128+i]?get(desc+108+i*4):undefined;
      if (value===undefined) continue;
      const op=get(0xae716c+4*i);
      if (op>13) return false;
      const slot=words[0xae7150/2+op];
      if (slot<5 && get(manager+0xd20+40*stage+8*slot)!==value) return false;
    }
    return true;
  }
  // 0x6d64e0 unbinds unused stages and resets three stage states.
  // Entry is just after the first unbind. A live texture must still
  // go through SetTexture, including at sampler-only slots 8..15.
  function cleared(manager,first) {
    const count=get(0xaced40);
    if (get(0xae70f8)!==manager || get(0xa387b0)!==0x6e0080 ||
        get(0xaced38)!==8 || count<8 || count>16) return false;
    for (let i=first;i<count;i++) {
      if (get(manager+0xfa0+4*i)) return false;
      if (i<8 && (!same(manager,i,1,1) || !same(manager,i,4,1) || !same(manager,i,24,0))) return false;
    }
    return true;
  }
  // 0x6c4571 restores the coordinate index and transform flags. The
  // latter inherit only bit 8 of the descriptor's transform state.
  function restored(manager,pass,first) {
    if (get(0xae69d8)!==manager || get(0xaced38)!==8 || !valid(pass,48) ||
        get(pass)!==0xa3607c) return false;
    const count=get(pass+24),list=get(pass+36),slot=words[0xae7180/2+24];
    if (count>8 || (count && !valid(list,count*4))) return false;
    for (let i=first;i<8;i++) {
      if (!same(manager,i,11,i)) return false;
      let flags=0;
      const entry=i<count?get(list+4*i):0;
      if (entry && slot<8) {
        if (!valid(entry,16)) return false;
        const desc=get(entry+12);
        if (desc) {
          if (!valid(desc,100)) return false;
          if (bytes[desc+92+slot]) flags=get(desc+60+4*slot)&256;
          else if (bytes[desc+44+slot]) flags=get(desc+12+4*slot)&256;
        }
      }
      if (!same(manager,i,24,flags)) return false;
    }
    return true;
  }
  function stageState(cpu) {
    const sp=cpu[4],manager=cpu[1];
    if (!valid(sp,20) || !valid(manager,0x1000) || get(manager)!==0xa386d0 || get(sp+16)) return false;
    const stage=get(sp+4),op=get(sp+8);
    if (stage>=8 || op>32 || !same(manager,stage,op,get(sp+12))) return false;
    const ret=get(sp);
    if (ret===0x6d8132) {
      const desc=cpu[5],first=cpu[6];
      if (!valid(sp,64) || get(sp+36)!==0x6d823a || get(sp+40)!==stage ||
          get(sp+56)!==0x6d723e || get(sp+60)!==stage ||
          stage!==cpu[3] || first>=8 || !valid(desc,184) || get(sp+20)!==desc ||
          get(0xae71d4)!==manager || cpu[7]!==desc+12+4*first) return false;
      if (unchanged(manager,stage,desc,first+1)) {
        cpu[0]=0;
        cpu[5]=get(sp+28);
        if (get(0xa387a0)===0x6e03f0 && samplers(manager,stage,desc)) {
          cpu[7]=get(sp+44);
          cpu[6]=get(sp+48);
          cpu[3]=get(sp+52);
          cpu[4]=sp+64;
          cpu[8]=0x6d723e;
        } else {
          cpu[7]=get(sp+20);
          cpu[6]=get(sp+24);
          cpu[3]=get(sp+32);
          cpu[4]=sp+44;
          cpu[8]=0x6d823a;
        }
        return true;
      }
    } else if (ret===0x6d6516 && op===1 && stage===cpu[6] && valid(sp,28) &&
               get(sp+24)===0x6c46da && cleared(manager,stage)) {
      cpu[6]=get(sp+20);
      cpu[4]=sp+28;
      cpu[8]=0x6c46da;
      return true;
    } else if (ret===0x6c4584 && op===11 && stage===cpu[6] && !cpu[3] && valid(sp,40) &&
               get(sp+36)===0x6df0b7 && restored(manager,cpu[7],stage)) {
      cpu[6]=7;
      cpu[4]=sp+20;
      cpu[8]=0x6c45de;
      return true;
    } else if (ret!==0x6d7058 && ret!==0x6d6fa1 && ret!==0x6d6516 && ret!==0x6d652b &&
               ret!==0x6d6540 && ret!==0x6c4584 && ret!==0x6c45de) return false;
    cpu[4]=sp+20;
    cpu[8]=ret;
    return true;
  }
  return {stageState};
}
