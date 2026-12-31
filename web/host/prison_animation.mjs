export const neutralMarker=0x4001b8;

// TES4 1.0.228, NiMultiTargetTransformController::Update (0x4757e0).
// A single active interpolator with no key data returns its stored
// transform. Still normalize the live quaternion and apply it every time.
export function prisonAnimation({mem,get,valid,w:engine}) {
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const round=Math.fround,missing=0xff7fffff;
  let updates=0;
  function apply(cpu) {
    if (engine?.scene_animation && cpu.buffer===engine.memory.buffer && cpu.byteOffset===engine.regs()) {
      if (!engine.scene_animation()) return false;
      updates++;
      return true;
    }
    const sp=cpu[4],owner=cpu[7],obj=cpu[6],i=cpu[3];
    if (!valid(sp,84) || get(sp)!==0x475880 || get(sp+64)!==0x977a58 ||
        get(sp+68)!==0xffffffff || get(sp+72)!==0x475aa1 ||
        get(sp+4)!==obj+4 || cpu[1]!==obj+4 || get(sp+24)!==obj ||
        !valid(owner,72) || get(owner)!==0xa3c828 || !(get(owner+8)&8) ||
        i>=(get(owner+68)&65535) || cpu[5]!==48*i ||
        !valid(obj,0x14c) || get(obj)!==0xa3af90 || !(get(obj+256)&2) ||
        !get(obj+4) || get(obj+4)>=0x7fffffff || get(0x9eb078)!==0xc00190 ||
        get(0x9eb07c)!==0xc001a0) return false;
    const targets=get(owner+64),list=get(owner+60),blend=list+i*48;
    if (!valid(targets,4*(i+1)) || get(targets+4*i)!==obj || !valid(list,48*(i+1)) ||
        get(blend)!==0xa3d8b0 || get(0xa3d8fc)!==0x724350 ||
        (get(blend+12)&0xff0001)!==0x10001) return false;
    const source=get(blend+24),time=get(blend+32);
    if (!valid(source,48) || get(source)!==0xa423f8 || get(0xa42444)!==0x776430 ||
        get(source+44) || time===missing || !Number.isFinite(f[blend/4+8]) ||
        f[blend/4+8]===f[source/4+2] || get(source+28)===missing ||
        get(source+40)!==missing || get(0xa3dae0)!==missing ||
        get(0xa3a9dc)!==0x7f7fffff || get(0x9eb4e0)!==0x3f800000 ||
        get(0x9ebfb8) || get(0x9ebfbc)!==0x3ff00000) return false;
    // 0x724aa0 stores the reciprocal before scaling the four components.
    const q=source/4+6,a=f[q],b=f[q+1],c=f[q+2],d=f[q+3];
    const inv=round(1/Math.sqrt(a*a+b*b+c*c+d*d));
    if (!(inv>0) || !Number.isFinite(inv)) return false;
    const w=round(a*inv),x=round(b*inv),y=round(c*inv),z=round(d*inv);
    // Match the spills of 0x475480. yy, yz and zz stay on the x87 stack.
    const xx=round(2*x*x),xy=round(2*x*y),xz=round(2*x*z);
    const wx=round(2*w*x),wy=round(2*w*y),wz=round(2*w*z);
    const yy=2*y*y,yz=2*y*z,zz=2*z*z,m=obj/4+70;
    f[m]=1-(yy+zz);f[m+1]=xy-wz;f[m+2]=xz+wy;
    f[m+3]=xy+wz;f[m+4]=1-(xx+zz);f[m+5]=yz-wx;
    f[m+6]=xz-wy;f[m+7]=yz+wx;f[m+8]=1-(xx+yy);
    if (get(source+12)!==missing) mem.copyWithin(m+9,q-3,q);
    const flags=get(owner+8)&255;
    if (flags&64) f[m+12]=1;
    // Publish both timestamps and the caller's temporary transform.
    // The paired increment/decrement cannot invoke a destructor.
    mem[source/4+2]=time;
    mem[blend/4+2]=get(sp+76);
    const out=sp/4+7;
    mem.copyWithin(out,q-3,q+5);
    f[out+3]=w;f[out+4]=x;f[out+5]=y;f[out+6]=z;
    cpu[0]=get(obj+4);
    cpu[1]=((sp+40)&~255)|(flags>>>6);
    cpu[2]=obj+4;
    cpu[4]=sp+8;
    cpu[8]=0x47595a;
    updates++;
    return true;
  }
  // 0x5438ca restores neutral XYZ before accumulating the live morphs.
  // Preserve the original vertex stride and let the guest copy the last
  // vertex, set flags and mark the destination geometry dirty.
  let copies=0;
  function neutral(cpu) {
    const sp=cpu[4],mesh=cpu[1],obj=cpu[3],dest=cpu[6];
    if (!valid(sp,24) || get(sp)!==0x5438ca || cpu[0]!==mesh || cpu[7] ||
        !valid(mesh,16) || get(mesh)!==0xa2115c || cpu[2]!==0xa2115c || !valid(obj,524)) return false;
    const geometry=get(obj+520),source=get(mesh+12),step=get(sp+20);
    if (!valid(geometry,12) || step<12 || step>256 || step%4) return false;
    const n=(get(geometry+8)&65535)-1;
    if (n<1 || !valid(source,(n+1)*12) || !valid(dest,n*step+12) ||
        (source<dest+n*step+12 && dest<source+(n+1)*12)) return false;
    if (step===12) mem.copyWithin(dest/4,source/4,source/4+n*3);
    else for (let i=0,a=source/4,b=dest/4;i<n;i++,a+=3,b+=step/4) {
      mem[b]=mem[a];mem[b+1]=mem[a+1];mem[b+2]=mem[a+2];
    }
    mem[sp/4]=cpu[5]; // ret / push ebp
    cpu[0]=source+12*n;
    cpu[1]=geometry;
    cpu[2]=n+1;
    cpu[6]=dest+step*n;
    cpu[7]=n;
    cpu[8]=0x5438d7;
    copies++;
    return true;
  }
  // Both FaceGen loops perform the same weight lookup on every
  // iteration. Group runs of positive-zero words only. Always execute
  // the last zero in the guest to reproduce the FP status and locals.
  let zeros=0;
  function weights(cpu,expression) {
    const sp=cpu[4],face=cpu[5],state=cpu[1],i=cpu[7];
    const count=expression?16:13,bank=state+(expression?256:72);
    if (!valid(sp,8) || get(sp)!==(expression?0x5516f3:0x5514c3) ||
        get(sp+4)!==i || i+1>=count || !valid(face,644) ||
        !valid(get(face),160) || get(get(face)+156)!==0x895bd0 || get(face+640)!==state ||
        !valid(state,bank-state+20) || get(state)!==0xa202e4 || cpu[0]!==state || cpu[2]!==get(state) ||
        get(bank)!==0xa2059c || get(0xa205e4)!==0x542cb0 || get(bank+16)<count || get(0xa60f94)) return;
    const values=get(bank+12);
    if (!valid(values,4*count)) return;
    let next=i;
    while (next<count && mem[values/4+next]===0) next++;
    if (next>i+1) {
      cpu[7]=mem[sp/4+1]=next-1;
      zeros+=next-1-i;
    }
  }
  // FaceGen calls the same pair of methods for expression and speech
  // weights. The dense method adds deltas, the sparse one subtracts
  // the neutral pose first. Keep their different single-precision spills.
  let morphed=0;
  function morph(cpu,sparse) {
    const sp=cpu[4],shape=cpu[1],vt=sparse?0xa210c8:0xa210b8;
    if (!valid(sp,20) || (get(sp)!==0x55152d && get(sp)!==0x5516a0) ||
        !valid(shape,16) || get(shape)!==vt || cpu[0]!==shape || cpu[2]!==vt ||
        get(0xa60f94) || get(0x9eb4e0)!==0x3f800000) return false;
    const desc=get(sp+4),count=get(sp+8),weight=f[sp/4+4];
    if (!valid(desc,12) || !count || count>16384 || !(weight>0 && weight<=1)) return false;
    const dest=get(desc),step=get(desc+4),data=get(shape+4),size=get(shape+8);
    if (!size || size>16384 || step<12 || step>256 || step%4 ||
        !valid(dest,(count-1)*step+12)) return false;
    if (sparse) {
      const mesh=get(sp+12),start=get(shape+12);
      if (!valid(mesh,16) || !valid(get(mesh),88) ||
          !valid(data,size*4) || start>65536) return false;
      const method=get(get(mesh)+84);
      if (method!==0x7ff050 && !(get(mesh)===0xa2115c && method===neutralMarker)) return false;
      // Writes cannot alias the preflighted indices or neutral vertices.
      const base=get(mesh+12),length=12*Math.max(count,start+size),end=dest+(count-1)*step+12;
      if (!valid(base,length) || (base<end && dest<base+length) ||
          (data<end && dest<data+size*4)) return false;
      // Repeated indices accumulate in order. Reject the entire list
      // before touching a vertex if any destination is out of range.
      for (let i=0;i<size;i++) if (mem[data/4+i]>=count) return false;
      let dst;
      for (let i=0;i<size;i++) {
        const index=mem[data/4+i],a=base/4+3*index,b=base/4+3*(start+i);
        dst=(dest+index*step)/4;
        f[dst]+=round((f[b]-f[a])*weight);
        f[dst+1]+=(f[b+1]-f[a+1])*weight;
        f[dst+2]+=round(f[b+2]-f[a+2])*weight;
      }
      cpu[0]=base;
      cpu[1]=size;
      cpu[2]=mem[dst+2];
    } else {
      const n=Math.min(count,size);
      if (!valid(data,n*12) || (data<dest+(n-1)*step+12 && dest<data+n*12)) return false;
      for (let i=0,a=data/4,b=dest/4;i<n;i++,a+=3,b+=step/4) {
        f[b]+=weight*f[a];
        f[b+1]+=weight*f[a+1];
        f[b+2]+=round(weight*f[a+2]);
      }
      if (n>=4) mem[sp/4+1]=0;
      mem[sp/4+2]=n;
      cpu[0]=dest+n*step;
      cpu[2]=n%4?dest+(n-1)*step:n;
    }
    cpu[4]=sp+20;
    cpu[8]=get(sp);
    morphed++;
    return true;
  }
  return {apply,morph,neutral,weights,zeros:()=>zeros,copies:()=>copies,updates:()=>updates,morphed:()=>morphed};
}
