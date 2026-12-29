// L_006d7620 is already charged. Resume at the original in-zone label
// when there is budget, preserving previous if that label traps.
static inline bool list_scan(X86* c,unsigned& left,unsigned& prev) {
    if (left<2 || (reob_fault|g_watch_len|g_dirty_count|recomp_frame_watch) ||
        g_mem!=arena) return false;
    const unsigned key=c->r[2];
    unsigned node=c->r[0],last=0,misses=0;
    bool hit=false;
    // Each miss consumes CMP and MOV/TEST. Bound cyclic lists even with
    // a huge budget. Never fetch the link on a match or a CMP-only turn.
    while (misses<32 && 2*misses<=left &&
           node>=GUEST_NULL_LIMIT && node<=sizeof(arena)-4) {
        const unsigned value=rd32(node);
        if (value==key) { hit=true; break; }
        if (2*misses==left || node>sizeof(arena)-12) break;
        last=value;
        node=rd32(node+8);
        ++misses;
    }
    if (misses+hit<2) return false;

    // Equal CMP and TEST both clear CF and OF. TEST preserves the last
    // CMP's low-nibble borrow. All other arithmetic flags use its result.
    const unsigned result=hit ? 0 : node;
    c->r[0]=node;
    c->eflags_cf=c->eflags_of=0;
    c->eflags_af=!hit && (last&15u)<(key&15u);
    c->eflags_zf=result==0;
    c->eflags_sf=result>>31;
    c->eflags_pf=parity8(result);
    c->eip=hit ? 0x6d7642u : node ? 0x6d7620u : 0x6d762bu;
    prev=hit ? 0x6d7620u : 0x6d7624u;
    left-=2*misses+hit-1;
    return true;
}
