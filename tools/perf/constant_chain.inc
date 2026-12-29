// The return block (933ae5/933b19) has already been charged. Consume
// through the next CALL block, but leave its actual execution to the zone.
static inline bool constant_chain(X86* c, uint32_t& left) {
    if (left<9 || (c->eip!=0x933ae5 && c->eip!=0x933b19) || (c->r[0]>>31) ||
        (reob_fault|g_watch_len|g_dirty_count|recomp_frame_watch) || g_mem!=arena) return false;
    const uint32_t sp=c->r[4], owner=c->r[6];
    if (sp<GUEST_NULL_LIMIT || sp>sizeof(arena)-0x44) return false;
    // Both stack stores are deferred. No lookup may depend on either
    // write, including through an unaligned or partially overlapping word.
    auto safe=[sp](uint32_t p,uint32_t bytes) {
        return p>=GUEST_NULL_LIMIT && p<=sizeof(arena)-bytes &&
               (p>=sp+0x44 || p+bytes<=sp);
    };
    if (!safe(owner,0x18)) return false;
    const uint32_t index=rd32(sp+0x10)+1u, count=rd16(owner+0x16);
    if (!index || index>=count) return false;
    const uint32_t table=rd32(owner+0x10);
    // index is now bounded by the 16-bit count. Reject wrapped addresses.
    const uint32_t address=table+4*index;
    if (table<GUEST_NULL_LIMIT || address<table || !safe(address,4)) return false;
    const uint32_t item=rd32(address);
    if (!safe(item,0x20) || !rd8(item+8)) return false;
    const uint32_t slot=rd32(item+0x1c);
    if (slot==0xffffffffu || (rd32(item+0x14)>>28)!=1) return false;
    const uint32_t stage=rd32(item+0x18);
    if ((stage!=1 && stage!=2) || left<8+stage) return false;

    wr32(sp+0x10,index);
    wr32(sp+0x40,slot);
    c->r[0]=item;
    c->r[1]=stage;
    c->r[2]=count;
    // Both success edges follow an equal CMP (933abc or 933af3).
    c->eflags_cf=c->eflags_of=c->eflags_af=c->eflags_sf=0;
    c->eflags_zf=c->eflags_pf=1;
    c->eip=stage==1 ? 0x933ac4 : 0x933af8;
    left-=8+stage;
    return true;
}
