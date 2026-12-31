import {prisonAnimation,neutralMarker} from './prison_animation.mjs';
import {prisonLists,listSlots,takeMarker,dropMarker} from './prison_lists.mjs';
import {prisonStates} from './prison_states.mjs';
import {prisonVertices} from './prison_vertices.mjs';
import {prisonQueries} from './prison_queries.mjs';
import {prisonHud} from './prison_hud.mjs';
import {prisonBounds} from './prison_bounds.mjs';
import {prisonDraws} from './prison_draws.mjs';

// TES4 1.0.228 NiDX9Renderer::RenderTriShape / RenderTriStrips. Both
// virtual slots enter the same void thiscall (ret 4). The header address
// is outside translated code, so even older players stop there before
// executing the method. Never change the on-disk image or the Wasm.
const table=0xa36bf0,method=0x6cdf80,marker=0x400160;
const passMarker=0x400164,boundMarker=0x400168,worldMarker=0x400170;
const recycleMarker=0x400174;
const supportMarker=0x400180,lightMarker=0x400184;
const cullMarker=0x400188,stateMarker=0x40018c;
const sortMarker=0x400190,materialMarker=0x400198;
const textureMarker=0x40019c,constantMarker=0x4001a0;
const actorMarker=0x4001a4,foldMarker=0x4001a8;
const denseMarker=0x4001ac,sparseMarker=0x4001b0;
const referenceMarker=0x4001b4;
const speechMarker=0x4001bc,expressionMarker=0x4001c0;
const terrainMarker=0x4001c4,reflectionMarker=0x4001c8;
const prisonSlots=[
  [0x9fb0bc,0x494220,reflectionMarker],
  [table+0x16c,0x6ce2a0,terrainMarker],
  [0xa20338,0x540090,speechMarker],
  [0xa2034c,0x540120,expressionMarker],
  [0xa02bfc+0x190,0x6e2710,referenceMarker],
  [0xa2115c+0x54,0x7ff050,neutralMarker],
  [0xa210bc,0x54f510,denseMarker],
  [0xa210cc,0x54f830,sparseMarker],
  [0xa3af90+0x78,0x700b60,foldMarker],
  [0xa2c51c+0x1f0,0x5d6850,actorMarker],
  [0xa2d9ac+0x1f0,0x5d6850,actorMarker],
  [0xa386c0,0x6dfae0,textureMarker],
  [0xa5d740,0x933a00,constantMarker],
  [0xa5d810,0x933a00,constantMarker],
  [0xa5e1a0,0x933a00,constantMarker],
  [0xa5d748,0x9343f0,sortMarker],
  [0xa5d818,0x9343f0,sortMarker],
  [0xa5e1a8,0x9343f0,sortMarker],
  [0xa3b670,0x7088c0,cullMarker],
  [0xa38798,0x6dff70,stateMarker],
  [0xa48530,0x808880,supportMarker],
  [0xa4f158,0x808880,supportMarker],
  [0x9fef58,0x4a8d60,lightMarker],
  [0xa585e0+0x60,0x859af0,passMarker],
  [0xa3e100+0x78,0x741880,boundMarker],
  [0xa3e830+0x78,0x741880,boundMarker],
  [0xa3e100+0x74,0x706ab0,worldMarker],
  [0xa3e830+0x74,0x706ab0,worldMarker],
  [0xa3af90+0x74,0x706ab0,worldMarker],
  [0xa37430+0x80,0x6df840,recycleMarker],
  [0xa59734,0x870df0,materialMarker],
  ...listSlots
];
const slots=[table+0x160,table+0x164];
const movementKeys=new Set(['KeyW','KeyA','KeyS','KeyD','ShiftLeft','ShiftRight']);

// Observed opaque, lighting and depth passes in the opening cell.
// Leave screen-space effects, the menu itself and unknown shaders alone.
const rigid=new Set([96,98,100,146,172,198,202,232,234,248,260,261,264,269,291,293,399]);
const skin=new Set([101,105,154,263,266,294,401]);

function snapshot(p) {
  function bank(b,stage) {
    const r=stage.result.reflection;
    return {F:b.F.slice(0,r.floatRegionBytes),I:b.I.slice(0,r.intRegionBytes),B:b.B.slice(0,r.boolRegionBytes)};
  }
  return {...p,constants:{vs:bank(p.constants.vs,p.vs),ps:bank(p.constants.ps,p.ps)}};
}

// TES4 1.0.228, virtual slot 0xa5ba44. The district unload path calls
// this scalar deleting destructor from 0x896333 and 0x8964c3. Keep both calls to
// the guest allocator and the InterlockedDecrement import on the guest
// stack so callbacks, thread switches and their return values stay live.
function cityDestructor(cpu,mem,valid) {
  const pc=cpu[8],sp=cpu[4],obj=cpu[6];
  const get=p=>mem[p>>>2];
  if (!valid(sp-20,48)) return false;
  const caller=p=>get(p)===0x896333 || get(p)===0x8964c3;
  function flags(value,add=false) {
    const v=value>>>0;
    cpu[9]=+(add && v<4);
    cpu[10]=+(v===0);
    cpu[11]=v>>>31;
    cpu[12]=+(add && v>=0x80000000 && v<0x80000004);
    cpu[13]=(0x9669>>>((v^(v>>>4))&15))&1;
    if (add) cpu[14]=+((v&15)<4);
  }
  function call(top,arg,ret,to) {
    mem[top/4-1]=arg;
    mem[top/4-2]=ret;
    cpu[4]=top-8;
    cpu[8]=to;
    return true;
  }
  function release(top,self) {
    mem[self/4]=0x9fba10;
    return call(top,0xb493c8,0x896141,get(0x9eb07c));
  }
  function finish(top) {
    cpu[0]=obj;
    cpu[6]=get(top);
    cpu[8]=get(top+4);
    cpu[4]=top+12;
    return true;
  }
  switch (pc) {
    case 0x8961b0: {
      const self=cpu[1];
      if (!valid(self,16) || get(self)!==0xa5ba44 || !caller(sp) ||
          get(0x9eb07c)!==0xc001a0) return false;
      mem[sp/4-1]=obj;
      mem[sp/4-2]=0x8961b8;
      mem[sp/4-3]=self;
      cpu[6]=self;
      const ptr=cpu[0]=get(self+8);
      flags(ptr);
      if (ptr) {
        const size=get(self+12)&65535;
        flags(size);
        cpu[11]=size>>>15;
        cpu[14]=0;
        if (size) return call(sp-12,ptr,0x89612d,0x401ec0);
      }
      return release(sp-12,self);
    }
    case 0x89612d:
      if (!valid(obj,16) || get(obj)!==0xa5ba44 || get(sp+8)!==0x8961b8 ||
          !caller(sp+16) || get(0x9eb07c)!==0xc001a0) return false;
      flags(sp+4,true);
      return release(sp+4,obj);
    case 0x896141:
      if (get(sp)!==obj || get(sp+4)!==0x8961b8 || !caller(sp+12)) return false;
      flags(get(sp+16)&1);
      return get(sp+16)&1?call(sp+8,obj,0x8961c5,0x401ec0):finish(sp+8);
    case 0x8961c5:
      if (!caller(sp+8)) return false;
      flags(sp+4,true);
      return finish(sp+4);
    default:return false;
  }
}

export function characterDraws(w,rt,target) {
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),16);
  const mem=new Uint32Array(rt.guest.buffer,rt.guest.byteOffset,rt.guest.length/4);
  const get=p=>mem[p>>>2];
  const valid=(p,n)=>p>=65536 && !(p&3) && p<=rt.guest.length-n;
  const original=target.drawProgrammable;
  const rows=[],groups=[],poses=new Map(),updated=new Set();
  let owner=0,cell=0,cellPtr=0,exterior=false,frame=0,index=0,created=0,current,activeColor,resources=new WeakMap();
  const fixed=target.drawIndexed;
  const hud=prisonHud({get,valid,mem,draw:p=>fixed.call(target,p)});
  if (fixed) target.drawIndexed=function(p,query) {
    const result=fixed.call(this,p,query);
    if (!result && owner===prison) hud.record(p,query);
    return result;
  };
  const lists=prisonLists({get,valid,mem});
  const bounds=prisonBounds({mem,get,valid});
  const vertices=prisonVertices({mem,get,valid});
  const states=prisonStates({mem,get,valid});
  const animation=prisonAnimation({get,valid,mem,w});
  const queries=prisonQueries({mem,get,valid});
  const installed=new Set();
  function hookPrison(install) {
    vertices.hook(install);
    for (const [slot,method,pc] of prisonSlots) {
      if (install && (pc===terrainMarker || pc===reflectionMarker) && !exterior) continue;
      if (install && get(slot)===method) {
        mem[slot/4]=pc;
        installed.add(slot);
      } else if (!install && installed.has(slot) && get(slot)===pc) mem[slot/4]=method;
    }
    if (!install) installed.clear();
  }
  const prison=prisonDraws({get,valid,mem,w,rt,snapshot,track,retain:target.retainVertices,
    draw:p=>original.call(target,p)});
  function invalidate() {
    prison.clear();hud.clear();
    rows.length=groups.length=index=created=0;
    updated.clear();
    poses.clear();
    resources=new WeakMap();
    current=activeColor=undefined;
    frame=0;
  }
  function track(row,p) {
    function use(resource) {
      let entries=resources.get(resource);
      if (!entries) resources.set(resource,entries=new Set());
      entries.add(row);
      row.bindings?.push(entries);
      if (entries.dynamic) row.dynamic=true;
    }
    use(p.color.texture);
    use(p.vertices.buffer);
    use(p.indices.buffer);
    if (p.streams) for (const s of p.streams) use(s.vertices.buffer);
    for (const {image} of p.images) if (image) use(image.texture);
  }
  // Streamed buffers need a fresh upload or a validated rebuild from
  // current guest data before later passes can reuse their vertices.
  // Texture writes and resource destruction discard the binding itself.
  function beforeMutation(resource,upload,offset,bytes) {
    if (owner===prison) {
      prison.mutate(resource,offset,bytes);
      if (hud.mutate(resource,offset,bytes) && bytes) target.flush();
    }
    const entries=resources.get(resource);
    if (!entries) return;
    if (upload && entries.dynamic) return;
    entries.dynamic=upload;
    for (const row of entries) {
      if (upload) row.dynamic=true;
      else row.packet=undefined;
    }
  }
  function menu() {
    if (get(0xab3104)!==1024 || get(0xab3108)!==768) return 0;
    // Menu IDs are indexed from 1001. Check the root and the menu's
    // back-reference, since the slot can survive a closing menu.
    const list=get(0xabee6c);
    if (!valid(list,144) || rt.view.getUint16(0xabee72,true)<=35) return 0;
    const root=get(list+35*4);
    if (!valid(root,72)) return 0;
    const m=get(root+68);
    return valid(m,36) && get(m)===0xa29ab4 && get(m+4)===root && get(m+32)===1036 &&
      !rt.guest[0xae349c] && rt.guest[0xad94e4]===1 && get(get(0xae8000))===table ? m : 0;
  }
  function present() {
    const dialog=menu(),nextCell=dialog?0:prison.activeCell(table);
    const next=dialog || (nextCell?prison:0);
    // A direct teleport can change cells without a loading frame.
    // Never carry packets or retained streams across cell boundaries.
    const nextPtr=nextCell?get(get(0xad51d4)+64):0;
    const outdoors=next===prison && prison.exterior();
    if (next!==owner || nextCell!==cell || nextPtr!==cellPtr || outdoors!==exterior) {
      if (owner) {
        for (const p of slots) if (get(p)===marker) mem[p/4]=method;
        if (owner===prison) hookPrison(false);
        target.beforeMutation=undefined;
      }
      invalidate();
      owner=cell=cellPtr=0;
      exterior=false;
      if (next && slots.every(p=>get(p)===method)) {
        for (const p of slots) mem[p/4]=marker;
        owner=next;
        cell=nextCell;
        cellPtr=nextPtr;
        exterior=outdoors;
        if (next===prison) hookPrison(true);
        target.beforeMutation=beforeMutation;
      }
    }
    if (!owner) return;
    if (owner===prison) {prison.present();hud.present();}
    rows.length=Math.min(rows.length,index);
    current=activeColor=undefined;
    index=0;updated.clear();
    frame++;
  }
  function groupFor(start) {
    for (const g of groups) if (g.world.every((x,i)=>x===mem[start+i])) return g;
    const g={world:mem.slice(start,start+13),matrix:new Uint8Array(64),eye:new Uint8Array(16)};
    groups.push(g);
    return g;
  }
  // Only draws which actually completed can seed the next pass. Keep
  // updating the pose and camera from the original game every frame.
  function record(row,p) {
    if (++row.draws!==1 || p.clipPlanes || p.rasterBias) {row.multi=true;return;}
    const bytes=p.vs.result.reflection.floatRegionBytes;
    if (row.multi || (row.skinned?bytes!==4096:bytes<64 || bytes>416) ||
        p.color?.format!==113 || p.color.width!==1024 || p.color.height!==768 ||
        p.scissor || p.stencil || p.vs.result.reflection.intRegionBytes>16 ||
        p.vs.result.reflection.boolRegionBytes>16) return;
    activeColor=p.color;
    updated.add(row.obj);
    if (!row.packet) {
      row.packet=snapshot(p);
      row.first=frame;
      track(row,p);
    }
    const v=p.constants.vs.F;
    if (row.skinned) {
      if (row.pass===101 || row.pass===105 || row.pass===154) {
        const pose=row.packet.constants.vs.F;
        pose.set(v.length===pose.length?v:v.subarray(0,pose.length));
        row.poseFrame=frame;
        poses.set(row.obj,row);
      }
    } else {
      const g=row.group;
      g.matrix.set(v.subarray(0,64));
      g.frame=frame;
      if (p.vs.result.reflection.floatRegionBytes===416) {
        g.eye.set(v.subarray(400,416));
        g.eyeFrame=frame;
      }
    }
  }
  target.drawProgrammable=function(p) {
    const result=original.call(this,p);
    if (!result && current && get(0xb4f1a8)===current.item) {
      if (owner===prison) prison.record(current,p);
      else record(current,p);
    }
    return result;
  };
  function replay(row) {
    const p=row.packet;
    if (!p || (row.dynamic && !updated.has(row.obj)) || row.multi || p.color!==activeColor || frame-row.first<3) return false;
    const v=p.constants.vs.F;
    if (row.skinned) {
      const source=poses.get(row.obj);
      if (!source?.packet || source===row || source.multi || source.poseFrame!==frame) return false;
      const pose=source.packet.constants.vs.F;
      // The additional light pass takes one light in c16. Match it
      // by identity against c17/c18 in this frame's base lighting pass.
      if (row.pass===294) {
        const light=row.lights[0];
        const offset=source.lights[1]===light?272:source.lights[2]===light?288:0;
        if (!offset) return false;
        v.set(pose.subarray(offset,offset+16),256);
        v.set(pose.subarray(400,416),400);
      }
      // Camera in c1..4, bone palette from c42 onward.
      v.set(pose.subarray(16,80),16);
      v.set(pose.subarray(672),672);
    } else {
      const g=row.group;
      if (g.frame!==frame || (v.length===416 && g.eyeFrame!==frame)) return false;
      // Identical rigid world transforms share c0..3 and eye c25.
      v.set(g.matrix);
      if (v.length===416) v.set(g.eye,400);
    }
    return original.call(target,p)===0;
  }
  function resume(stop) {
    if (stop.reason!=='unmapped' || stop.pc!==cpu[8]) return false;
    if (stop.pc>=0x89612d && stop.pc<=0x8961c5) return cityDestructor(cpu,mem,valid);
    if (!owner) return false;
    if (owner===prison && stop.pc!==marker) {
      const sp=cpu[4];
      if (stop.pc===terrainMarker) {
        cpu[8]=0x6ce2a0;
        current=undefined;
        if (!valid(sp,20) || get(sp)!==0x7316f8 || cpu[1]!==get(0xae8000) || rt.guest[cpu[1]+0x6f0]) return true;
        const row=prison.terrain(sp,get(sp+4),get(0xb4f1a8),get(0xb4f174));
        if (row===true) {
          cpu[8]=get(sp);
          cpu[4]=sp+8;
        } else current=row;
      } else if (stop.pc===boundMarker) {
        cpu[8]=0x741880;
        if (valid(sp,4) && (get(sp)===0x6fd3b5 || get(sp)===0x6fd3fc) && bounds.shape(cpu[1])) {
          cpu[8]=get(sp);
          cpu[4]=sp+4;
        }
      } else if (stop.pc===foldMarker) {
        cpu[8]=0x700b60;
        if (valid(sp,4) && get(sp)===0x7006ec && bounds.fold(cpu[1])) {
          cpu[8]=0x7006ec;
          cpu[4]=sp+4;
        }
      } else if (stop.pc===worldMarker) {
        cpu[8]=0x706ab0;
        if (!valid(sp,4)) return true;
        const obj=cpu[1],ret=get(sp),vt=get(obj);
        if (vt===0xa3af90 && (ret===0x7008e0 || ret===0x7009b5) && bounds.world(obj)) {
          cpu[8]=ret===0x7008e0 && cpu[7]===obj && bounds.children(obj,cpu[3]&255)?0x70096d:ret;
          cpu[4]=sp+4;
        } else if (vt===0xa3af90) {
          bounds.collision(cpu);
        } else if ((vt===0xa3e100 || vt===0xa3e830) && cpu[6]===obj &&
                   (ret===0x6fd3ae || ret===0x6fd3f5) && bounds.world(obj)) {
          // Both continuations immediately call UpdateWorldBound.
          cpu[8]=ret;
          if (get(vt+0x78)===boundMarker && bounds.shape(obj))
            cpu[8]=ret===0x6fd3ae?0x6fd3b5:0x6fd3fc;
          cpu[4]=sp+4;
        }
      } else if (stop.pc===recycleMarker) {
        cpu[8]=0x6df840;
        if (valid(sp,4) && get(sp)===0x6d1f9b && prison.recycle(cpu[1])) {
          cpu[8]=get(sp);
          cpu[4]=sp+4;
        }
      } else if (stop.pc===passMarker) {
        cpu[8]=0x859af0;
        current=undefined;
        prison.skipEmpty(cpu);
      } else if (stop.pc===takeMarker) {
        cpu[8]=0x4f1fe0;
        if (get(cpu[1])===0xa58594) prison.append(cpu);
        if (cpu[8]===0x4f1fe0) lists.resume(cpu,false);
      } else if (stop.pc===dropMarker) {
        cpu[8]=0x494390;
        const list=cpu[1];
        lists.resume(cpu,true);
        // Recycle the detached node before its successors, in guest order.
        if (exterior && cpu[8]!==0x494390) prison.extendTerrain(sp,list);
      } else if (stop.pc===materialMarker) {
        cpu[8]=0x870df0;
        queries.material(cpu);
      } else if (stop.pc===actorMarker) {
        cpu[8]=0x5d6850;
        queries.actors(cpu,actorMarker);
      } else if (stop.pc===referenceMarker) {
        cpu[8]=0x6e2710;
        queries.references(cpu,referenceMarker);
      } else if (stop.pc===speechMarker || stop.pc===expressionMarker) {
        const expression=stop.pc===expressionMarker;
        cpu[8]=expression?0x540120:0x540090;
        animation.weights(cpu,expression);
      } else if (stop.pc===neutralMarker) {
        if (!animation.neutral(cpu)) cpu[8]=0x7ff050;
      } else if (stop.pc===denseMarker || stop.pc===sparseMarker) {
        const sparse=stop.pc===sparseMarker;
        if (!animation.morph(cpu,sparse)) cpu[8]=sparse?0x54f830:0x54f510;
      } else if (stop.pc===supportMarker) {
        if (!queries.support(cpu)) cpu[8]=0x808880;
      } else if (stop.pc===lightMarker) {
        if (!queries.light(cpu)) cpu[8]=0x4a8d60;
      } else if (stop.pc===reflectionMarker) {
        if (!queries.cull(cpu,true)) cpu[8]=0x494220;
      } else if (stop.pc===cullMarker) {
        if (!queries.cull(cpu)) cpu[8]=0x7088c0;
      } else if (stop.pc===stateMarker) {
        if (!states.stageState(cpu)) cpu[8]=0x6dff70;
      } else if (stop.pc===textureMarker) {
        if (!states.texture(cpu)) cpu[8]=0x6dfae0;
      } else if (stop.pc===constantMarker) {
        if (!states.constants(cpu,exterior)) cpu[8]=0x933a00;
      } else if (stop.pc===sortMarker) {
        if (!states.sortConstants(cpu,exterior)) cpu[8]=0x9343f0;
      } else return vertices.resume(cpu);
      return true;
    }
    if (stop.pc!==marker) return false;
    // Every failed guard re-enters the original method, with its receiver,
    // stack and return address intact. Non-world passes share the vtable.
    cpu[8]=method;
    current=undefined;
    const sp=cpu[4],renderer=cpu[1];
    if (renderer!==get(0xae8000) || !valid(sp,44) || rt.guest[renderer+0x6f0]) return true;
    if (owner===prison && fixed && get(sp+16)!==0x8581b8) {
      if (hud.prepare(sp,get(sp+4))) {
        cpu[8]=get(sp);
        cpu[4]=sp+8;
      }
      return true;
    }
    if (get(sp+16)!==0x8581b8 ||
        (get(sp+40)!==0x85a016 && get(sp+40)!==0x85a21b)) return true;
    const obj=get(sp+4),item=get(0xb4f1a8),pass=get(0xb4f174);
    if (owner===prison) {
      const row=prison.prepare(sp,obj,item,pass);
      if (row===true) {
        cpu[8]=get(sp);
        cpu[4]=sp+8;
      } else current=row;
      return true;
    }
    const skinned=skin.has(pass);
    if ((!skinned && !rigid.has(pass)) || !valid(item,16) || !valid(obj,0x214) ||
        get(obj)!==(skinned?0xa3e100:0xa3e830) || get(item)!==obj ||
        !!get(obj+0x20c)!==skinned || get(sp)!==(skinned?0x72c138:0x7316b8)) return true;
    const count=rt.guest[item+8],list=get(item+12);
    if (count>3 || (count && !valid(list,count*4)) || index>=1024) return true;
    // Match the render list position as well as object identity. A
    // single mesh can occur repeatedly with different light lists.
    const i=index++,start=(obj+0x14c)/4;
    let row=rows[i];
    if (!row || row.obj!==obj || row.pass!==pass || row.flags!==get(item+4) ||
        row.lights.length!==count || row.data!==get(obj+0x208) || row.skin!==get(obj+0x20c) ||
        row.material!==get(obj+0x210)) {
      if (++created>2048 || groups.length>=128) {invalidate();return true;}
      rows[i]=row={obj,pass,skinned,flags:get(item+4),lights:mem.slice(list/4,list/4+count),
        data:get(obj+0x208),skin:get(obj+0x20c),material:get(obj+0x210),group:groupFor(start)};
    }
    for (let j=0;j<count;j++) if (row.lights[j]!==get(list+j*4)) return true;
    for (let j=0;j<13;j++) if (row.group.world[j]!==mem[start+j]) return true;
    if (replay(row)) {
      cpu[8]=get(sp);
      cpu[4]=sp+8;
    } else {
      row.item=item;
      row.draws=0;
      current=row;
    }
    return true;
  }
  // 0x56f700 consults the InterfaceManager stack. Inventory and map
  // tiles can remain allocated while playing. Only retain combat clicks
  // in HUD mode with an empty stack, never while editing equipment.
  function hudOnly() {
    const manager=get(0xae14f0);
    return valid(manager,0xe4) && rt.guest[manager+8]===1 && !get(manager+0xe0);
  }
  // Relearn material bindings after edits, even when a mesh was
  // regenerated at the same guest address.
  const receive=rt.receiveInput;
  rt.receiveInput=event=>{
    // DirectInput ignores auto-repeat. Relearning on every repeat can
    // otherwise keep all meshes permanently below their three-frame
    // warm-up. Walking changes the camera and poses, checked per draw.
    const repeat=event.type==='keydown' && event.repeat;
    const moving=owner===prison && (event.type==='keydown' || event.type==='keyup') &&
      movementKeys.has(event.code);
    const combat=owner===prison && (event.type==='mousedown' || event.type==='mouseup') &&
      (event.button===0 || event.button===2) && hudOnly();
    if (owner && event.type!=='mousemove' && !repeat && !moving && !combat) invalidate();
    return receive(event);
  };
  function allocate(cpu) {
    return exterior && queries.lookup(cpu) || lists.allocate(cpu);
  }
  function temporary(cpu) {
    return get(cpu[4])===0x475880?animation.apply(cpu):queries.temporary(cpu);
  }
  function stats() {
    return {...prison.stats(),...lists.stats(),...states.stats(),hud:hud.hits(),
      actorScans:queries.skipped(),stamped:queries.stamped(),lightInserts:queries.inserted(),temporaries:queries.temporaries(),
      references:queries.scanned(),copies:animation.copies(),boneUpdates:animation.updates(),
      morphs:animation.morphed(),zeroWeights:animation.zeros(),darkLights:queries.outside(),
      moved:queries.moved(),folded:bounds.folded(),callbacks:bounds.callbacks(),rotations:bounds.rotations()};
  }
  return {present,resume,allocate,temporary,active:()=>owner===prison,openingCell:()=>cell===0x1fbb9,stats};
}
