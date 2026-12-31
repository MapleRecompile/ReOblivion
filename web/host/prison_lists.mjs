// Shared NiTList storage in the 1.0.228 renderer. The caller owns list
// links. Only the two known 0x8881b0 cleanup loops also release payloads.
export const takeMarker=0x40016c,dropMarker=0x400194;
const tables=[0xa58594,0xa5a69c,0xa58d98];
export const listSlots=tables.flatMap(v=>[[v+4,0x4f1fe0,takeMarker],[v+8,0x494390,dropMarker]]);

// Return sites of 0x401ea0 in the pass constructors.
const passAllocations=new Set([
  0x8fc1ef,0x8fc3df,0x8fc620,0x8fc76c,0x8fc828,0x8fd529,0x8fd5f1,0x8fda05,
  0x8fdac1,0x8feafd,0x8feeb2,0x8fef48,0x8ff774,0x8ffa86,0x8ffc8b,0x9005c6,
  0x9005fc,0x90062f,0x901675,0x902f70,0x902fbd,0x903129,0x903228,0x903780,
  0x903816,0x90ab79,0x90b194,0x90b20d
]);

export function prisonLists({mem,get,valid}) {
  const free=0xad7ef0;
  let taken=0,dropped=0,cleaned=0;
  const words=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  const heap=0xaae940;
  // Only the unlocked small-block branch of 0x401cc0. Preflight both
  // allocations before returning either. Other heaps can run callbacks.
  function poolFor(p,size) {
    const base=get(heap+24),length=get(heap+12);
    if (!valid(p,size) || !length || base+length>0xffffffff ||
        (p>=base && p<base+length)) return 0;
    const pool=get(0xad4c18+4*(p>>>24));
    if (!valid(pool,0x118)) return 0;
    const start=get(pool+64),limit=get(pool+0x110),head=get(pool+68);
    if (!valid(start,limit) || p<start || p+size>start+limit ||
        (head && (!valid(head,8) || head<start || head+8>start+limit || get(head) || head===p)) ||
        get(pool+0x114)>=0xfffffffe || !valid(get(pool+0x108),2*Math.ceil(limit/4096))) return 0;
    return pool;
  }
  function page(pool,p) {
    return get(pool+0x108)/2+((p-get(pool+64))>>>12);
  }
  // 0x401ea0 -> 0x401a10 -> 0x402470. The allocator enters and
  // leaves the same critical section without any intervening host call
  // when the small-block free list is populated. Only take that path
  // from the renderer with an idle lock and a consistent pool header.
  let allocated=0;
  function allocate(cpu) {
    const sp=cpu[4],size=cpu[3],lock=0xad4980;
    if (cpu[1]!==lock || cpu[6]!==heap || !valid(sp,40) ||
        get(sp)!==0x401a67 || get(sp+4)!==lock || get(sp+20)!==0x401eb1 ||
        get(sp+24)!==size || get(sp+28)!==1 || size<8 || size>16 || size%4 ||
        !get(sp+36) || Math.max(8,get(sp+36))!==size ||
        (get(sp+32)!==0x8880b0 && (size!==16 || !passAllocations.has(get(sp+32)))) ||
        get(0x9eb06c)!==0xc00160 || get(0x9eb074)!==0xc00180 ||
        get(lock+4)!==0xffffffff || get(lock+8) || get(lock+12) || (get(heap+0x170)&255)) return false;
    const pool=get(0xad4a10+size);
    if (!valid(pool,0x118)) return false;
    const head=get(pool+68),next=get(head+4),base=get(pool+64),length=get(pool+0x110);
    const pages=get(pool+0x108),count=get(pool+0x114);
    if (!count || count>Math.floor(length/size) || !valid(base,length) || !valid(head,size) || head<base || head+size>base+length ||
        get(head) || (next && (!valid(next,8) || next===head || next<base || next+8>base+length ||
        get(next)!==head)) || !valid(pages,2*Math.ceil(length/4096))) return false;
    const index=page(pool,head);
    if (words[index]>=65534) return false;
    mem[pool/4+17]=next;
    if (next) mem[next/4]=0;
    mem[pool/4+69]--;
    words[index]++;
    cpu[0]=0;
    cpu[2]=pages;
    cpu[4]=sp+8;
    cpu[7]=head;
    cpu[8]=0x401a9e;
    allocated++;
    return true;
  }
  // 0x402610 inserts at the head of the doubly linked free list.
  function release(pool,p,index) {
    const head=get(pool+68);
    mem[p/4]=0;
    mem[p/4+1]=head;
    if (head) mem[head/4]=p;
    mem[pool/4+17]=p;
    mem[pool/4+69]++;
    words[index]--;
  }
  function cleanup(cpu,list,item,ret) {
    if (cpu[3] || cpu[6]!==list || cpu[7]!==item || get(list)!==0xa58594 ||
        cpu[5]+(ret===0x8881ef?0x18c:0x19c)!==list || !valid(item,16) ||
        get(0xad4984)!==0xffffffff || get(0xad4988) || get(0xad498c) ||
        (get(heap+0x170)&65535)) return false;
    const pool=poolFor(item,16);
    if (!pool) return false;
    const index=page(pool,item),extra=get(item+12);
    if (!words[index]) return false;
    if (extra) {
      const other=poolFor(extra,8);
      if (!other || (extra<item+16 && extra+8>item)) return false;
      const second=page(other,extra);
      if (!words[second] || (index===second && words[index]<2)) return false;
      release(other,extra,second);
    }
    mem[list/4+3]--;
    // release overwrites the first eight bytes, including the pass ID.
    mem[item/4+2]&=0xffff00ff;
    mem[item/4+3]=0;
    release(pool,item,index);
    return true;
  }
  // After 0x880740 detaches the shader's light node, 0x86b9a0
  // removes the mesh from that light's second list. Only consume the
  // paired removal when neither temporary release can destroy it.
  let lightDrops=0;
  function dropLight(cpu,sp,list,owner) {
    if (!valid(sp,96) || cpu[6]!==list || cpu[7]!==owner ||
        get(sp+16)!==0x5b2ce7 || get(sp+20)!==sp+44 || get(sp+40)!==0x880753 ||
        get(sp+52)!==0x86b9ff || get(sp+56)!==owner || get(sp+80)!==0x98edf8 ||
        get(sp+84)!==0xffffffff ||
        (get(sp+88)!==0x86bab3 && get(sp+88)!==0x86413d && get(sp+88)!==0x864115) ||
        !valid(owner,0x148) || get(owner+0xe4)!==0xa58d98 || get(0xa58da0)!==0x86a430 ||
        get(0x9eb078)!==0xc00190 || get(0x9eb07c)!==0xc001a0) return false;
    const shader=get(sp+48),obj=get(sp+92),objects=owner+0xe4,count=get(objects+12);
    if (!valid(shader,0x210) || shader+0x200!==list || get(list)!==0xa5a69c ||
        !valid(obj,8) || obj!==get(sp+36) || get(obj+4)<=1 || get(obj+4)>=0x7ffffffc ||
        !count || count>1024) return false;
    let link=get(objects+4),prev=0;
    for (let i=0;i<count;i++) {
      if (!valid(link,12) || get(link+4)!==prev || link===get(free)) return false;
      const next=get(link);
      if (get(link+8)===obj) {
        if (next ? !valid(next,12) || get(next+4)!==link : link!==get(objects+8)) return false;
        mem[list/4+3]--;
        mem[shader/4+98]=0;
        mem[prev?prev/4:objects/4+1]=next;
        mem[next?next/4+1:objects/4+2]=prev;
        mem[objects/4+3]--;
        mem[link/4+2]=mem[link/4+1]=0;
        cpu[2]=mem[link/4]=get(free);
        mem[free/4]=link;
        mem[sp/4+18]=obj;
        cpu[0]=--mem[obj/4+1];
        cpu[5]=get(sp+32); // 0x5b2ce7 restores the outer traversal cursor.
        cpu[4]=sp+60;
        cpu[8]=0x86ba76;
        lightDrops++;
        return true;
      }
      prev=link;
      link=next;
    }
    return false;
  }
  function resume(cpu,drop) {
    const sp=cpu[4],list=cpu[1];
    if (!valid(sp,8) || !valid(list,16) || !tables.includes(get(list)) ||
        get(0xad7f04)!==0xffffffff || get(0xad7f08) || get(0xad7f0c) ||
        get(0xad7f78) || get(0xad7f7c) || get(0x9eb06c)!==0xc00160 ||
        get(0x9eb074)!==0xc00180 || get(0x9eb0d0)!==0xc002f0) return;
    const ret=get(sp),head=get(free);
    if (head && !valid(head,12)) return;
    if (drop) {
      // 0x494390 tail calls 0x444d40 after unlinking the node.
      if (ret!==0x8881ef && ret!==0x888252 && ret!==0x85a278 && ret!==0x8583c5 &&
          ret!==0x6d2912 && ret!==0x6d2957 && ret!==0x8b9f75 && ret!==0x8bbced &&
          ret!==0x8bba68 && ret!==0x8594ff) return;
      const node=get(sp+4);
      if (!valid(node,12) || node===head || !get(list+12) ||
          node===get(list+4) || node===get(list+8)) return;
      const item=get(node+8);
      mem[node/4+2]=mem[node/4+1]=0;
      mem[node/4]=head;
      mem[free/4]=node;
      cpu[0]=cpu[1]=0;
      cpu[2]=head;
      cpu[4]=sp+8;
      dropped++;
      if ((ret===0x6d2912 || ret===0x6d2957) && dropLight(cpu,sp,list,item)) return;
      if ((ret===0x8881ef || ret===0x888252) && cleanup(cpu,list,item,ret)) {
        cleaned++;
        cpu[8]=ret===0x8881ef?0x88821d:0x888280;
        return;
      }
    } else {
      // Leave empty-pool allocation and recursion to 0x430930.
      if (!head || (ret!==0x856308 && ret!==0x9016f5 && ret!==0x86a3ab && ret!==0x880319)) return;
      const next=get(head);
      if (next && (!valid(next,12) || next===head)) return;
      mem[free/4]=next;
      mem[head/4]=mem[head/4+1]=mem[head/4+2]=0;
      cpu[0]=head;
      cpu[4]=sp+4;
      taken++;
    }
    cpu[8]=ret;
  }
  return {resume,allocate,stats:()=>({taken,dropped,cleaned,lightDrops,allocated})};
}
