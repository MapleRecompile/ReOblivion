// Shared NiTList storage in the 1.0.228 renderer. The caller owns list
// links. Only the two known 0x8881b0 cleanup loops also release payloads.
export const takeMarker=0x40016c,dropMarker=0x400194;
const tables=[0xa58594,0xa5a69c,0xa58d98];
export const listSlots=tables.flatMap(v=>[[v+4,0x4f1fe0,takeMarker],[v+8,0x494390,dropMarker]]);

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
          ret!==0x6d2912 && ret!==0x6d2957) return;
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
  return {resume,stats:()=>({taken,dropped,cleaned})};
}
