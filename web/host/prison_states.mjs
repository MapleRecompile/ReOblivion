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
  // 0x9343f0 moves flagged shader constants to the front by swapping
  // each one with the first unflagged slot. It does not preserve the
  // order of the displaced entries. Both sides are held by the array
  // throughout, and the temporary references cancel within the call.
  const callers=new Set([0x8b9351,0x8b93b5,0x8594c5,0x8594cf,0x859bc4,0x859bcc,0x859bd8,0x859c03,0x859c0b,
    0x87a1e4,0x85a058,0x85a424,0x85a42c,0x89ed4e,0x89ed56,0x89f4d9,0x89f4e1]);
  // 0x87a120 tail-calls the same sorter for landscape materials.
  const landscape=new Set([0x8b9cc5,0x8bba7c,0x8bab93]);
  function sortConstants(cpu,market=false) {
    const sp=cpu[4],map=cpu[1];
    if (!valid(sp,4) || (!callers.has(get(sp)) && !(market && landscape.has(get(sp)))) || !valid(map,28)) return false;
    const table=get(map);
    if (table!==0xa5d700 && table!==0xa5d7d0 && table!==0xa5e160) return false;
    const list=get(map+16),n=words[map/2+11];
    // Only dense, initialized maps. Preflight every entry before
    // mutating the first slot. A null, lazy initialization or final
    // release needs the full assignment operator at 0x9342b0.
    if (n<2 || n>256 || n>words[map/2+10] || n!==words[map/2+12] ||
        !valid(list,n*4) || !(get(0xb53d1c)&1) || get(0xb53d18) ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return false;
    const start=list/4,end=start+n;
    let hole=end;
    for (let i=start;i<end;i++) {
      const entry=mem[i];
      if (!valid(entry,12) || (entry<list+n*4 && entry+12>list) ||
          !get(entry+4) || get(entry+4)>0x7ffffffd || bytes[entry+8]>1) return false;
      if (hole===end && !bytes[entry+8]) hole=i;
    }
    for (let i=hole+1;i<end;i++) {
      const entry=mem[i];
      if (bytes[entry+8]) {
        mem[i]=mem[hole];
        mem[hole++]=entry;
      }
    }
    cpu[8]=get(sp);
    cpu[4]=sp+4;
    return true;
  }
  // The renderer shares a cooperative critical section. Only take the
  // read-only branch while both the Win32 and NiCriticalSection records
  // are idle. No callbacks or other guest threads can run in this lookup.
  function idle(lock) {
    return get(lock+4)===0xffffffff && !get(lock+8) && !get(lock+12) &&
      !get(lock+120) && !get(lock+124) && get(0x9eb06c)===0xc00160 &&
      get(0x9eb074)===0xc00180 && get(0x9eb0d0)===0xc002f0;
  }
  let textures=0,lookups=0;
  // 0x6dfae0 from the texture-stage loop. The two ordinary texture
  // classes return their existing D3D handle, provided the source has
  // already uploaded its mip chain. Never bypass creation or Update.
  function texture(cpu) {
    const sp=cpu[4],renderer=get(0xae8000);
    if (!valid(sp,40) || get(sp)!==0x6d7082 || get(sp+8)!==sp+30 ||
        get(sp+12)!==sp+31 || get(sp+16)!==sp+36 || !valid(renderer,0x8bc) ||
        get(renderer+0x8b8)!==cpu[1] || get(cpu[1])!==0xa386b8 || !idle(renderer+0x180)) return false;
    const source=get(sp+4),data=get(source+0x10c);
    if (!valid(source,0x194) || !valid(data,96)) return false;
    const table=get(data),handle=get(data+80),width=get(data+84),height=get(data+88);
    const ordinary=table===0xa36160 || table===0xa37c70;
    if (!handle || !width || !height || (width&(width-1)) || (height&(height-1)) ||
        (ordinary?!bytes[source+0x190]:table!==0xa36210 && table!==0xa384f0)) return false;
    bytes[sp+30]=bytes[sp+36]=0;
    bytes[sp+31]=ordinary && get(data+92)>1?1:0;
    cpu[0]=handle;
    cpu[4]=sp+20;
    cpu[8]=0x6d7082;
    textures++;
    return true;
  }
  // Both shader constant maps query the same named extra data on
  // the geometry. 0x6f1a10 uses an unsigned byte strcmp, advancing
  // the lower bound when the requested name sorts after the midpoint.
  function constants(cpu,market=false) {
    const sp=cpu[4],map=cpu[1];
    if (!valid(sp-16,64)) return false;
    const ret=get(sp);
    // Both outdoor stages pass EDI as the geometry argument. Reuse
    // the lookup only for the same NiObjectNET layout and idle lock.
    if ((ret!==0x6df0fc && ret!==0x6df13d && !(market && (ret===0x8b97ec || ret===0x8b98b2))) ||
        !valid(map,44) || (get(map)!==0xa5d700 && get(map)!==0xa5d7d0 && get(map)!==0xa5e160)) return false;
    const obj=get(sp+8),name=get(0xacee70);
    if (obj!==cpu[7] || !valid(obj,0x100) || !valid(name,64) || !idle(obj+0x80)) return false;
    const vt=get(obj);
    if (vt!==0xa3e100 && vt!==0xa3e830 && !(market && (vt===0xa3aec0 || vt===0xa5f540))) return false;
    const list=get(obj+16),n=words[obj/2+10];
    if (n>32 || (n && !valid(list,n*4))) return false;
    let lo=0,hi=n-1,found=0;
    while (lo<=hi) {
      const mid=(lo+hi)>>>1,entry=get(list+4*mid),key=get(entry+8);
      if (!valid(entry,12) || !valid(key,64)) return false;
      let i=0;
      while (i<64 && bytes[name+i] && bytes[name+i]===bytes[key+i]) i++;
      if (i===64) return false;
      if (bytes[name+i]<bytes[key+i]) hi=mid-1;
      else if (bytes[name+i]>bytes[key+i]) lo=mid+1;
      else {found=entry;break;}
    }
    // Recreate only the prologue. The original loop still evaluates
    // each shader callback and uploads its live constants.
    mem[sp/4-4]=cpu[6];
    mem[sp/4-3]=cpu[5];
    cpu[5]=mem[map/4+8]=get(sp+4);
    bytes[sp+4]=1;
    cpu[0]=found;
    cpu[6]=map;
    cpu[4]=sp-16;
    cpu[8]=0x933a22;
    lookups++;
    return true;
  }
  return {stageState,sortConstants,texture,constants,stats:()=>({textures,lookups})};
}
