// Enter after charging 004d8220. Only collapse the common pair of virtual
// calls if both current vtable slots and every branch still agree.
static __attribute__((noinline)) bool object_chain(X86* c,uint32_t& left,uint32_t& prev) {
    const unsigned sp=c->r[4],obj=c->r[1];
    if (left<18 || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        g_mem!=arena || sp<GUEST_NULL_LIMIT+32u || sp>GUEST_SIZE-4u) return false;
    auto safe=[sp](unsigned p,unsigned size) {
        return p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-size && (p>=sp || p+size<=sp-32);
    };
    if (!safe(obj,79) || (rd32(obj+8)&0x820u) || (rd8(obj+78)&0x20u)) return false;
    const unsigned base=rd32(obj+28),vt=rd32(obj);
    if (!safe(base,5) || !safe(vt,360) ||
        rd32(vt+0x154)!=0x41fca0u || rd32(vt+0x164)!=0x4ce760u) return false;
    const unsigned a=rd8(base+4),b=rd8(obj+4);
    if (a==0x1a || a-0x23u<2 || b-0x32u<2) return false;
    unsigned cost=18+(a>0x22)+(b>0x33);
    const unsigned root=rd32(obj+60);
    if (root) {
        ++cost;
        if (!safe(root,524)) return false;
        if (rd16(root+0x20a)) {
            ++cost;
            const unsigned array=rd32(root+0x204);
            if (!safe(array,4)) return false;
            const unsigned item=rd32(array);
            if (item) {
                ++cost;
                if (!safe(item,16) || rd32(item+12)) return false;
            }
        }
    }
    if (left<cost) return false;
    // Each POP leaves the saved bytes intact. Both CALLs use sp-16,
    // and 41d130 overwrites the temporary ESI save at sp-20.
    const uint32_t slots[8]={obj,c->r[3],0x41d137,0x15,0x4d832c,c->r[5],c->r[7],obj};
    memcpy(arena+sp-32,slots,sizeof(slots));
    c->r[0]=0;
    c->r[2]=0x20;
    c->r[4]=sp+4;
    c->eflags_af=c->eflags_zf=c->eflags_pf=1;
    c->eflags_cf=c->eflags_sf=c->eflags_of=0;
    c->eip=rd32(sp);
    prev=0x4d8356;
    left-=cost;
    return true;
}
