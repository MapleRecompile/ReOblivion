import {takeMarker} from './prison_lists.mjs';

// Opening-cell hot loops. Queries read the current guest inputs,
// including moving bodies and the plane mask inherited from the parent.
export function prisonQueries({mem,get,valid}) {
  const bytes=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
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
    skipLights(cpu,start);
  }
  function skipLights(cpu,start) {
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
  // A visible geometry leaf calls 0x86a870 directly when +8 returns
  // null and +16 returns this. In 0x8641f0 a mesh after the cursor is
  // moved immediately before it. Leave re-sorting and new links to the
  // material method, and always return through the parent's mask restore.
  let moved=0;
  function moveVisible(owner,obj) {
    const vt=get(obj);
    if ((vt!==0xa3e100 && vt!==0xa3e830) || !valid(obj,0x214) ||
        get(vt+8)!==0x818730 || get(vt+16)!==0x4cd130 ||
        !(get(owner+0xf4)&255) || get(owner+0xe4)!==0xa58d98 ||
        get(0xa59734)!==0x400198 || get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return false;
    const property=materialProperty(obj);
    if (!property || !standardShader(get(property+24))) return false;
    const list=owner+0xe4,cursor=get(owner+0x144),count=get(list+12);
    if (!valid(cursor,12) || !count || count>1024 || get(cursor+8)===obj) return false;
    const before=get(cursor+4);
    if (before ? !valid(before,12) || get(before)!==cursor : get(list+4)!==cursor) return false;
    let prev=cursor,link=get(cursor);
    for (let i=1;i<count && i<128 && link;i++) {
      if (!valid(link,12) || get(link+4)!==prev || link===cursor || link===before) return false;
      const next=get(link);
      if (get(link+8)===obj) {
        if (next ? !valid(next,12) || get(next+4)!==link || next===cursor : get(list+8)!==link) return false;
        mem[prev/4]=next;
        mem[next?next/4+1:list/4+2]=prev;
        mem[link/4]=cursor;
        mem[link/4+1]=before;
        mem[before?before/4:list/4+1]=link;
        mem[cursor/4+1]=link;
        moved++;
        return true;
      }
      prev=link;
      link=next;
    }
    return false;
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
    if (inside && ret===0x86aabd && cpu[7]===obj && cpu[3]===mask &&
        valid(sp,60) && get(sp+52)===0x86ab76 && get(sp+56)===obj &&
        moveVisible(owner,obj)) cpu[8]=0x86abac;
    return true;
  }
  // NiCullingProcess::Process (0x7088c0) orders the camera dot
  // product Z,X,Y. Unlike the light test, a tangent rejects the
  // object immediately and the parent mask survives the call.
  function cameraMask(owner,obj,mask) {
    const at=obj/4+66,x=f[at],y=f[at+1],z=f[at+2],r=f[at+3];
    if (!(r>=0) || !Number.isFinite(x+y+z+r)) return -2;
    for (let i=0;i<6;i++) {
      if (!(mask&(1<<i))) continue;
      const k=owner/4+11+4*i;
      const d=z*f[k+2]+x*f[k]+y*f[k+1]-f[k+3];
      if (!Number.isFinite(d)) return -2;
      if (d<=-r) return -1;
      if (d>=r) mask&=~(1<<i);
    }
    return mask;
  }
  // 0x494220 scans extra data backwards before testing the water plane.
  // Only the three known RTTI getters return constants without callbacks.
  // A negative result leaves the entire visit to the guest.
  let extraIndex,extraEntry;
  function reflected(owner,obj,esi) {
    extraIndex=0;extraEntry=esi;
    const n=get(obj+20)&65535,list=get(obj+16);
    if (n>32 || (n && !valid(list,n*4))) return -1;
    scan:for (let i=n-1;i>=0;i--) {
      const entry=get(list+i*4);
      extraIndex=i;extraEntry=entry;
      if (!entry) continue;
      if (!valid(entry,16) || !valid(get(entry),8)) return -1;
      const method=get(get(entry)+4);
      let type=method===0x4aa3b0?0xada818:method===0x729ee0?0xb48bbc:method===0x4b7700?0xb49480:0;
      if (!type) return -1;
      for (let j=0;type!==0xada818;j++) {
        if (j===8 || !valid(type,8)) return -1;
        type=get(type+4);
        if (!type) continue scan;
      }
      const ref=get(entry+12);
      if (!ref) break;
      if (!valid(ref,32) || !valid(get(ref),0x174) || get(get(ref)+0x170)!==0x7ff0e0) return -1;
      const base=get(ref+28);
      if (!valid(base,8)) return -1;
      const index=bytes[base+4]-18;
      if (index<0 || index>24) break;
      const selector=bytes[0x494318+index];
      if (selector>4) return -1;
      switch (get(0x494304+selector*4)) {
        case 0x49429b: if (!bytes[0xad9840]) return 0;break;
        case 0x4942ab: if (!bytes[0xad9798]) return 0;break;
        case 0x4942bb: if (!bytes[0xad9828]) return 0;break;
        case 0x4942cb: if (!bytes[0xad9814]) return 0;break;
        case 0x4942d4: break;
        default: return -1;
      }
      break;
    }
    if (bytes[0xad9774]) return 1;
    // 0x4763a0 evaluates Z,Y,X. A tangent on the negative side is out.
    const k=owner/4+36,p=obj/4+66,r=f[p+3];
    const d=f[k+2]*f[p+2]+f[k+1]*f[p+1]+f[k]*f[p]-f[k+3];
    if (!Number.isFinite(d) || !Number.isFinite(r) || r<0) return -1;
    return d<=-r?0:1;
  }
  // 0x701370 walks the children. Advance ESI across empty, hidden
  // or rejected siblings only. Stop before any OnVisible callback.
  function cull(cpu,reflection=false) {
    const table=reflection?0x9fb0b8:0xa3b66c;
    const sp=cpu[4],owner=cpu[1],parent=cpu[7];
    if (!valid(sp,8) || get(sp)!==0x701383 || !valid(owner,reflection?160:144) ||
        get(owner)!==table || cpu[3]!==owner || !valid(parent,0x20c)) return false;
    const obj=get(sp+4),mask=get(owner+0x8c),list=get(parent+0x204),count=get(parent+0x208)>>>16;
    let i=cpu[6];
    if ((!reflection && !mask) || mask>63 || i>=count || count>1024 || !valid(list,count*4) ||
        get(list+4*i)!==obj || !valid(obj,0x118)) return false;
    const visible=reflection?reflected(owner,obj,i):1;
    if (visible<0 || (visible && !mask)) return false;
    const remaining=visible?cameraMask(owner,obj,mask):-1;
    if (remaining===-2) return false;
    if (remaining>=0) {
      // Recreate 0x7088c0's four pushes and resume at its virtual
      // OnVisible call. The guest restores the parent mask on return.
      const depth=reflection?40:16;
      if (cpu[2]!==table || !valid(sp-depth,depth)) return false;
      let top=sp/4;
      if (reflection) {
        // The reflection visitor calls Process and returns via 0x4942fc.
        mem[--top]=owner;
        mem[--top]=cpu[5];
        mem[--top]=i;
        mem[--top]=parent;
        mem[--top]=obj;
        mem[--top]=0x4942fc;
      }
      mem[--top]=reflection?owner:cpu[5];
      mem[--top]=reflection?extraEntry:i;
      mem[--top]=reflection?obj:owner;
      mem[--top]=reflection?extraIndex:parent;
      mem[owner/4+35]=remaining;
      cpu[1]=6;
      cpu[3]=obj;
      cpu[4]=sp-depth;
      cpu[5]=mask;
      cpu[6]=owner;
      cpu[7]=owner+0x90;
      cpu[8]=0x708964;
      return true;
    }
    while (i+1<count) {
      const next=get(list+4*(i+1));
      if (next && !valid(next,0x118)) break;
      if (next && !(get(next+0x100)&1)) {
        const show=reflection?reflected(owner,next,i+1):1;
        if (show<0 || (show && cameraMask(owner,next,mask)!==-1)) break;
      }
      i++;
    }
    cpu[6]=i;
    cpu[8]=0x701383;
    cpu[4]=sp+8;
    return true;
  }
  // The light loop would take one reference, test the sphere and
  // release the reference immediately before branching on BL.
  function testLight(cpu,frame,owner,node) {
    if (get(frame+20)!==0x98e848 || get(frame+24)!==0xffffffff ||
        get(frame-16)!==owner || !valid(owner,0x1b4) || !valid(node,0x2a0) ||
        get(node)!==0x9fef54 || get(0x9fef58)!==0x400184) return false;
    const obj=get(frame+32),at=obj/4+66;
    if (!valid(obj,0x118) || !(f[at+3]>0) || !Number.isFinite(f[at+3])) return false;
    const inside=get(owner+0x14c)?planes(owner,at,get(owner+0x1b0),true):point(node,at);
    if (inside<0) return false;
    if (!inside) skipLights(cpu,at);
    cpu[0]=get(node+4);
    cpu[3]=(cpu[3]&0xffffff00)|inside;
    cpu[4]=frame;
    cpu[6]=owner;
    cpu[7]=node;
    cpu[8]=0x864b25;
    temporaries++;
    return true;
  }
  // 0x8675d8 computes attenuation for a point light. The common
  // zero branch takes three short-lived references. The first comparison
  // uses the unrounded sum of squares and the second reloads the spill.
  let outside=0;
  function dark(cpu,sp,frame,owner,node) {
    if (get(sp+8)!==owner || cpu[5]!==0xc001a0 || (cpu[3]&7) ||
        !valid(frame,0x110) || get(frame+0xf8)!==0xffffffff ||
        get(frame+0x10)>=40 || !valid(node,0x2a0) || get(node)!==0x9fef54 ||
        get(node+4)>=0x7ffffffe || get(0x9eb4e0)!==0x3f800000 || get(0xa60f94)) return false;
    const base=frame/4,k=node/4;
    const x=round(f[k+92]-f[base+65]),y=round(f[k+93]-f[base+66]),z=round(f[k+94]-f[base+67]);
    const sum=x*x+y*y+z*z,d2=round(sum),r=f[k+167],radius=f[base+18];
    if (!(r>0) || !Number.isFinite(d2+radius+r) ||
        !((Math.sqrt(sum)-radius)/r>1 && (Math.sqrt(d2)-radius)/r>1)) return false;
    f[base+14]=x;
    f[base+6]=d2;
    mem[base+5]=0;
    mem[base+23]=cpu[3];
    mem[base+30]=mem[base+42]=node;
    cpu[0]=get(node+4);
    cpu[1]=0;
    cpu[2]=frame+0x78;
    cpu[6]=node;
    cpu[7]=get(frame+0x44);
    cpu[4]=frame;
    cpu[8]=0x867836;
    outside++;
    temporaries+=3;
    return true;
  }
  // 0x6f1a10 looks up a name in a sorted array under a recursive lock.
  // Only fold an uncontended section with no callbacks. Re-enter at the
  // original success/failure epilogue to restore the nonvolatile registers.
  function lookup(cpu) {
    const sp=cpu[4],owner=cpu[6],lock=owner+128;
    if (!valid(sp,40) || get(sp)!==0x6f1a3f || !valid(owner,256) ||
        cpu[7]!==lock || get(sp+4)!==lock || get(sp+24)!==lock || get(sp+28)!==owner ||
        get(0x9eb06c)!==0xc00160 || get(0x9eb074)!==0xc00180 || get(0x9eb0d0)!==0xc002f0 ||
        get(lock) || get(lock+4)!==0xffffffff || get(lock+8) || get(lock+12) || get(lock+16) ||
        get(lock+120) || get(lock+124)) return false;
    const name=get(sp+36),list=get(owner+16),count=get(owner+20)&65535;
    if (name<65536 || name>=bytes.length || count>32767 || (count && !valid(list,4*count))) return false;
    let lo=0,hi=count-1,ecx=cpu[1],edx=1,found=-1;
    while (lo<=hi) {
      const i=(lo+hi)>>1,obj=get(list+4*i);
      if (!valid(obj,12)) return false;
      const key=get(obj+8);
      if (key<65536) return false;
      let j=0;
      while (j<256 && bytes[name+j] && bytes[name+j]===bytes[key+j]) j++;
      if (j===256 || name+j>=bytes.length || key+j>=bytes.length) return false;
      if (bytes[name+j]===bytes[key+j]) {found=i;break;}
      ecx=name+(j&~1);
      edx=(list&~255)|bytes[name+j];
      if (bytes[name+j]>bytes[key+j]) lo=i+1;
      else hi=i-1;
    }
    cpu[0]=0;
    cpu[1]=ecx;
    cpu[2]=edx;
    cpu[4]=sp+8;
    if (found>=0) cpu[7]=found;
    cpu[8]=found<0?0x6f1a6f:0x6f1afc;
    return true;
  }
  // 0x405060 / 0x405670 return a temporary smart pointer. Only
  // consume a pair if the caller releases it without any callback.
  // These sites have already stored the pointer in a caller local.
  let temporaries=0;
  function temporary(cpu) {
    const sp=cpu[4],frame=sp+24;
    if (!valid(sp,68)) return false;
    const ret=get(sp),site=get(sp+16);
    if ((ret!==0x405084 && ret!==0x405694) || get(sp+12) ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return false;
    const owner=cpu[1],out=cpu[6],offset=ret===0x405084?0x200:0x100;
    if (!valid(owner,offset+4) || !valid(out,4) || out!==get(sp+20)) return false;
    const value=get(owner+offset);
    if (!valid(value,8) || value+4!==get(sp+4) || get(out)!==value ||
        !get(value+4) || get(value+4)>=0x7fffffff) return false;
    if (ret===0x405084) {
      if (site===0x86a8b1 && out===frame+16 && get(sp+8)===owner && !cpu[3] &&
          valid(frame,56) && get(frame+40)===0x98edf8 && get(frame+52)===owner && valid(value,28)) {
        // 0x86a870 reads the same property again for its shader.
        mem[frame/4+13]=value;
        cpu[3]=get(value+24);
        cpu[6]=owner;
        cpu[7]=value;
        cpu[8]=0x86a92d;
        temporaries++;
      } else if (site===0x85d3e3 && out===frame+48 && valid(cpu[5],4) && get(cpu[5])===owner) {
        cpu[1]=out;
        cpu[6]=get(sp+8);
        cpu[7]=value;
        cpu[8]=0x85d3ee;
      } else if (site===0x900b97 && owner===cpu[5] && out===frame+124 &&
                 valid(frame,148) && valid(value,12) && get(value+4)<0x7ffffffe) {
        // Two outstanding copies until 0x900bf4 and 0x900c24.
        mem[frame/4+32]=value;
        mem[frame/4+36]=0xffffffff;
        cpu[3]=0;
        cpu[2]=value+4;
        cpu[5]=value;
        cpu[6]=get(sp+8);
        cpu[7]=mem[frame/4+25]=get(value+8);
        cpu[8]=0x900c3b;
        temporaries++;
      } else if (owner!==cpu[5]) return false;
      else if (site===0x85cbb1 && out===frame+40) {
        cpu[6]=cpu[7]=value;
        cpu[8]=0x85cbd7;
      } else if (site===0x87c4f9 && out===frame+24) {
        cpu[6]=get(sp+8);
        cpu[3]=cpu[7]=mem[frame/4+4]=value;
        cpu[8]=0x87c523;
      } else return false;
      if (site!==0x85d3e3) cpu[1]=0;
    } else if (site===0x8675e7 && out===frame+172) {
      return dark(cpu,sp,frame,owner,value);
    } else if (site===0x8ff436 && out===frame+16 && get(sp+8)===owner &&
               get(frame+24)===0x994037 && valid(value,0x29c)) {
      const k=value/4+164,base=0xb483f0/4;
      if (!Number.isFinite(f[k]+f[k+1]+f[k+2]+f[base]+f[base+1]+f[base+2])) return false;
      const same=f[k]===f[base] && f[k+1]===f[base+1] && f[k+2]===f[base+2];
      cpu[1]=cpu[7]=value;
      cpu[2]=value+4;
      cpu[3]=(cpu[3]&0xffffff00)|Number(same);
      cpu[6]=owner;
      cpu[8]=0x8ff49f;
    } else if (site===0x864ae0 && out===frame+36) {
      return testLight(cpu,frame,owner,value);
    } else if (site===0x87f93f && owner===cpu[7] && out===frame+16) {
      cpu[1]=0;
      cpu[3]=cpu[6]=value;
      cpu[8]=0x87f965;
    } else {
      // The four light iterators repeat the visibility test on the
      // selected light. Hidden lights continue at the original loop.
      if (owner!==cpu[7] || out!==frame+20 || get(frame+16) ||
          !valid(owner,0x11c) || (get(owner+0x118)&65535)===255 || !valid(value,0x104)) return false;
      let loop,end,filter=false;
      switch (site) {
        case 0x87f388: loop=0x87f3da; end=0x87f444; break;
        case 0x87f3fd: end=0x87f444; break;
        case 0x87f4b8: loop=0x87f513; end=0x87f586; filter=true; break;
        case 0x87f536: end=0x87f586; filter=true; break;
        case 0x87f5ef: loop=0x87f641; end=0x87f6ab; break;
        case 0x87f664: end=0x87f6ab; break;
        case 0x87f70f: loop=0x87f76a; end=0x87f7dd; filter=true; break;
        case 0x87f78d: end=0x87f7dd; filter=true; break;
        default: return false;
      }
      const hidden=(get(value+0x100)&1) || (filter && (get(owner+0xf4)&255)===1);
      const again=loop && hidden;
      cpu[1]=value+4;
      cpu[2]=again?1:2;
      cpu[3]=(cpu[3]&0xffffff00)|Number(hidden);
      cpu[6]=value;
      if (!again) mem[frame/4+4]=2;
      cpu[8]=again?loop:end;
    }
    cpu[0]=get(value+4);
    cpu[4]=frame;
    temporaries++;
    return true;
  }
  // 0x87ee60 ranks point lights by distance from the sphere's
  // surface divided by the light radius. Round before comparing.
  function rank(light,at) {
    if (!valid(light,0x104)) return NaN;
    const node=get(light+0x100);
    if (!valid(node,0x2a0) || !get(node+4) || get(node+4)>=0x7fffffff) return NaN;
    const k=node/4+92,r=f[node/4+167];
    const x=f[k]-f[at],y=f[k+1]-f[at+1],z=f[k+2]-f[at+2];
    return r>0 ? round((Math.sqrt(z*z+y*y+x*x)-f[at+3])/r) : NaN;
  }
  let inserted=0;
  // 0x8802e0 inserts the light in the shader's ordered list, then
  // 0x86a3a0 prepends the mesh to the light's list with one strong
  // reference. Preflight both allocations before changing either list.
  function insertLight(shader,owner,obj) {
    const lights=shader+0x200,objects=owner+0xe4,free=0xad7ef0;
    if (get(lights)!==0xa5a69c || get(objects)!==0xa58d98 ||
        get(0xa5a6a0)!==takeMarker || get(0xa58d9c)!==takeMarker ||
        get(0xad7f04)!==0xffffffff || get(0xad7f08) || get(0xad7f0c) ||
        get(0xad7f78) || get(0xad7f7c) || get(0x9eb06c)!==0xc00160 ||
        get(0x9eb074)!==0xc00180 || get(0x9eb0d0)!==0xc002f0 ||
        !get(obj+4) || get(obj+4)>=0x7ffffffe) return false;
    const head=get(objects+4),n=get(objects+12),count=get(lights+12);
    if (n>=1024 || count>16 || (n ? !valid(head,12) || get(head+4) || !valid(get(objects+8),12)
        : head || get(objects+8))) return false;
    const a=get(free),b=get(a),next=get(b);
    if (!valid(a,12) || !valid(b,12) || a===b || a===next || b===next ||
        (next && !valid(next,12)) || a===head || b===head) return false;
    const at=obj/4+66,score=rank(owner,at);
    if (!Number.isFinite(score)) return false;
    let link=get(lights+4),previous=0,before=0;
    for (let i=0;i<count;i++) {
      if (!valid(link,12) || link===a || link===b || get(link+4)!==previous) return false;
      const other=get(link+8);
      if (!other || other===owner) return false;
      if (!before) {
        const value=rank(other,at);
        if (!Number.isFinite(value)) return false;
        if (score<value) before=link;
      }
      previous=link;
      link=get(link);
    }
    if (link || previous!==get(lights+8)) return false;
    const after=before?get(before+4):previous;
    mem[free/4]=next;
    mem[a/4]=before;
    mem[a/4+1]=after;
    mem[a/4+2]=owner;
    mem[after?after/4:lights/4+1]=a;
    mem[before?before/4+1:lights/4+2]=a;
    mem[lights/4+3]=count+1;
    mem[shader/4+98]=0;
    mem[b/4]=head;
    mem[b/4+1]=0;
    mem[b/4+2]=obj;
    mem[head?head/4+1:objects/4+2]=b;
    mem[objects/4+1]=b;
    mem[objects/4+3]=n+1;
    mem[obj/4+1]++;
    inserted++;
    return true;
  }
  // 0x86a870 checks the same material hierarchy twice, then obtains
  // the same property twice via 0x405060. Both temporary references
  // are released before the first virtual call on the shader.
  function material(cpu) {
    const sp=cpu[4],mat=cpu[1];
    if (!valid(sp,72) || get(sp)!==0x850796 || get(sp+8)!==0x86a89e ||
        get(sp+56)!==0x98edf8 || (get(sp+64)!==0x86abab && get(sp+64)!==0x864b35) ||
        !valid(mat,8) || get(mat)!==0xa59730 || cpu[6]!==mat || cpu[3] ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return;
    const obj=get(sp+4);
    if (obj!==get(sp+12) || obj!==get(sp+68) || !valid(obj,0x214) ||
        (get(obj)!==0xa3e100 && get(obj)!==0xa3e830) || get(obj+0x210)!==mat) return;
    const property=materialProperty(obj);
    if (!property) return;
    mem[sp/4+8]=mem[sp/4+17]=property;
    cpu[6]=obj;
    cpu[7]=property;
    cpu[3]=get(property+24);
    cpu[0]=get(property+4);
    cpu[4]=sp+16;
    cpu[8]=0x86a92d;
    const shader=cpu[3],owner=cpu[5];
    if (!valid(owner,0x148) || !standardShader(shader)) return;
    // Type 5 always reaches 0x86a955. Keep existing links on
    // the guest's move-before path, including its re-sort callback.
    const cursor=get(owner+0x144);
    let link=cursor;
    for (let i=0;i<128 && link;i++) {
      if (!valid(link,12)) return;
      if (get(link+8)===obj) {
        cpu[0]=get(link);
        cpu[1]=link+8;
        cpu[2]=link;
        cpu[7]=cursor;
        cpu[8]=0x86aa06;
        return;
      }
      link=get(link);
    }
    if (!link && !(get(shader+0x180)&0x1000) && insertLight(shader,owner,obj)) {
      mem[sp/4+17]=obj;
      cpu[0]=get(obj+4);
      cpu[8]=0x86a9f1;
    }
  }
  function standardShader(shader) {
    return valid(shader,0x210) && get(shader)===0xa5a3c0 && get(0xa5a414)===0x7a3c10;
  }
  function materialProperty(obj) {
    const mat=get(obj+0x210);
    if (!valid(mat,8) || get(mat)!==0xa59730) return;
    const property=get(obj+0x200);
    if (!valid(property,28) || !get(property+4) || get(property+4)>=0x7fffffff) return;
    let first=false,second=false,type=0xb5173c;
    for (let n=0;n<16 && valid(type,8);n++,type=get(type+4)) {
      if (type===0xae7224) first=true;
      if (type===0xae6f24) second=true;
      if (first && second) return property;
    }
  }
  // 0x6301a0 stamps a low-process actor with the current game
  // time and packed calendar date. Accept only integral, in-range
  // dates so the three conversions at 0x9610c4 are exact.
  function date() {
    const year=get(0xad5064),month=get(0xad5068),day=get(0xad506c);
    if (!valid(year,40) || !valid(month,40) || !valid(day,40)) return 0;
    const y=f[year/4+9],m=f[month/4+9],d=f[day/4+9];
    if (!(y>0 && y<65536 && m>=0 && m<12 && d>=1 && d<=31) ||
        !Number.isInteger(y) || !Number.isInteger(m) || !Number.isInteger(d)) return 0;
    return (y<<13)|(m<<9)|d;
  }
  let skipped=0,stamped=0;
  // Group consecutive actors on the same branch of 0x65e310.
  // The time check writes stack locals and comparison flags that
  // the date stamp leaves untouched. Keep a guest iteration at every
  // branch change, callback, overdue actor or possible list change.
  function actors(cpu,marker) {
    const sp=cpu[4],clock=get(0xad5070);
    if (!valid(sp,40) || get(sp)!==0x65e3b3 || cpu[1]!==cpu[6] || get(cpu[6])!==cpu[0] ||
        get(0xa2e994)!==0x632e30 || get(0xa2e9b4)!==0x61bb10 ||
        get(sp+20)>>>24 || get(sp+36) || !valid(clock,40) || f[0x9f0cd8/4]!==-1 ||
        f[0x9eb4e0/4]!==1 || f[0xa60f94/4]!==0) return;
    const now=f[clock/4+9];
    if (!(now>=0 && now<24)) return;
    let obj=cpu[6],link=cpu[7],pending=0,today;
    for (let i=0;i<128;i++) {
      const table=get(obj);
      if (!valid(obj,92) || (table!==0xa2c51c && table!==0xa2d9ac) || (get(obj+8)&0x200820) ||
          get(table+0x1f0)!==marker || get(table+0x170)!==0x7ff0e0 || get(table+0x190)!==0x775f20) break;
      const base=get(obj+28),process=get(obj+88);
      if (!valid(base,44) || !valid(process,28) || get(process)!==0xa2e98c) break;
      const stamp=get(base+40)&512;
      if (i && !!stamp!==!!pending) break;
      if (stamp) {
        if (get(0xa2e9ac)!==0x6301a0 || !(today??=date())) break;
      } else {
        const then=f[process/4+5];
        if (!(then>=0 && then<=now && now-then<1)) break;
      }
      if (i) {
        // Commit only the preceding iteration. The last one always
        // runs through the guest, including its timestamp if due.
        if (pending) {
          f[pending/4+5]=now;
          mem[pending/4+6]=today;
          stamped++;
        }
        cpu[0]=table;
        cpu[1]=cpu[6]=obj;
        cpu[2]=get(obj+8)>>>11;
        cpu[7]=link;
        skipped++;
      }
      pending=stamp?process:0;
      if (!valid(link,8)) break;
      obj=get(link);
      link=get(link+4);
    }
  }
  // The two cell walks call IsActor on every reference. For a plain
  // TESObjectREFR, prove that the following check has no side effects.
  // Leave the last such call in the guest to set the result and flags.
  let scanned=0;
  function references(cpu,marker) {
    const sp=cpu[4],vt=0xa02bfc;
    if (!valid(sp,4) || cpu[1]!==cpu[6] || get(vt+0x190)!==marker ||
        get(vt+0x154)!==0x41fca0) return;
    const update=get(sp)===0x4c5533;
    if (update ? cpu[0]!==vt || get(vt+0x160)!==0x4d8220 || get(vt+0x164)!==0x4ce760
               : get(sp)!==0x4c3832 || (cpu[3]&255) || cpu[2]!==vt || get(vt+0x170)!==0x7ff0e0) return;
    let obj=cpu[6],link=cpu[7];
    for (let i=0;i<128;i++) {
      if (!valid(obj,88) || get(obj)!==vt || (get(obj+8)&0x820)) break;
      const base=get(obj+28),root=get(obj+60);
      if (!valid(base,8)) break;
      const type=get(base+4)&255,extra=get(obj+76)>>>16;
      if (type===0x23 || type===0x24) break;
      if (update) {
        // 0x4d8220 can invoke a controller on the first child,
        // or animate an actor or a reference with extra data 0x15.
        const kind=get(obj+4)&255;
        if (type===0x1a || kind===0x32 || kind===0x33 || (extra&32)) break;
        if (root) {
          if (!valid(root,0x20c)) break;
          if (get(root+0x208)>>>16) {
            const list=get(root+0x204);
            if (!valid(list,4)) break;
            const first=get(list);
            if (first && (!valid(first,16) || get(first+12))) break;
          }
        }
      } else {
        // 0x4cd960 tests base type and extra data 0x12.
        if (!root || type===0x17 || (extra&4)) break;
      }
      if (i) {
        cpu[0]=update?vt:root;
        cpu[1]=cpu[6]=obj;
        cpu[7]=link;
        scanned++;
      }
      if (!valid(link,8)) break;
      obj=get(link);
      link=get(link+4);
    }
  }
  return {lookup,light,support,cull,material,actors,references,scanned:()=>scanned,temporary,stamped:()=>stamped,outside:()=>outside,
    moved:()=>moved,temporaries:()=>temporaries,inserted:()=>inserted,skipped:()=>skipped};
}
