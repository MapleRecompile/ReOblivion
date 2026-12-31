// Arithmetic shared by NiNode::UpdateDownwardPass and NiSkinInstance.
// Keep TES4's order of additions and its intermediate single-precision
// stores (0x716f30 / 0x7170c0 / 0x532410).
const round=Math.fround;
function transform(m,i,v,j,out,k) {
  const x=v[j],y=v[j+1],z=v[j+2],s=m[i+12];
  out[k]=s*round(m[i+2]*z+m[i+1]*y+m[i]*x)+m[i+9];
  out[k+1]=round(s*round(m[i+5]*z+m[i+3]*x+m[i+4]*y))+m[i+10];
  out[k+2]=round(s*round(m[i+8]*z+m[i+6]*x+m[i+7]*y))+m[i+11];
}
function rotate(a,i,b,j,out,k) {
  for (let n=0;n<3;n++) {
    const x=b[j+n],y=b[j+3+n],z=b[j+6+n];
    const u=a[i]*x,v=a[i+1]*y,w=a[i+2]*z;
    out[k+n]=n===0?v+u+w:w+u+v;
    out[k+n+3]=a[i+5]*z+a[i+4]*y+a[i+3]*x;
    out[k+n+6]=a[i+8]*z+a[i+6]*x+a[i+7]*y;
  }
}
export function compose(a,i,b,j,out,k) {
  rotate(a,i,b,j,out,k);
  transform(a,i,b,j+9,out,k+9);
  out[k+12]=a[i+12]*b[j+12];
}
export function skinTransform(f,root,data,inverse,model) {
  const m=root/4+83;
  if (!f[m+12]) return false;
  for (let i=0;i<9;i++) inverse[i]=f[m+3*(i%3)+Math.floor(i/3)];
  inverse[12]=1/f[m+12];
  for (let i=0;i<3;i++) {
    const x=-inverse[3*i]*f[m+9],y=-inverse[3*i+1]*f[m+10],z=-inverse[3*i+2]*f[m+11];
    inverse[i+9]=round(i?z+x+y:z+y+x)*inverse[12];
  }
  compose(f,data/4+3,inverse,0,model,0);
  return true;
}
// 0x749d40 expands an enclosing sphere in child order.
function merge(a,i,b,j,epsilon) {
  const x=round(a[i]-b[j]),y=round(a[i+1]-b[j+1]),z=round(a[i+2]-b[j+2]);
  const d2=round(x*x+z*z+y*y),delta=b[j+3]-a[i+3],dr=round(delta);
  if (delta*dr>=d2) {
    if (dr>=0) for (let n=0;n<4;n++) a[i+n]=b[j+n];
    return;
  }
  const d=Math.sqrt(d2);
  if (d>epsilon) {
    const s=(d-dr)/(2*d);
    a[i]=x*s+b[j];
    a[i+1]=round(y*s)+b[j+1];
    a[i+2]=round(z*s)+b[j+2];
  }
  a[i+3]=(d+a[i+3]+b[j+3])*0.5;
}

export function prisonBounds({mem,get,valid}) {
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const inverse=new Float32Array(13),model=new Float32Array(13);
  const sphere=new Float32Array(4),next=new Float32Array(4);
  function move(m,i,v,j,out) {
    transform(m,i,v,j,out,0);
    out[3]=m[i+12]*v[j+3];
  }
  // 0x767d10 transforms each bone's sphere, merges in world space,
  // then maps the result back through the skeleton root.
  function skinBounds(skin) {
    if (!valid(skin,24)) return false;
    const data=get(skin+8),root=get(skin+16),bones=get(skin+20);
    if (!valid(data,72) || !valid(root,0x180)) return false;
    const count=get(data+64),records=get(data+68);
    if (!count || count>128 || !valid(bones,4*count) || !valid(records,76*count)) return false;
    for (let i=0;i<count;i++) {
      const bone=get(bones+4*i);
      if (!valid(bone,0x180)) return false;
      move(f,bone/4+83,f,records/4+19*i+13,i?next:sphere);
      if (i) merge(sphere,0,next,0,f[0xad0e74/4]);
    }
    if (!skinTransform(f,root,data,inverse,model)) return false;
    move(model,0,sphere,0,next);
    return true;
  }
  function shape(obj) {
    if (!valid(obj,0x210) || (get(obj)!==0xa3e100 && get(obj)!==0xa3e830)) return false;
    const skin=get(obj+0x20c),data=get(obj+0x208);
    if (skin ? !skinBounds(skin) : !valid(data,28)) return false;
    move(f,obj/4+83,skin?next:f,skin?0:data/4+3,sphere);
    for (let i=0;i<4;i++) if (!Number.isFinite(sphere[i])) return false;
    const at=obj/4+66;
    if (mem[obj/4+64]&128) {
      for (let i=0;i<4;i++) if (sphere[i]!==f[at+i]) mem[obj/4+64]&=~128;
    }
    f.set(sphere,at);
    return true;
  }
  // The ordinary node and both geometry classes use 0x706ab0.
  // The controller has already run. Only skip the collision callback
  // when its actual entry point and flags prove it returns immediately.
  function idle(ptr,base=false) {
    if (!ptr) return true;
    if (!valid(ptr,16) || !valid(get(ptr),84)) return false;
    const method=base?0x710940:get(get(ptr)+80);
    if (method!==0x710940 && method!==0x718f90) return false;
    const flags=get(ptr+12),mode=get(0xb4878c);
    if (mode===3 || !(flags&65) || (mode===2 && (flags&64))) return true;
    // 0x710970 checks whether the body is in a world (0x5f7740).
    // A detached body with blend >= 1 and mode != 1 returns without
    // calling the physics update at vtable + 0x64.
    if (method!==0x710940 || (flags&64) || !valid(ptr,32) || get(ptr+28)===1 ||
        get(0x9eb4e0)!==0x3f800000 || !(f[ptr/4+5]>=1)) return false;
    const body=get(ptr+16);
    if (!body) return true;
    if (!valid(body,12)) return false;
    const entity=get(body+8);
    return !entity || (valid(entity,12) && !get(entity+8));
  }
  // 0x475580 only updates properties with a nonempty controller list.
  function controlled(obj) {
    if (get(obj+12)) return true;
    let link=get(obj+0x184);
    for (let i=0;link;i++) {
      if (i>=16 || !valid(link,12)) return true;
      const property=get(link+8);
      if (!valid(property,16) || get(property+12)) return true;
      link=get(link);
    }
    return false;
  }
  function world(obj) {
    if (!valid(obj,0x194) || !idle(get(obj+0x190))) return false;
    const vt=get(obj);
    if (vt!==0xa3af90 && vt!==0xa3e100 && vt!==0xa3e830) return false;
    const parent=get(obj+0x104),local=obj/4+70;
    if (parent) {
      if (!valid(parent,0x180) || parent===obj) return false;
      compose(f,parent/4+83,f,local,f,local+13);
    } else mem.copyWithin(local+13,local,local+13);
    return true;
  }
  // 0x706ab0 can finish the parent transform even when the collision
  // object needs a real callback. Reconstruct the temporary matrix and
  // enter the original virtual call with its receiver and return frame.
  let callbacks=0,rotations=0;
  function collision(cpu) {
    const sp=cpu[4],obj=cpu[1];
    if (!valid(obj,0x194) || get(obj)!==0xa3af90 || cpu[7]!==obj ||
        !valid(sp-52,56) || (get(sp)!==0x7008e0 && get(sp)!==0x7009b5)) return false;
    const ptr=get(obj+0x190),parent=get(obj+0x104);
    if (!valid(ptr,16) || !valid(get(ptr),84) || !valid(parent,0x180) || parent===obj) return false;
    const method=get(get(ptr)+80);
    if (method!==0x710580 && method!==0x718f90 && method!==0x710940) return false;
    const world=obj/4+83;
    compose(f,parent/4+83,f,obj/4+70,f,world);
    // 0x710580 appends one extra rotation after 0x710940. Only
    // inline it when the latter is idle and the owner matches.
    if (method===0x710580 && valid(ptr,76) && get(ptr+8)===obj &&
        (!get(ptr+16) || idle(ptr,true))) {
      rotate(f,world,f,ptr/4+10,model,0);
      for (let j=0;j<9;j++) f[world+j]=model[j];
      cpu[8]=get(sp);
      cpu[4]=sp+4;
      rotations++;
    } else {
      mem.copyWithin(sp/4-13,world,world+13);
      cpu[0]=cpu[4]=sp-52;
      cpu[1]=ptr;
      cpu[2]=mem[world+9];
      cpu[8]=0x706afd;
      callbacks++;
    }
    return true;
  }
  // After the root's controller and transform, 0x7008e0 recursively
  // updates children and folds their nonempty bounds in list order.
  // Validate the entire subtree before changing a child. A controller,
  // collision callback, specialized node or skin needs the guest loop.
  let remaining;
  function eligible(obj,controllers,depth) {
    if (depth>32 || !valid(obj,0x20c)) return false;
    const count=get(obj+0x208)>>>16,children=get(obj+0x204);
    if ((remaining-=count)<0 || (count && !valid(children,count*4))) return false;
    for (let i=0;i<count;i++) {
      const child=get(children+4*i);
      if (!child) continue;
      if (!valid(child,0x210) || get(child+0x104)!==obj || !idle(get(child+0x190)) ||
          (controllers && controlled(child))) return false;
      const vt=get(child);
      if (vt===0xa3af90) {
        if (get(vt+0x60)!==0x7008c0 || (get(vt+0x74)!==0x400170 && get(vt+0x74)!==0x706ab0) ||
            !eligible(child,controllers,depth+1)) return false;
      } else if ((vt!==0xa3e100 && vt!==0xa3e830) || get(vt+0x60)!==0x6fd390 ||
                 (get(vt+0x74)!==0x706ab0 && get(vt+0x74)!==0x400170) || (get(vt+0x78)!==0x400168 && get(vt+0x78)!==0x741880) ||
                 get(child+0x20c) || !valid(get(child+0x208),28)) return false;
    }
    return true;
  }
  function descend(obj) {
    const count=get(obj+0x208)>>>16,children=get(obj+0x204),at=obj/4+66;
    f[at+3]=0;
    for (let i=0;i<count;i++) {
      const child=get(children+4*i);
      if (!child) continue;
      const b=child/4+66;
      compose(f,at+17,f,b+4,f,b+17);
      if (!(get(child)===0xa3af90?descend(child):shape(child))) return false;
      if (!f[b+3]) continue;
      if (!f[at+3]) mem.copyWithin(at,b,b+4);
      else merge(f,at,f,b,f[0xad0e74/4]);
    }
    return true;
  }
  function children(obj,controllers) {
    remaining=256;
    return eligible(obj,controllers,0) && descend(obj);
  }
  // 0x7006e0 propagates changed bounds to the root. 0x700b60
  // only folds existing child spheres. Commit after the last child
  // and let the original caller select the next parent method.
  let folded=0;
  function fold(obj) {
    if (!valid(obj,0x20c) || get(obj)!==0xa3af90 || get(0xa60f94)) return false;
    const count=get(obj+0x208)>>>16,children=get(obj+0x204);
    if (count>256 || (count && !valid(children,count*4))) return false;
    sphere[3]=0;
    for (let i=0;i<count;i++) {
      const child=get(children+4*i);
      if (!child) continue;
      if (!valid(child,0x118) || child===obj) return false;
      const b=child/4+66;
      if (f[b+3]===0) continue;
      if (!(f[b+3]>0) || !Number.isFinite(f[b]+f[b+1]+f[b+2]+f[b+3])) return false;
      if (!sphere[3]) for (let j=0;j<4;j++) sphere[j]=f[b+j];
      else merge(sphere,0,f,b,f[0xad0e74/4]);
    }
    if (!sphere[3]) f[obj/4+69]=0;
    else {
      if (!Number.isFinite(sphere[0]+sphere[1]+sphere[2]+sphere[3])) return false;
      f.set(sphere,obj/4+66);
    }
    folded++;
    return true;
  }
  return {shape,world,collision,children,fold,folded:()=>folded,callbacks:()=>callbacks,rotations:()=>rotations};
}
