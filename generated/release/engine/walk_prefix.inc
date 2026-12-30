// Skip only whole head/tail pairs that return to the same loop head.
// The dispatcher already charged one block. Leave that head to the original
// translation: CMP restores all arithmetic flags and the exact exit PC.
static inline bool walk_range(uint32_t p, uint32_t n) {
    return p >= GUEST_NULL_LIMIT && p <= GUEST_SIZE && n <= GUEST_SIZE - p;
}

template<bool Reload>
static inline void walk_find(X86* c, uint32_t& left) {
    if (left < 4 || reob_fault) return;
    if (Reload && !walk_range(c->r[6],12)) return;
    const uint32_t limit = Reload ? rd32(c->r[6]+8) : c->r[1];
    const uint32_t index = c->r[0], p = c->r[Reload ? 1 : 2];
    const uint32_t key = c->r[Reload ? 7 : 3];
    if (index >= limit || limit-index <= 2) return;
    uint32_t n = limit-index-1;
    if (n > left/2) n = left/2;
    // The head immediately following the skipped prefix must also be safe:
    // a trap before its CMP would expose the skipped tail's flags and PC.
    if (n >= GUEST_SIZE/4 || !walk_range(p,4*(n+1))) return;
    uint32_t i = 0;
    while (i < n && rd32(p+4*i) != key) ++i;
    if (!i) return;
    if (Reload) c->r[5] = limit;
    c->r[0] += i;
    c->r[Reload ? 1 : 2] += 4*i;
    left -= 2*i;
}

static inline void walk_copy(X86* c, uint32_t& left) {
    if (left < 8 || reob_fault || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    const uint32_t sp = c->r[4], index = c->r[5];
    if (!walk_range(sp,0x7c)) return;
    const uint32_t src = rd32(sp+0x74), end = rd32(sp+0x78), limit = rd32(sp+0x24);
    if (src >= end || index >= limit || c->r[3] > GUEST_SIZE || index > GUEST_SIZE-c->r[3]) return;
    const uint32_t dst = c->r[3]+index;
    uint32_t n = limit-index-1;
    if (n > end-src) n = end-src;
    if (n > left/2) n = left/2;
    if (n < 4 || !walk_range(src,n) || !walk_range(dst,n)) return;
    // The original advances a pointer on the stack after every byte.
    // Exclude interference with that frame and forward-propagating copies.
    if ((src < dst+n && dst < src+n) ||
        (src < sp+0x7c && sp < src+n) || (dst < sp+0x7c && sp < dst+n)) return;
    __builtin_memcpy(RECOMP_GUEST_BASE+dst, RECOMP_GUEST_BASE+src, n);
    c->r[0] = limit;
    c->r[1] = src+n-1;
    c->r[5] += n;
    wr32(sp+0x74,src+n);
    // The translated head reloads EDX from the advanced pointer before CMP.
    left -= 2*n;
}
