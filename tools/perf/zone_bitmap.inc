// The dispatch loop has charged the entry. Fuse three blocks and, for
// an absent bit, the fourth block that returns zero. No speculative writes.
static inline bool bitmap_head(X86* c,uint32_t& left,uint32_t& prev) {
    const uint32_t sp=c->r[4], obj=c->r[1];
    if (left<3 || reob_fault || g_watch_len || g_dirty_count || recomp_frame_watch ||
        !walk_range(sp-8,13) || !walk_range(obj,20)) return false;
    const uint32_t key=rd8(sp+4);
    if (key>=96) return false;
    wr32(sp-4,c->r[3]);
    wr32(sp-8,c->r[7]);
    // The bitmap may overlap the two saved words.
    const uint32_t bits=rd8(obj+8+(key>>3)), mask=1u<<(key&7);
    c->r[1]=key&7;
    c->r[2]=mask;
    // AF survives from CMP (key>>3),12. Its low nibble always borrows.
    c->eflags_af=1;
    c->eflags_cf=c->eflags_of=0;
    if (!(bits&mask)) {
        c->eflags_zf=c->eflags_pf=1;
        c->eflags_sf=0;
        c->r[0]=0;
        c->r[4]=sp+8;
        c->eip=rd32(sp);
        prev=0x41cd41u;
        left-=3;
    } else {
        c->eflags_zf=c->eflags_pf=0;
        c->eflags_sf=mask>>7;
        c->r[0]=bits;
        c->r[3]=obj;
        c->r[7]=key;
        c->r[4]=sp-8;
        c->eip=0x41cd48u;
        prev=0x41cd32u;
        left-=2;
    }
    return true;
}

// Only skip full 95 -> 99 -> cc -> 95 cycles. Leave the final head and
// all matches, cache changes and critical section operations in place.
static inline void bitmap_walk(X86* c,uint32_t& left) {
    if (left<3 || c->r[5] || reob_fault || !walk_range(c->r[4],21)) return;
    const uint32_t key=rd8(c->r[4]+20);
    uint32_t node=c->r[2], last=0;
    bool advanced=false;
    while (left>=3 && walk_range(node,12)) {
        const uint32_t tag=rd8(node+4);
        if (tag==key) break;
        const uint32_t next=rd32(node+8);
        if (!next) break;
        last=tag;
        node=next;
        left-=3;
        advanced=true;
    }
    if (advanced) {
        c->r[0]=(c->r[0]&0xffffff00u)|key;
        c->r[2]=node;
        // The original TEST EBP,EBP immediately restores all other flags.
        c->eflags_af=((last^key^(last-key))>>4)&1u;
    }
}
