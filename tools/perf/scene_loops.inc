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

// Skip pairs of FUCOMPP / next-record blocks only for ordered misses.
// The next guest comparison overwrites the x87 slots and condition codes.
// TEST preserves AF from the preceding CMP EDX,200.
static inline void scan_positions(X86 *c, unsigned &left) {
    const auto i = c->r[2], p = c->r[6]-8, key = c->r[4]+12;
    if (left < 8 || i >= 199 || !span(key,4)) return;
    unsigned n = 199-i;
    if (n > left/2) n = left/2;
    if (!span(p,28*n+4)) return;
    const float value = rdf32(key);
    unsigned j = 0;
    while (j < n) {
        const float x = rdf32(p+28*j);
        if (!(x < value || x > value)) break;
        ++j;
    }
    if (!j) return;
    c->r[2] += j;
    c->r[6] += 28*j;
    c->eflags_af = (c->r[2] & 15) < 8;
    left -= 2*j;
}

// 712680..712734 checks the same two animation channel bytes three
// times. A match has no intervening store or callback. Leave the final
// index update to 71274e, including both of its loads after the write.
static inline bool update_channel(X86 *c, unsigned left) {
    if (left < 8 || !span(c->r[7],24) || !span(c->r[4],36) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return false;
    const auto row = rd32(c->r[7]+20) + c->r[5];
    if (!span(row,13)) return false;
    const auto obj = rd32(row+8);
    if (!span(obj,36)) return false;
    const auto index = rd8(row+12);
    if (rd8(obj+14) != uint8_t(c->r[1]) || rd8(obj+15) != index) return false;
    c->r[3] = (c->r[3] & ~255u) | index;
    wr32(obj+32,rd32(c->r[4]+32));
    return true;
}

// The host installs this marker for hkConvexVerticesShape only during
// active gameplay. Match prisonQueries.support, including first group /
// last lane tie breaking and a separate binary32 rounding at every step.
extern "C" uint32_t scene_support() {
    const auto sp = cpu.r[4], shape = cpu.r[1];
    if (cpu.eip != 0x400180 || ((sp | shape) & 3) || !span(sp,12) || !span(shape,56) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return 0;
    const auto vt = rd32(shape);
    if (vt != 0xa4850c && vt != 0xa4f134) return 0;
    const auto p = rd32(shape+48), count = rd32(shape+52);
    const auto dir = rd32(sp+4), out = rd32(sp+8);
    if (!count || count > 128 || (p & 15) || ((dir | out) & 3) ||
        !span(p,count*48) || !span(dir,12) || !span(out,16)) return 0;
    const auto x = wasm_f32x4_splat(rdf32(dir)), y = wasm_f32x4_splat(rdf32(dir+4));
    const auto z = wasm_f32x4_splat(rdf32(dir+8));
    float best = -__FLT_MAX__;
    unsigned winner = ~0u;
    for (unsigned i = 0; i < count; ++i) {
        const auto v = RECOMP_GUEST_BASE+p+48*i;
        const auto xy = wasm_f32x4_add(wasm_f32x4_mul(x,wasm_v128_load(v)),
                                      wasm_f32x4_mul(y,wasm_v128_load(v+16)));
        const auto d = wasm_f32x4_add(xy,wasm_f32x4_mul(z,wasm_v128_load(v+32)));
        if (!wasm_i32x4_all_true(wasm_f32x4_le(wasm_f32x4_abs(d),wasm_f32x4_splat(__FLT_MAX__))))
            return 0;
        const auto pair = wasm_f32x4_pmax(d,wasm_i32x4_shuffle(d,d,2,3,0,1));
        const auto top = wasm_f32x4_pmax(pair,wasm_i32x4_shuffle(pair,pair,1,0,3,2));
        const float value = wasm_f32x4_extract_lane(top,0);
        if (value > best) {
            best = value;
            const auto mask = wasm_i32x4_bitmask(wasm_f32x4_eq(d,top));
            winner = i*4+31-__builtin_clz(mask);
        }
    }
    if (winner == ~0u) return 0;
    const unsigned at = p+48*(winner/4)+4*(winner%4);
    for (unsigned j = 0; j < 3; ++j) wr32(out+4*j,rd32(at+16*j));
    cpu.r[0] = 0x3f000000u | winner;
    wr32(out+12,cpu.r[0]);
    cpu.eip = rd32(sp);
    cpu.r[4] = sp+12;
    return 1;
}

// Gather collision vertices in guest order. The index can alias the
// destination, so reload it after MOVAPS. Leave the final iteration to
// the translated block to restore XMM0, EDI and the arithmetic flags.
static inline void gather_vertices(X86 *c, unsigned &left) {
    if (!left || c->r[6] < 2 || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    auto dst = c->r[0], index = c->r[2];
    unsigned n = c->r[6]-1;
    if (n > left) n = left;
    if (n > GUEST_SIZE/16 || !span(dst,16*n) || !span(index,2*n)) return;
    unsigned i = 0;
    for (; i < n; ++i, dst += 16, index += 2) {
        const auto src = c->r[1] + rd16(index) + 16u;
        if (!span(src,16)) break;
        wasm_v128_store(RECOMP_GUEST_BASE+dst, wasm_v128_load(RECOMP_GUEST_BASE+src));
        wr32(dst+12, 0x3f000000u | rd16(index));
    }
    c->r[0] = dst;
    c->r[2] = index;
    c->r[6] -= i;
    left -= i;
}

// Triangle tests use three vertices and a point or four coefficients.
// With |input| <= 2^20 the longest product (degree five, including
// differences and cross products) stays below 2^110. No packed operation
// can produce NaN. For exceptional inputs use the ordinary dispatcher path before
// the first push, so even NaN payloads follow the scalar implementation.
template<bool Coefficients>
static inline bool triangle_inputs(X86 *c) {
    const auto sp = c->r[4], bottom = ((sp-4u) & ~15u) - (Coefficients ? 0x120u : 0x40u);
    if (sp < bottom || !span(bottom,sp-bottom+24)) return false;
    const auto tri = rd32(sp+(Coefficients ? 12 : 8));
    const auto arg = rd32(sp+(Coefficients ? 20 : 4));
    if (!span(tri,48) || !span(arg,16) || (tri < sp && tri+48 > bottom) ||
        (arg < sp && arg+16 > bottom)) return false;
    const auto limit = wasm_f32x4_splat(1048576.f);
    auto bounded = [limit](unsigned p) {
        return wasm_f32x4_le(wasm_f32x4_abs(wasm_v128_load(RECOMP_GUEST_BASE+p)),limit);
    };
    return wasm_i32x4_all_true(wasm_v128_and(wasm_v128_and(bounded(tri),bounded(tri+16)),
                                            wasm_v128_and(bounded(tri+32),bounded(arg))));
}

// 744c16 accumulates a contiguous strip of skinned vertices. A final
// ordinary iteration restores the spill, flags and all three x87 slots.
// Keep the original order for overlapping input/output and directed RC.
static inline void skin_strip(X86 *c, unsigned &left) {
    if (!left || c->r[2] < 2 || (c->fpu_cw & 0xc00) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return;
    const auto sp = c->r[4], src = c->r[1]-32, dst = c->r[0]-20;
    unsigned n = c->r[2];
    if (n-1 > left) n = left+1;
    if (n > GUEST_SIZE/48 || c->r[6]+dst != src ||
        !span(sp,40) || !span(src,n*48) || !span(dst,n*48) ||
        (src < dst+n*48 && dst < src+n*48) ||
        (sp < dst+n*48 && dst < sp+40) || (sp < src+n*48 && src < sp+40)) return;
    const float w = rdf32(sp+36);
    if (!(fabsf(w) <= 1.f)) return;
    const bool single = !(c->fpu_cw & 0x300);
    const auto bound = wasm_f32x4_splat(0x1p60f);
    const auto weight = wasm_f32x4_splat(w);
    for (unsigned i = 0; i < (n-1)*48; i += 48) {
        const auto a = RECOMP_GUEST_BASE+src+i, b = RECOMP_GUEST_BASE+dst+i;
        v128_t values[3], sums[3];
        auto ok = wasm_i32x4_splat(-1);
        for (unsigned j = 0; j < 3; ++j) {
            values[j] = wasm_v128_load(a+j*16);
            sums[j] = wasm_v128_load(b+j*16);
            ok = wasm_v128_and(ok,wasm_f32x4_le(wasm_f32x4_abs(values[j]),bound));
            ok = wasm_v128_and(ok,wasm_f32x4_le(wasm_f32x4_abs(sums[j]),bound));
        }
        if (!wasm_i32x4_all_true(ok)) break;
        if (single) {
            for (unsigned j = 0; j < 3; ++j)
                wasm_v128_store(b+j*16,wasm_f32x4_add(wasm_f32x4_mul(weight,values[j]),sums[j]));
        } else {
            // Only component Z is spilled to binary32 before adding.
            for (unsigned j = 0; j < 48; j += 12) {
                const auto x = src+i+j, y = dst+i+j;
                wrf32(y,float(double(w)*rdf32(x)+rdf32(y)));
                wrf32(y+4,float(double(w)*rdf32(x+4)+rdf32(y+4)));
                wrf32(y+8,float(w*rdf32(x+8))+rdf32(y+8));
            }
        }
        c->r[0] += 48;
        c->r[1] += 48;
        --c->r[2];
        --left;
    }
}

// Scan the common, unchanged actor-list entry. Both virtual methods and
// the package branch must still match, including the fallback package
// load. A player, a removal or a null link always takes the full path.
static inline void scan_actors(X86 *c, unsigned &left) {
    const auto sp = c->r[4];
    if (left < 27 || (c->r[3]&255) || !span(sp-16,36) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return;
    const auto safe = [sp](unsigned p, unsigned bytes) {
        return span(p,bytes) && (p+bytes <= sp-16 || p >= sp+20);
    };
    if (!safe(0xad51d4,4)) return;
    auto link = c->r[7];
    while (left >= 27 && safe(link,8)) {
        const auto entry = rd32(link), next = rd32(link+4);
        if (!span(next,8) || !safe(entry,4)) break;
        const auto actor = rd32(entry);
        if (!safe(actor,180) || actor == rd32(0xad51d4)) break;
        const auto flags = rd32(actor+8), state = rd32(actor+176);
        if ((flags & 0x820) || state == 1 || state == 2 || state == 6) break;
        const auto process = rd32(actor+88), vt = rd32(actor);
        if (!safe(process,196) || !safe(vt,412) || rd32(vt+408) != 0x5d8470) break;
        const auto methods = rd32(process), package = rd32(process+8);
        if (!safe(methods,388) || rd32(methods+384) != 0x638c60 || rd32(process+192) ||
            !safe(package,33) || rd8(package+32) == 16) break;
        // The second call overwrites the first call's argument/return pair.
        wr32(sp-16,0x5d4c24);
        wr32(sp-12,actor);
        wr32(sp-8,0x666f41);
        wr32(sp-4,0);
        wr8(sp+19,0);
        c->r[0] = state & ~255u;
        c->r[1] = flags >> 5;
        c->r[2] = flags >> 11;
        c->r[5] = entry;
        c->r[6] = flags;
        link = next;
        left -= 27;
        // TEST EDI preserves AF from CMP EAX,6.
        c->eflags_af = (state & 15) < 6;
    }
    if (link != c->r[7]) {
        c->r[7] = link;
        c->eflags_cf = c->eflags_of = c->eflags_zf = 0;
        c->eflags_sf = link >> 31;
        c->eflags_pf = parity8(link);
    }
}

// Count populated links and search for a reference. Leave the last
// comparison and every possible match to the translated instructions.
static inline void count_actors(X86 *c, unsigned &left) {
    auto p = c->r[0];
    while (left >= 3 && span(p,8) && rd32(p)) {
        const auto next = rd32(p+4);
        if (!span(next,8)) break;
        ++c->r[1];
        p = next;
        left -= 3;
    }
    c->r[0] = p;
}

static inline void find_actor(X86 *c, unsigned &left) {
    if (left < 3 || !span(c->r[4],32)) return;
    const auto target = rd32(c->r[4]+28);
    auto p = c->r[0];
    while (left >= 3 && span(p,8)) {
        const auto entry = rd32(p), next = rd32(p+4);
        if (!span(entry,4) || !span(next,8)) break;
        const auto value = rd32(entry);
        if (value == target) break;
        c->eflags_af = (value & 15) < (target & 15);
        c->r[2] = target;
        p = next;
        left -= 3;
    }
    c->r[0] = p;
}

// Sweep endpoints toggle a bit in the active set. Preserve memory order
// even when the bitset aliases the endpoint array or the upper bound.
static inline void sweep_endpoints(X86 *c, unsigned &left) {
    const auto sp = c->r[4];
    if (left < 4 || !span(sp,84) || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    auto p = c->r[0];
    while (left && span(p,6)) {
        const unsigned bit = rd16(p+2), word = c->r[6] + (bit >> 5)*4u;
        if (!span(word,4) || (word < p+6 && word+4 > p+4) ||
            (word < sp+84 && word+4 > sp+80) || rd16(p+4) >= rd32(sp+80)) break;
        wr32(word,rd32(word) ^ (1u << (bit & 31)));
        p += 4;
        --left;
    }
    c->r[0] = p;
}

// 666ea0, common success path of the actor group predicate. Fuse the
// validation and length passes. Nothing is committed until the whole list
// is known to survive, including the initial package test and both calls
// on each actor. A short budget or a cycle falls back at the prologue.
static inline bool actor_group(X86 *c, unsigned &left) {
    const auto sp = c->r[4], group = c->r[1];
    if (left < 74 || !span(sp-40,44) || g_watch_len || g_dirty_count || recomp_frame_watch)
        return false;
    const auto safe = [sp](unsigned p, unsigned n) {
        return span(p,n) && (p+n <= sp-40 || p >= sp);
    };
    if (!safe(group,4) || !safe(0xad51d4,4)) return false;
    const auto player = rd32(0xad51d4);
    unsigned count = 0, actor = 0, flags = 0;
    unsigned budget = left-16; // prologue, first virtual query and epilogue through 666fd2
    for (auto link = rd32(group); link; link = rd32(link+4)) {
        if (!safe(link,8)) return false;
        const auto entry = rd32(link);
        if (!entry && !rd32(link+4)) {
            // An empty sentinel ends validation but is visited by the count pass.
            if (budget < 3) return false;
            budget -= 3;
            break;
        }
        if (budget < 29 || !safe(entry,4)) return false;
        actor = rd32(entry);
        if (!safe(actor,180) || actor == player) return false;
        flags = rd32(actor+8);
        const auto state = rd32(actor+176);
        if ((flags & 0x820) || state == 1 || state == 2 || state == 6) return false;
        const auto process = rd32(actor+88), vt = rd32(actor);
        if (!safe(process,196) || !safe(vt,412) || rd32(vt+408) != 0x5d8470) return false;
        const auto methods = rd32(process), current = rd32(process+192);
        const auto package = current ? current : rd32(process+8);
        if (!safe(methods,388) || rd32(methods+384) != 0x638c60 ||
            !safe(package,33)) return false;
        const auto type = rd8(package+32);
        if (type == 16) return false;
        unsigned cost = current ? 29 : 30; // +0xc0 bypasses 638c6a
        if (!count) {
            if (current || !safe(vt,900) || rd32(vt+820) != 0x5d43d0 || rd32(vt+896) != 0x818730 ||
                (type != 12 && type != 13)) return false;
            if (type == 13) ++cost; // extra comparison at 5d440e
        }
        if (budget < cost) return false;
        ++count;
        budget -= cost;
    }
    if (count < 2) return false;
    // Include the saved registers and the last nested call's stack image.
    wr32(sp-4,group);
    wr8(sp-5,0);
    wr32(sp-12,c->r[3]);
    wr32(sp-16,c->r[5]);
    wr32(sp-20,c->r[6]);
    wr32(sp-24,c->r[7]);
    wr32(sp-28,0);
    wr32(sp-32,0x666f41);
    wr32(sp-36,actor);
    wr32(sp-40,0x5d4c24);
    c->r[0] = 0;
    c->r[1] = count;
    c->r[2] = flags >> 11;
    c->r[4] = sp-8;
    left = budget;
    return true; // 666fe3 sets AL, arithmetic flags and the actual return PC
}

// Carry the byte, accumulator and cursor across the hash loop. IMUL,
// ADD and INC of the last ordinary block regenerate all live flags.
static inline void hash_bytes(X86 *c, unsigned &left) {
    unsigned p = c->r[6], h = c->r[0], d = c->r[2];
    while (left && span(p,2)) {
        const unsigned next = rd8(p+1);
        if (!next) break;
        const unsigned signed_byte = uint32_t(int8_t(d));
        h = h*33u + signed_byte;
        d = (signed_byte & ~255u) | next;
        ++p;
        --left;
    }
    c->r[0] = h;
    c->r[2] = d;
    c->r[6] = p;
}

// 4755c4 calls the controller's Update method. The common 7527b0
// receiver has a target but no active interpolator. Keep the call frame
// and the AF from ADD ESP,8 (the subsequent TEST leaves AF intact).
static inline bool idle_controller(X86 *c, unsigned &left) {
    const auto obj = c->r[6], sp = c->r[4];
    if (left < 5 || !span(obj,84) || !span(sp-20,20) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return false;
    const auto vt = rd32(obj);
    if (!span(vt,88) || rd32(vt+84)!=0x7527b0 ||
        (sp-20 < obj+84 && obj < sp) || (sp-20 < vt+88 && vt < sp) ||
        !rd32(obj+48) || !(rd8(obj+8)&8) || rd32(obj+80)) return false;
    wr32(sp-4,c->r[3]);
    wr32(sp-8,0x4755cc);
    wr32(sp-20,obj);
    c->r[0] = rd32(obj+48);
    c->r[1] = 0;
    c->r[2] = vt;
    c->eflags_af = (sp & 8) != 0;
    left -= 5;
    return true;
}

// 7caac8 / 7cab26 toggle four endpoint masks per iteration. Keep the
// stores in guest order, including reads aliased by an earlier toggle.
// The next CMP always replaces the flags, even on an early threshold exit.
template<bool Back>
static inline void toggle_masks(X86 *c, unsigned &left) {
    if (left < 4 || g_watch_len || g_dirty_count || recomp_frame_watch) return;
    unsigned p = c->r[0];
    const auto bound = c->r[3], masks = c->r[6];
    if (!span(masks,65536)) return;
    while (left >= 2 && span(Back ? p-12 : p,16)) {
        if ((rd16(Back ? p-12 : p+12) > c->r[7]) != Back) break;
        const auto next = Back ? p-16 : p+16;
        if (Back ? next < bound : next >= bound) break;
        for (unsigned i=0; i<16; i+=4) {
            const auto at = masks + rd16(Back ? p+2-i : p+2+i);
            wr8(at,rd8(at)^uint8_t(c->r[1]));
        }
        left -= 2;
        p = next;
    }
    c->r[0] = p;
}

// Broadphase ray traversal. Fold equal-position runs only while the
// resulting mask stays below the callback threshold. Reload the stack
// slots after stores so overlapping data retains its original semantics.
static inline void ray_run(X86 *c, unsigned &left) {
    const auto sp = c->r[4], axis = c->r[3];
    if (left < 3 || axis > 2 || !span(sp,192) ||
        g_watch_len || g_dirty_count || recomp_frame_watch) return;
    const auto slot = sp+104+axis*4;
    auto dx = c->r[2], cx = c->r[1];
    while (left >= 3) {
        const auto p = rd32(slot);
        if (!span(p,4)) break;
        const auto mask = c->r[6]+rd16(p+2);
        if (!span(mask,1) || (mask >= sp && mask < sp+192) ||
            (mask >= p && mask < p+4)) break;
        const auto bits = uint8_t(rd8(mask)^dx);
        if (bits >= 0x70) break;
        const auto stride = rd32(slot+76), next = p+stride;
        if (!span(next,4) || (mask >= next && mask < next+2) || rd16(p)!=rd16(next)) break;
        cx = (cx & 0xffff0000u) | rd16(p);
        wr8(mask,bits);
        wr32(slot,next);
        dx = (stride & ~255u) | rd8(sp+47);
        left -= 3;
    }
    c->r[1] = cx;
    c->r[2] = dx;
}

// Run adjacent matched animation channels without materializing the
// intermediate CMP flags. The ordinary exit still executes 71274e.
// Both loads must follow the write in case obj aliases the owner or stack.
static inline bool channel_run(X86 *c, unsigned &left) {
    while (update_channel(c,left)) {
        left -= 8;
        const auto slot = c->r[4]+16;
        const unsigned i = rd32(slot)+1, end = rd32(c->r[7]+12);
        if (!left || i>=end) return true;
        wr32(slot,i);
        c->r[5] += 16;
        --left;
    }
    return false;
}

// Host scratch, outside guest memory. The caller consumes the palette
// synchronously before the next partition. Compose columns 1 and 2 in
// parallel, keeping the x87 spill points used by prison_bounds.compose.
alignas(16) static float palette[18*12];
extern "C" uint32_t scene_palette(unsigned bones, unsigned records, unsigned order,
                                  unsigned count, unsigned size) {
    if (!size || size>18 || !count || count>36 || ((bones|records|order)&3) ||
        !span(bones,count*4) || !span(records,count*76) || !span(order,size*2)) return 0;
    for (unsigned i=0; i<size; ++i) {
        const auto index = rd16(order+2*i);
        if (index>=count) return 0;
        const auto bone = rd32(bones+4*index);
        if ((bone&3) || !span(bone,384)) return 0;
        const auto a = bone+332, b = records+76*index;
        const auto pair = [](unsigned p) {
            return wasm_f64x2_promote_low_f32x4(wasm_v128_load64_zero(RECOMP_GUEST_BASE+p));
        };
        const auto x = pair(b+4), y = pair(b+16), z = pair(b+28);
        const double scale = rdf32(a+48);
        const float factor = float(scale*rdf32(b+48));
        for (unsigned j=0; j<3; ++j) {
            const double u = rdf32(a+j*12), v = rdf32(a+j*12+4), w = rdf32(a+j*12+8);
            const auto xx = wasm_f64x2_mul(wasm_f64x2_splat(u),x);
            const auto yy = wasm_f64x2_mul(wasm_f64x2_splat(v),y);
            const auto zz = wasm_f64x2_mul(wasm_f64x2_splat(w),z);
            const auto sum = j==1 ? wasm_f64x2_add(wasm_f64x2_add(zz,yy),xx)
                                  : wasm_f64x2_add(wasm_f64x2_add(zz,xx),yy);
            const auto dot = [&](unsigned p, bool first) {
                const double l=u*rdf32(p), m=v*rdf32(p+(first?12:4)), n=w*rdf32(p+(first?24:8));
                if (!j && first) return float(m+l+n);
                return float((first ? j==1 : j==0) ? n+m+l : n+l+m);
            };
            const double t = scale*dot(b+36,false);
            const float translation = float((j ? double(float(t)) : t)+rdf32(a+36+j*4));
            auto row = wasm_f32x4_demote_f64x2_zero(sum);
            row = wasm_f32x4_replace_lane(row,2,dot(b,true));
            row = wasm_f32x4_mul(row,wasm_f32x4_splat(factor));
            row = wasm_f32x4_replace_lane(row,3,translation-rdf32(0xae8004+j*4));
            wasm_v128_store(palette+i*12+j*4,wasm_i32x4_shuffle(row,row,2,0,1,3));
        }
    }
    return reinterpret_cast<uintptr_t>(palette);
}

// 475880, NiMultiTargetTransformController: one active interpolator
// with no key data. Match prisonAnimation.apply, including the temporary
// reference pair and both timestamps. No guest writes before acceptance.
extern "C" uint32_t scene_animation() {
    const auto valid=[](unsigned p,unsigned n) { return !(p&3) && span(p,n); };
    const unsigned missing=0xff7fffff;
    const auto sp=cpu.r[4], owner=cpu.r[7], obj=cpu.r[6], i=cpu.r[3];
    if (cpu.eip!=0xc00190 || !valid(sp,84) || rd32(sp)!=0x475880 ||
        rd32(sp+64)!=0x977a58 || rd32(sp+68)!=0xffffffff || rd32(sp+72)!=0x475aa1 ||
        rd32(sp+4)!=obj+4 || cpu.r[1]!=obj+4 || rd32(sp+24)!=obj ||
        !valid(owner,72) || rd32(owner)!=0xa3c828 || !(rd32(owner+8)&8) ||
        i>=rd16(owner+68) || cpu.r[5]!=48*i ||
        !valid(obj,332) || rd32(obj)!=0xa3af90 || !(rd32(obj+256)&2) ||
        !rd32(obj+4) || rd32(obj+4)>=0x7fffffff || rd32(0x9eb078)!=0xc00190 ||
        rd32(0x9eb07c)!=0xc001a0) return 0;
    const auto targets=rd32(owner+64), list=rd32(owner+60), blend=list+i*48;
    if (!valid(targets,4*(i+1)) || rd32(targets+4*i)!=obj || !valid(list,48*(i+1)) ||
        rd32(blend)!=0xa3d8b0 || rd32(0xa3d8fc)!=0x724350 ||
        (rd32(blend+12)&0xff0001)!=0x10001) return 0;
    const auto source=rd32(blend+24), time=rd32(blend+32);
    if (!valid(source,48) || rd32(source)!=0xa423f8 || rd32(0xa42444)!=0x776430 ||
        rd32(source+44) || time==missing || (time&0x7fffffff)>=0x7f800000 ||
        rdf32(blend+32)==rdf32(source+8) || rd32(source+28)==missing ||
        rd32(source+40)!=missing || rd32(0xa3dae0)!=missing ||
        rd32(0xa3a9dc)!=0x7f7fffff || rd32(0x9eb4e0)!=0x3f800000 ||
        rd32(0x9ebfb8) || rd32(0x9ebfbc)!=0x3ff00000) return 0;
    const auto q=source+24;
    float rotation[13];
    const double a=rdf32(q), b=rdf32(q+4), c=rdf32(q+8), d=rdf32(q+12);
    const float inv=float(1.0/__builtin_sqrt(a*a+b*b+c*c+d*d));
    if (!(inv>0 && inv<=__FLT_MAX__)) return 0;
    const auto v=wasm_f32x4_mul(wasm_v128_load(RECOMP_GUEST_BASE+q),wasm_f32x4_splat(inv));
    wasm_v128_store(rotation,v);
    const double y=rotation[2], z=rotation[3];
    const auto vx=wasm_f32x4_mul(v,wasm_f32x4_splat(2*rotation[1]));
    const auto vw=wasm_f32x4_mul(v,wasm_f32x4_splat(2*rotation[0]));
    const double xx=wasm_f32x4_extract_lane(vx,1), xy=wasm_f32x4_extract_lane(vx,2);
    const double xz=wasm_f32x4_extract_lane(vx,3), wx=wasm_f32x4_extract_lane(vw,1);
    const double wy=wasm_f32x4_extract_lane(vw,2), wz=wasm_f32x4_extract_lane(vw,3);
    const double yy=2*y*y, yz=2*y*z, zz=2*z*z;
    rotation[4]=1-(yy+zz); rotation[5]=xy-wz; rotation[6]=xz+wy;
    rotation[7]=xy+wz; rotation[8]=1-(xx+zz); rotation[9]=yz-wx;
    rotation[10]=xz-wy; rotation[11]=yz+wx; rotation[12]=1-(xx+yy);
    const auto m=RECOMP_GUEST_BASE+obj+280;
    __builtin_memcpy(m,rotation+4,36);
    if (rd32(source+12)!=missing) __builtin_memmove(m+36,RECOMP_GUEST_BASE+source+12,12);
    const auto flags=rd8(owner+8);
    if (flags&64) wrf32(obj+328,1.f);
    wr32(source+8,time);
    wr32(blend+8,rd32(sp+76));
    __builtin_memmove(RECOMP_GUEST_BASE+sp+28,RECOMP_GUEST_BASE+source+12,32);
    wasm_v128_store(RECOMP_GUEST_BASE+sp+40,v);
    cpu.r[0]=rd32(obj+4);
    cpu.r[1]=((sp+40)&~255u)|(flags>>6);
    cpu.r[2]=obj+4;
    cpu.r[4]=sp+8;
    cpu.eip=0x47595a;
    return 1;
}
