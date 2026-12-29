// Shared by the isolated loop probe and the bounded real-driver comparison.
export const base=0x20000, flag=0xa55a0000, accept=0x708964, reject=0x70896c;
export const entry=0x7088f0;
export function planeInputs(reset,cpu,page,r,fields,g) {
  const put=(p,v)=>g.setUint32(p,v,true),flt=(p,v)=>g.setFloat32(p,v,true);
  return function init({mask=63,offset=0,watch=0,top=0,cw=0x23f,start=0,mode='mixed',bad='',
                 radius=1,plane=0,bits=0,seed=0}={}){
    reset(watch);cpu.fill(0x5a);page.fill(0x9b);
    const owner=base+128+offset,sphere=owner+512,maskAt=owner+140,p=owner+48;
    r.set([0x531b4321,start,0x62115544,sphere,0x12000,0x11223344,owner,p+start*16,entry,1,0,1,1,1,0,1]);
    fields.setUint32(208,top,true);
    fields.setUint16(212,cw,true);
    fields.setUint16(214,0xfd2a,true);
    fields.setUint16(216,0x95aa,true);
    // Plane order matches the translated code: z, x, y, offset.
    flt(sphere+0x108,1);flt(sphere+0x10c,2);flt(sphere+0x110,-1);flt(sphere+0x114,radius);
    for(let i=0;i<6;i++){
      const a=p+16*i;
      flt(a-4,1);flt(a,1);flt(a+4,2);
      flt(a+8,mode==='clear'?0:mode==='inside'?1:mode==='outside'&&i===plane?2:
        mode==='beyond'&&i===plane?4:i%2?1:-3);
    }
    if(mode==='cancel'){
      // (2**90 - 2**90) + 1. Regrouping the y product would lose
      // the exact tie at +radius and leave every mask bit unchanged.
      flt(sphere+0x108,-1);flt(sphere+0x10c,1);flt(sphere+0x110,1);
      for(let j=0;j<6;j++){
        const a=p+16*j;
        flt(a-4,2**90);flt(a,1);flt(a+4,2**90);flt(a+8,0);
      }
    }
    if(mode==='random'){
      const next=()=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed&0xff7fffff;};
      for(let j=0;j<24;j++) put(p-4+4*j,next());
      for(let j=0;j<4;j++) put(sphere+0x108+j*4,next());
    }
    put(maskAt,flag|mask);
    if(bad==='special') put(p+16*plane+4,bits);
    if(bad==='coordinate') put(sphere+0x10c,bits);
    if(bad==='late') put(p+88,bits);
    if(bad==='aliasPlane') r[7]=p+1;
    if(bad==='aliasSphere') r[3]=maskAt-0x108;
    if(bad==='sphere') r[3]=0x50000000;
    if(bad==='owner') r[6]=0x50000000;
    if(bad==='plane') r[7]=0x50000000;
    if(bad==='wrap') r[7]=0xfffffffc;
    if(bad==='index') r[1]=31;
    if(bad==='restart') r[8]=0x708901;
  };
}
