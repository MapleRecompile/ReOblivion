// Only enter a batch when at least one ordinary block remains. It sets
// the final arithmetic flags, previous PC, and branch target as usual.
static inline bool span(uint32_t p, uint32_t n) {
    return p >= GUEST_NULL_LIMIT && n <= GUEST_SIZE && p <= GUEST_SIZE - n;
}

static inline void copy_bytes(X86 *c, unsigned &left) {
    // 691e70 tests the end of a buffered stream. Never cross a refill,
    // alias the stack locals, or replace a propagating forward copy.
    const auto sp = c->r[4];
    if (left < 32 || !span(sp, 124) || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    const auto src = rd32(sp+116), end = rd32(sp+120), limit = rd32(sp+36);
    const auto i = c->r[5], dst = c->r[3] + i;
    if (i >= limit || src >= end) return;
    unsigned n = limit-i-1;
    if (n > end-src) n = end-src;
    if (n > left/2) n = left/2;
    if (n < 16 || !span(src,n) || !span(dst,n) ||
        (src < sp+124 && sp < src+n) || (dst < sp+124 && sp < dst+n) ||
        (src < dst+n && dst < src+n)) return;
    __builtin_memcpy(RECOMP_GUEST_BASE+dst, RECOMP_GUEST_BASE+src, n);
    wr32(sp+116, src+n);
    c->r[0] = limit;
    c->r[1] = src+n-1;
    c->r[5] += n;
    left -= 2*n;
}

static inline void scan_words(X86 *c, unsigned &left) {
    // 4024a0 / 4024a7 search a 16-bit array for the first unused slot.
    const auto p = c->r[0], i = c->r[3], field = c->r[6]+0x10c;
    if (left < 16 || !span(field,4)) return;
    const auto end = rd32(field);
    if (i >= end) return;
    unsigned n = end-i-1;
    if (n > left/2) n = left/2;
    if (!span(p,2*n)) return;
    unsigned j = 0;
    while (j < n && rd16(p+2*j) != 0xffff) ++j;
    if (!j) return;
    c->r[0] += 2*j;
    c->r[3] += j;
    c->r[1] = end;
    left -= 2*j;
}

// 744c16 accumulates four rows of three weighted components. The guest
// spills the third product to float before adding it. Keep the original
// access order even when the source, stack and output overlap.
static inline bool weighted_rows(X86 *c) {
    const auto dst = c->r[0]-20, src = c->r[1]-32, alt = c->r[6]+c->r[0]-4;
    const auto sp = c->r[4];
    if (!span(src,48) || !span(dst,48) || !span(alt,8) || !span(sp,40) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return false;
    double a, b, z, last;
    for (unsigned i = 0; i < 48; i += 12) {
        const auto pair = i == 12 ? alt : src+i+4;
        a = i ? dot_product(c,sp+36,src+i) : fx87(c,double(rdf32(sp+36))*rdf32(src));
        b = dot_product(c,sp+36,pair);
        z = dot_product(c,sp+36,pair+4);
        wrf32(sp+24,reob_x87_store(c,z));
        a = fx87(c,a+rdf32(dst+i));
        wrf32(dst+i,fto_float(c,a));
        b = fx87(c,b+rdf32(dst+i+4));
        wrf32(dst+i+4,fto_float(c,b));
        last = dot_binary<false>(c,rd32(sp+24),rd32(dst+i+8));
        wrf32(dst+i+8,reob_x87_store(c,last));
    }
    // All three temporaries were popped. Preserve even the physical
    // contents of the empty slots for exact CPU snapshots.
    fpush(c,last); fpush(c,a); fpush(c,z);
    fdrop(c); fdrop(c); fdrop(c);
    c->r[0] += 48;
    c->r[1] += 48;
    const unsigned count = --c->r[2];
    c->eflags_cf = 0; // Checked source span rules out carry from ADD ECX,48.
    c->eflags_of = count == 0x7fffffffu;
    c->eflags_af = !(~count & 15);
    c->eflags_zf = !count;
    c->eflags_sf = count >> 31;
    c->eflags_pf = parity8(count);
    c->eip = count ? 0x744c16 : 0x744ce9;
    return true;
}

// Skip only complete misses. Leave the next comparison to the guest,
// including any match, invalid address or end-of-list transition.
static inline void find_object(X86 *c, unsigned &left) {
    if (left < 8 || c->r[0]) return;
    auto node = c->r[1];
    while (left >= 4 && span(node,8)) {
        const auto item = rd32(node);
        if (!span(item,4)) break;
        const auto value = rd32(item);
        if (value == c->r[6]) break;
        const auto next = rd32(node+4);
        if (!span(next,4)) break;
        // TEST preserves the auxiliary borrow from the previous CMP.
        c->eflags_af = (value & 15) < (c->r[6] & 15);
        node = next;
        left -= 4;
    }
    c->r[1] = node;
}

static inline void find_pointer(X86 *c, unsigned &left) {
    const unsigned start = uint16_t(c->r[0]), end = uint16_t(c->r[1]);
    if (left < 8 || start >= end) return;
    unsigned n = end-start-1;
    if (n > left/2) n = left/2;
    const auto p = c->r[2]+4*start;
    if (!span(p,4*(n+1))) return;
    unsigned j = 0;
    while (j < n && rd32(p+4*j) != c->r[6]) ++j;
    c->r[0] += j;
    left -= 2*j;
}

// Insertion into an ordered physics array shifts a suffix backwards.
// Each write lands above all remaining comparisons, so move it at once.
static inline void shift_suffix(X86 *c, unsigned &left) {
    auto p = c->r[0];
    if (left < 4 || !span(p,12) || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    unsigned n = 0;
    while (n < left && p >= GUEST_NULL_LIMIT+8 && uint16_t(c->r[1]) <= rd16(p-4)) {
        p -= 4;
        ++n;
    }
    if (!n) return;
    __builtin_memmove(RECOMP_GUEST_BASE+p+12, RECOMP_GUEST_BASE+p+4, 4*n);
    c->r[0] = p;
    left -= n;
}

// Two SSE loops transform three-component vectors, with an optional
// translation. Keep each multiply and add separate, including the fourth
// lane and scratch registers. Any NaN propagates to the final sum. In that
// case let the original scalar shard choose its payload before committing.
template<bool Translate>
static inline bool transform_vector(X86 *c) {
    const auto src = c->r[0], dst = src + c->r[Translate ? 1 : 6];
    if (!span(src,16) || !span(dst,16) || g_watch_len || g_dirty_count || recomp_frame_watch)
        return false;
    const auto v = wasm_v128_load(RECOMP_GUEST_BASE+src);
    const auto x = wasm_i32x4_shuffle(v,v,0,0,0,0);
    const auto y = wasm_i32x4_shuffle(v,v,1,1,1,1);
    const auto z = wasm_i32x4_shuffle(v,v,2,2,2,2);
    auto zz = wasm_f32x4_mul(wasm_v128_load(c->xmm[Translate ? 3 : 2]),z);
    const auto yy = wasm_f32x4_mul(wasm_v128_load(c->xmm[Translate ? 2 : 0]),y);
    const auto xx = wasm_f32x4_mul(wasm_v128_load(c->xmm[Translate ? 1 : 4]),x);
    if (Translate) zz = wasm_f32x4_add(zz,wasm_v128_load(c->xmm[4]));
    const auto result = wasm_f32x4_add(wasm_f32x4_add(xx,yy),zz);
    if (!wasm_i32x4_all_true(wasm_f32x4_eq(result,result))) return false;
    wasm_v128_store(c->xmm[Translate ? 5 : 3],x);
    wasm_v128_store(c->xmm[Translate ? 6 : 5],zz);
    wasm_v128_store(c->xmm[Translate ? 7 : 6],yy);
    wasm_v128_store(c->xmm[Translate ? 0 : 1],result);
    wasm_v128_store(RECOMP_GUEST_BASE+dst,result);
    c->r[0] += 16;
    const auto count = --c->r[Translate ? 2 : 7];
    c->eflags_cf = 0; // Checked source span rules out carry.
    c->eflags_of = count == 0x7fffffffu;
    c->eflags_af = (count & 15) == 15;
    c->eflags_zf = !count;
    c->eflags_sf = count >> 31;
    c->eflags_pf = parity8(count);
    c->eip = Translate ? (count ? 0x7eb7a0 : 0x7eb7dd) : (count ? 0x759831 : 0x75986b);
    return true;
}
