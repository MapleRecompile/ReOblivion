// Opening-cell hot loops. Both queries read the current guest inputs,
// including moving bodies and the plane mask inherited from the parent.
export function prisonQueries({mem,get,valid}) {
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length),round=Math.fround;
  // hkConvexVerticesShape::getSupportingVertex (0x808880). The SSE
  // comparison selects the last maximum in a four-lane group, but
  // only replaces the winning group on a strict improvement.
  function support(cpu) {
    const sp=cpu[4],shape=cpu[1];
    if (!valid(sp,12) || !valid(shape,56) || (get(shape)!==0xa4850c && get(shape)!==0xa4f134)) return false;
    const p=get(shape+48),count=get(shape+52),dir=get(sp+4),out=get(sp+8);
    if (!count || count>128 || p%16 || !valid(p,count*48) || !valid(dir,12) || !valid(out,16)) return false;
    const x=f[dir/4],y=f[dir/4+1],z=f[dir/4+2];
    let best=-3.4028234663852886e38,winner=-1;
    for (let i=0;i<count;i++) {
      let max=-Infinity,lane=0;
      for (let j=0;j<4;j++) {
        const k=p/4+12*i+j;
        const d=round(round(round(x*f[k])+round(y*f[k+4]))+round(z*f[k+8]));
        if (!Number.isFinite(d)) return false;
        if (d>=max) {max=d;lane=j;}
      }
      if (max>best) {best=max;winner=4*i+lane;}
    }
    if (winner<0) return false;
    const at=p/4+12*(winner>>>2)+(winner&3);
    mem[out/4]=mem[at];
    mem[out/4+1]=mem[at+4];
    mem[out/4+2]=mem[at+8];
    mem[out/4+3]=cpu[0]=0x3f000000|winner;
    cpu[8]=get(sp);
    cpu[4]=sp+12;
    return true;
  }
  // 0x868150 / 0x4763a0. A child inherits its parent's plane
  // mask. Test every enabled plane, even after the first rejection.
  function planes(owner,start,mask,commit) {
    const x=f[start],y=f[start+1],z=f[start+2],r=f[start+3];
    let inside=1;
    for (let i=0;i<6;i++) {
      if (!(mask&(1<<i))) continue;
      const k=owner/4+84+4*i;
      const d=z*f[k+2]+y*f[k+1]+x*f[k]-f[k+3];
      if (!Number.isFinite(d)) return -1;
      if (d<=-r) inside=0;
      else if (d>=r) mask&=~(1<<i);
    }
    if (commit) mem[owner/4+108]=mask;
    return inside;
  }
  function point(node,start) {
    const k=node/4+92,dx=f[k]-f[start],dy=f[k+1]-f[start+1],dz=f[k+2]-f[start+2];
    const radius=f[node/4+167];
    if (!Number.isFinite(dx+dy+dz+radius)) return -1;
    return Math.sqrt(dz*dz+dy*dy+dx*dx)-f[start+3]<radius?1:0;
  }
  // 0x86ab43 visits siblings with the original mask. On a miss only,
  // advance the saved index past other misses, stopping before the
  // next visible object (which may invoke arbitrary callbacks).
  function siblings(sp,owner,obj,mask) {
    if (!valid(sp,60) || get(sp+52)!==0x86ab76 || get(sp+56)!==obj ||
        get(sp+48)!==owner || get(sp+8)!==mask || !get(0xb4f240)) return;
    const parent=get(sp+4);
    if (!valid(parent,0x20c) || get(parent)!==0xa3af90) return;
    const list=get(parent+0x204),count=get(parent+0x208)>>>16;
    let i=get(sp+40);
    if (i>=count || count>512 || !valid(list,count*4) || get(list+4*i)!==obj) return;
    while (i+1<count) {
      const next=get(list+4*(i+1));
      if (next) {
        if (!valid(next,0x118)) break;
        const at=next/4+66,r=f[at+3];
        if (r!==0 && !(get(next+0x100)&1) &&
            (!(r>0) || !Number.isFinite(r) || planes(owner,at,mask,false)!==0)) break;
      }
      i++;
    }
    mem[sp/4+10]=i;
  }
  // 0x864ac7 walks the lights for one object. An out-of-range
  // light acquires and immediately releases the same reference.
  // Advance EBP over consecutive misses, retaining the current
  // reference for the guest's cleanup. Stop before a callback.
  function rejectedLights(cpu,sp,obj,start) {
    if (!valid(sp,80) || get(sp+60)!==0x98e848 || get(sp+64) ||
        get(sp+72)!==obj || get(sp+76)!==cpu[1] || get(cpu[1]+4)<=1 ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0 ||
        get(0x9fef58)!==0x400184) return;
    let link=cpu[5];
    for (let i=0;i<64 && valid(link,12);i++) {
      const owner=get(link+8),next=get(link);
      if (!valid(owner,0x1b4) || next===link || (next && !valid(next,12))) break;
      const node=get(owner+0x100);
      if (!valid(node,0x2a0) || get(node)!==0x9fef54 ||
          !get(node+4) || get(node+4)>=0x7fffffff) break;
      if (get(owner+0x14c)) {
        const mask=get(owner+0x1b0);
        if (planes(owner,start,mask,false)!==0) break;
        planes(owner,start,mask,true);
      } else if (point(node,start)!==0) break;
      cpu[5]=link=next;
    }
  }
  // At the type query, 0x868150 has saved ESI and EBX. Its two
  // callers consume only AL. Keep their cleanup and refcounts intact.
  function light(cpu) {
    const sp=cpu[4],owner=cpu[3],node=cpu[1];
    if (!valid(sp,40) || get(sp)!==0x868170 ||
        !valid(owner,0x1b4) || cpu[6]!==node || get(sp+36)!==node ||
        !valid(node,0x2a0) || get(node)!==0x9fef54 || get(owner+0x100)!==node) return false;
    const obj=get(sp+32),ret=get(sp+28);
    if (!valid(obj,0x118) || (ret===0x86aabd?cpu[5]!==owner:ret!==0x864af7 || get(sp+4)!==owner)) return false;
    const start=obj/4+66,x=f[start],y=f[start+1],z=f[start+2],r=f[start+3];
    if (!(r>0) || !Number.isFinite(x+y+z+r)) return false;
    const mask=get(owner+0x1b0),frustum=get(owner+0x14c);
    const inside=frustum?planes(owner,start,mask,true):point(node,start);
    if (inside<0) return false;
    if (!inside && frustum && ret===0x86aabd) siblings(sp,owner,obj,mask);
    if (!inside && ret===0x864af7) rejectedLights(cpu,sp,obj,start);
    cpu[0]=inside;
    cpu[6]=get(sp+4);
    cpu[3]=get(sp+8);
    cpu[4]=sp+40;
    cpu[8]=ret;
    return true;
  }
  // NiCullingProcess::Process (0x7088c0) orders the camera dot
  // product Z,X,Y. Unlike the light test, a tangent rejects the
  // object immediately and the parent mask survives the call.
  function outside(owner,obj,mask) {
    const at=obj/4+66,x=f[at],y=f[at+1],z=f[at+2],r=f[at+3];
    if (!(r>=0) || !Number.isFinite(x+y+z+r)) return false;
    for (let i=0;i<6;i++) {
      if (!(mask&(1<<i))) continue;
      const k=owner/4+11+4*i;
      const d=z*f[k+2]+x*f[k]+y*f[k+1]-f[k+3];
      if (!Number.isFinite(d)) return false;
      if (d<=-r) return true;
    }
    return false;
  }
  // 0x701370 walks the children. Advance ESI across empty, hidden
  // or rejected siblings only. Stop before any OnVisible callback.
  function cull(cpu) {
    const sp=cpu[4],owner=cpu[1],parent=cpu[7];
    if (!valid(sp,8) || get(sp)!==0x701383 || !valid(owner,144) ||
        get(owner)!==0xa3b66c || cpu[3]!==owner || !valid(parent,0x20c)) return false;
    const obj=get(sp+4),mask=get(owner+0x8c),list=get(parent+0x204),count=get(parent+0x208)>>>16;
    let i=cpu[6];
    if (!mask || mask>63 || i>=count || count>1024 || !valid(list,count*4) ||
        get(list+4*i)!==obj || !valid(obj,0x118) || !outside(owner,obj,mask)) return false;
    while (i+1<count) {
      const next=get(list+4*(i+1));
      if (next && (!valid(next,0x118) || (!(get(next+0x100)&1) && !outside(owner,next,mask)))) break;
      i++;
    }
    cpu[6]=i;
    cpu[8]=0x701383;
    cpu[4]=sp+8;
    return true;
  }
  // 0x86a870 checks the same material hierarchy twice, then obtains
  // the same property twice via 0x405060. Both temporary references
  // are released before the first virtual call on the shader.
  function material(cpu) {
    const sp=cpu[4],mat=cpu[1];
    if (!valid(sp,72) || get(sp)!==0x850796 || get(sp+8)!==0x86a89e ||
        get(sp+56)!==0x98edf8 || get(sp+64)!==0x86abab ||
        !valid(mat,8) || get(mat)!==0xa59730 || cpu[6]!==mat || cpu[3] ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return;
    const obj=get(sp+4);
    if (obj!==get(sp+12) || obj!==get(sp+68) || !valid(obj,0x214) ||
        (get(obj)!==0xa3e100 && get(obj)!==0xa3e830) || get(obj+0x210)!==mat) return;
    const property=get(obj+0x200);
    if (!valid(property,28) || !get(property+4) || get(property+4)>=0x7fffffff) return;
    let first=false,second=false,type=0xb5173c;
    for (let n=0;n<16 && valid(type,8);n++,type=get(type+4)) {
      if (type===0xae7224) first=true;
      if (type===0xae6f24) second=true;
      if (first && second) {
        mem[sp/4+8]=mem[sp/4+17]=property;
        cpu[6]=obj;
        cpu[7]=property;
        cpu[3]=get(property+24);
        cpu[0]=get(property+4);
        cpu[4]=sp+16;
        cpu[8]=0x86a92d;
        return;
      }
    }
  }
  // 0x65e310 scans the low-process actor list. For actors whose last
  // update is less than an hour old, the common branch only reads the
  // clock and two virtual properties. Stop before any actor that might
  // need an update, a callback, or a list change. Leave the last matching
  // iteration to the guest to reproduce its stack stores and FP flags.
  let skipped=0;
  function actors(cpu,marker) {
    const sp=cpu[4],clock=get(0xad5070);
    if (!valid(sp,40) || get(sp)!==0x65e3b3 || cpu[1]!==cpu[6] || get(cpu[6])!==cpu[0] ||
        get(0xa2e994)!==0x632e30 || get(0xa2e9b4)!==0x61bb10 ||
        get(sp+20)>>>24 || get(sp+36) || !valid(clock,40) || f[0x9f0cd8/4]!==-1 ||
        f[0x9eb4e0/4]!==1 || f[0xa60f94/4]!==0) return;
    const now=f[clock/4+9];
    if (!(now>=0 && now<24)) return;
    let obj=cpu[6],link=cpu[7];
    for (let i=0;i<128;i++) {
      const table=get(obj);
      if (!valid(obj,92) || (table!==0xa2c51c && table!==0xa2d9ac) || (get(obj+8)&0x200820) ||
          get(table+0x1f0)!==marker || get(table+0x170)!==0x7ff0e0 || get(table+0x190)!==0x775f20) break;
      const base=get(obj+28),process=get(obj+88);
      if (!valid(base,44) || (get(base+40)&512) || !valid(process,24) ||
          get(process)!==0xa2e98c) break;
      const then=f[process/4+5];
      if (!(then>=0 && then<=now && now-then<1)) break;
      if (i) {
        cpu[0]=table;
        cpu[1]=cpu[6]=obj;
        cpu[2]=get(obj+8)>>>11;
        cpu[7]=link;
        skipped++;
      }
      if (!valid(link,8)) break;
      obj=get(link);
      link=get(link+4);
    }
  }
  return {light,support,cull,material,actors,skipped:()=>skipped};
}
