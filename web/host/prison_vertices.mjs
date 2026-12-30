// TES4 1.0.228 NiDX9 vertex conversion table (0x6d6090). The shader
// declaration selects a destination format, then a source format. Only
// replace float copies and the four-byte blend-index packer.
const copy=0x6d3300,indices=0x6d4060;
const copyMarker=0x400178,indexMarker=0x40017c;

export function prisonVertices({get,valid,mem}) {
  const u16=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  const slots=[];
  function hook(install) {
    if (!install) {
      for (const {slot,marker,method} of slots) if (get(slot)===marker) mem[slot/4]=method;
      slots.length=0;
      return;
    }
    const root=get(0xae70a0);
    if (!valid(root,8)) return;
    const rows=get(root+4);
    if (!valid(rows,20)) return;
    for (let i=0;i<=4;i++) {
      const row=get(rows+4*i);
      if (!valid(row,16)) continue;
      const table=get(row+8),size=get(row+12)>>>16;
      if (size!==33 || !valid(table,size*4)) continue;
      const method=i===4?indices:copy,marker=i===4?indexMarker:copyMarker;
      const slot=table+4*(i===4?28:i+1);
      if (get(slot)!==method) continue;
      slots.push({slot,marker,method});
      mem[slot/4]=marker;
    }
  }
  function resume(cpu) {
    const pc=cpu[8],pack=pc===indexMarker;
    if (!pack && pc!==copyMarker) return false;
    cpu[8]=pack?indices:copy;
    const sp=cpu[4];
    if (!valid(sp,64) || get(sp)!==0x6d4533 || get(sp+4)!==sp+24) return true;
    // 0x6d4240 builds this descriptor in its stack frame. Both
    // converters return the number of attribute bytes (no padding).
    const a=sp+24,format=get(a+4)&65535,n=get(a+8)&65535,map=get(a+12);
    const src=get(a+16),bytes=get(a+20),stride=get(a+24),size=get(a+28);
    const step=get(a+32),dst=get(a+36);
    if (!n || n>16384 || step<size || step>256 || step%4 || !valid(dst,(n-1)*step+size)) return true;
    let out=dst/4;
    const advance=step/4;
    if (pack) {
      if (get(a)!==4 || format!==28 || size!==4 || stride!==4 || !valid(src,n*4)) return true;
      for (let i=0;i<n;i++,out+=advance) mem[out]=mem[src/4+i];
    } else {
      if (get(a)!==format-1 || format<1 || format>4 || bytes!==4*format || size!==bytes ||
          stride<bytes || stride>256 || stride%4 || !valid(src,map?65536*bytes:(n-1)*stride+bytes) ||
          (map && !valid(map,n*2))) return true;
      // The remap indexes tightly packed vectors with a uint16,
      // whereas the linear path can have a padded source stride.
      const base=src/4;
      // The facial meshes use tightly packed float3 attributes, with a
      // separate remap for skins. Keep both inner loops branch-free.
      if (format===3 && map) {
        for (let i=0;i<n;i++,out+=advance) {
          const offset=base+u16[map/2+i]*3;
          mem[out]=mem[offset];
          mem[out+1]=mem[offset+1];
          mem[out+2]=mem[offset+2];
        }
      } else if (format===3) {
        const delta=stride/4;
        for (let i=0,offset=base;i<n;i++,out+=advance,offset+=delta) {
          mem[out]=mem[offset];
          mem[out+1]=mem[offset+1];
          mem[out+2]=mem[offset+2];
        }
      } else for (let i=0;i<n;i++,out+=advance) {
        const offset=base+(map?u16[map/2+i]*format:i*(stride/4));
        mem[out]=mem[offset];
        if (format>1) mem[out+1]=mem[offset+1];
        if (format>2) mem[out+2]=mem[offset+2];
        if (format>3) mem[out+3]=mem[offset+3];
      }
    }
    cpu[0]=size*n;
    cpu[4]=sp+4;
    cpu[8]=0x6d4533;
    return true;
  }
  return {hook,resume};
}
