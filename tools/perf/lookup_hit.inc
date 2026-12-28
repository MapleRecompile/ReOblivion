// 0x6dff70 -> 83 -> b2 -> bf -> c3. The dispatcher has charged the head.
// Only fuse the unforced equal entry. Keep every PUSH
// visible on the guest stack, and leave observed writes to the translator.
static inline bool lookup_hit(X86* c,uint32_t& left,uint32_t& prev) {
    if (left<4 || reob_fault || g_watch_len || g_dirty_count || recomp_frame_watch) return false;
    // The original first block has already pushed EBX, performed the
    // indexed load and CMP and selected the fallthrough path.
    const uint32_t sp=c->r[4]+4;
    if (!walk_range(sp-12,32) || rd8(sp+16)) return false;
    const uint32_t index=c->r[0]&0xffffu;
    const uint32_t edx=rd32(sp+4);
    const uint32_t address=c->r[1]+0x920u+8u*index+64u*edx;
    if (!walk_range(address,4) || (address<sp && sp-12<address+4)) return false;
    const uint32_t value=rd32(sp+12);
    if (rd32(address)!=value) return false;
    c->r[3]=rd32(sp-4);
    wr32(sp-8,c->r[6]);
    wr32(sp-12,c->r[7]);
    wr32(address,value);
    c->r[0]=value&0xffffff00u;
    c->r[2]=edx;
    // The equal CMP clears AF. TEST AL,AL leaves it intact.
    c->eflags_cf=c->eflags_of=c->eflags_sf=c->eflags_af=0;
    c->eflags_zf=c->eflags_pf=1;
    c->eip=rd32(sp);
    c->r[4]=sp+20;
    left-=4;
    prev=0x6dffc3u;
    return true;
}
